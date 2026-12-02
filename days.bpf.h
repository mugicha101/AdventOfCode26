#ifndef __DAYS_BPF_H
#define __DAYS_BPF_H

#include "shared.h"
#include "days/day1.bpf.h"
#include "days/day2.bpf.h"

static __always_inline int run_day(struct task_entry __arena *entry, struct task_io *io) {
  uint8_t day_id = entry->data[0];
  uint8_t day_num = day_id >> 2;
  bool part_a = day_id & 1;
  bool part_b = day_id & 2;
  size_t out_len = 0;
  int ret;

  #define RUN_DAY(N) \
  case N: \
    if (part_a && (ret = day##N##a(entry, io, &out_len))) return ret; \
    if (part_b && (ret = day##N##b(entry, io, &out_len))) return ret; \
    break;

  switch (day_id) {
    RUN_DAY(1)
    default:
      return 1;
  }

  if (out_len >= TASKIO_BUFF_LEN) out_len = TASKIO_BUFF_LEN - 1;
  io->buff[out_len] = '\0';

  return 0;
}

#endif