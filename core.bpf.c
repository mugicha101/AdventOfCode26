#include "shared.h"
#include "days.bpf.h"

// TODO: replace bpf_for with bpf_arena_for if on v7.4 to speed up verifier

char _license[] SEC("license") = "GPL";

// task-local input/output strings shared with userspace
struct {
  __uint(type, BPF_MAP_TYPE_TASK_STORAGE);
  __uint(map_flags, BPF_F_NO_PREALLOC);
  __type(key, int);
  __type(value, struct task_io);
  __uint(pinning, LIBBPF_PIN_BY_NAME);
} task_io SEC(".maps");

// arena memory
struct core_arena {
  struct task_entry entries[MAX_TASK_ENTRIES];
};

// map def from scx_qmap
struct {
	__uint(type, BPF_MAP_TYPE_ARENA);
	__uint(map_flags, BPF_F_MMAPABLE);
	__uint(max_entries, 1 << 16);		/* upper bound in pages */
#if defined(__TARGET_ARCH_arm64) || defined(__aarch64__)
	__ulong(map_extra, 0x1ull << 32);	/* user/BPF mmap base */
#else
	__ulong(map_extra, 0x1ull << 44);
#endif
} arena SEC(".maps");

struct core_arena __arena_global aa;

// prevent multiple concurrent accesses to owners of each arena entry
struct bpf_res_spin_lock arena_owners_lock __hidden SEC(".data.lock");

static __always_inline struct task_entry __arena *find_entry(pid_t pid, bool or_create) {
  struct task_entry __arena *entry = NULL;
  if (bpf_res_spin_lock(&arena_owners_lock)) return NULL;

  int i;
  bpf_for(i, 0, MAX_TASK_ENTRIES) {
    struct task_entry __arena *cand = &aa.entries[i];
    if (cand->owner_pid == pid) {
      entry = cand;
      break;
    } else if (or_create && cand->owner_pid == 0) {
      entry = cand;
    }
  }

  if (or_create && entry && entry->owner_pid == 0) {
    entry->owner_pid = pid;
    char __arena *data = entry->data;
    int j;
    bpf_for(j, 0, TASK_DATA_SIZE)
      data[j] = 0;
  }

  bpf_res_spin_unlock(&arena_owners_lock);

  return entry;
}

static __always_inline void delete_entry(pid_t pid) {
  if (bpf_res_spin_lock(&arena_owners_lock)) return;

  size_t i;
  bpf_for(i, 0, MAX_TASK_ENTRIES) {
    // Keep the zero stores separate; LLVM's arena memset loses the address-space cast.
    struct task_entry __arena *cand = &aa.entries[i];
    if (cand->owner_pid != pid) continue;

    cand->owner_pid = 0;
    cand->input_offset = 0;
    break;
  }

  bpf_res_spin_unlock(&arena_owners_lock);
}

static __always_inline int handle_input(pid_t pid, struct task_io *io) {
  // find arena entry corresponding to this task
  // create entry if none exist
  struct task_entry __arena *entry = find_entry(pid, true);
  if (!entry) return 1;

  size_t i;
  bpf_for(i, 0, TASKIO_BUFF_LEN) {
    if (io->buff[i] == '\0') return 0;
    if (entry->input_offset >= TASK_DATA_SIZE) return 1;
    entry->data[entry->input_offset++] = io->buff[i];
  }

  return 0;
}

__always_inline int handle_output(pid_t pid, struct task_io *io) {
  struct task_entry __arena *entry = find_entry(pid, false);
  if (!entry) return 0;

  return run_day(entry, io);
}

SEC("tracepoint/syscalls/sys_enter_sched_yield")
int run(void *ctx) {
  struct task_struct *task = bpf_get_current_task_btf();
  if (!task) return 0;

  struct task_io *io = bpf_task_storage_get(&task_io, task, NULL, 0);
  if (!io) return 0;

  pid_t pid = task->pid;
  int ret = io->mode ? handle_output(pid, io) : handle_input(pid, io);
  if (ret == 0) return 0;

  __builtin_memcpy(io->buff, "Error\n", sizeof("Error\n"));
  return 0;
}

SEC("tracepoint/sched/sched_process_exit")
int task_cleanup(void *ctx) {
  struct task_struct *task = bpf_get_current_task_btf();
  if (!task) return 0;

  struct task_io *io = bpf_task_storage_get(&task_io, task, NULL, 0);
  if (!io) return 0;

  delete_entry(task->pid);
  return 0;
}
