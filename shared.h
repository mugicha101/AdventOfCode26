#ifndef __SHARED_H
#define __SHARED_H

#ifdef __BPF__
#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#endif

#include "arena.h"

#if !defined(__BPF__) && !defined(__VMLINUX_H__)
#include <stdint.h>
#endif

// shared BPF and userspace structures
// since entries can't be very big, use chunked input
// buff must end in '\0'

#define TASKIO_BUFF_LEN 4096
#define TASK_DATA_SIZE (1 << 20)
#define MAX_TASK_ENTRIES 64

struct task_io {
  char buff[TASKIO_BUFF_LEN];
  bool mode; // 0 if userspace writing chunked input, 1 if userspace reading output
};

struct task_entry {
  uint64_t owner_pid;
  uint64_t input_offset;
  char data[TASK_DATA_SIZE];
};

#endif
