#include <bpf/bpf.h>
#include <errno.h>
#include <sched.h>
#include <stdio.h>
#include <string.h>
#include <sys/pidfd.h>
#include <unistd.h>

#include "shared.h"

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: sudo ./build/run day[a|b] < input.txt\n");
    return 1;
  }

  // parse day
  uint8_t day_id; // day num | part a? | part b?
  {
    const char *s = argv[1];
    size_t len = strlen(s);
    char last = s[len-1];
    if (last == 'a' || last == 'A' || last == 'b' || last == 'B') {
      day_id = (uint8_t)(last == 'a' || last == 'A') | ((uint8_t)(last == 'b' || last == 'B') << 1);
      --len;
    }
    uint8_t num = 0;
    for (int i = 0; i < len; ++i) {
      if (s[i] < '0' || s[i] > '9') {
        fprintf(stderr, "Invalid day format (valid examples: 1a, 12b, 8).\n");
        return 1;
      }
      num = num * 10 + (s[i] - '0');
    }
    day_id |= num << 2;
  }

  struct task_io io = {0};
  io.mode = 0;

  int map_obj = bpf_obj_get("/sys/fs/bpf/task_io");
  if (map_obj < 0) {
    fprintf(stderr, "Failed to open task_io bpf map.\n");
    return 1;
  }

  int pidfd = pidfd_open(getpid(), 0);
  if (pidfd < 0) {
    fprintf(stderr, "Failed to open pidfd.\n");
    return 1;
  }

  // write input in chunks (first byte is day id)
  bool first = true;
  while (true) {
    memset(io.buff, 0, sizeof(io.buff));
    size_t len = TASKIO_BUFF_LEN - 1;
    char *ptr = io.buff;
    if (first) {
      first = false;
      --len;
      ptr[0] = day_id;
      ++ptr;
    }
    size_t n = fread(ptr, 1, len, stdin);
    ptr[n] = '\0';

    if (ferror(stdin)) {
      fprintf(stderr, "Failed to read input.\n");
      return 1;
    }

    if (n == 0) break;

    if (bpf_map_update_elem(map_obj, &pidfd, &io, BPF_ANY) || sched_yield()) {
      fprintf(stderr, "Failed to write input: %s.\n", strerror(errno));
      return 1;
    }
  }
  
  memset(io.buff, 0, sizeof(io.buff));
  io.mode = true;
  if (bpf_map_update_elem(map_obj, &pidfd, &io, BPF_ANY) || sched_yield()) {
    fprintf(stderr, "Failed to request output: %s.\n", strerror(errno));
    return 1;
  }

  if (bpf_map_lookup_elem(map_obj, &pidfd, &io)) {
    fprintf(stderr, "Failed to read output.\n");
    return 1;
  }

  printf("%.*s", TASKIO_BUFF_LEN, io.buff);
  return 0;
}
