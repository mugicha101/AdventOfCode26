
#include "../shared.h"

struct day1_counter {

};

__always_inline int solve(struct task_entry __arena *entry, struct task_io *io, size_t *out_len, bool part_b) {
  struct day1_counter __arena *cnt = arena_struct(struct day1_counter, entry->data, TASK_DATA_SIZE, entry->input_offset);
  if (!cnt) return 1;

  // TODO
}

__always_inline int day1a(struct task_entry __arena *entry, struct task_io *io, size_t *out_len) {
  return solve(entry, io, out_len, false);
}

__always_inline int day1b(struct task_entry __arena *entry, struct task_io *io, size_t *out_len) {
  return solve(entry, io, out_len, true);
}
