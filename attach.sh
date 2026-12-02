#!/bin/sh
set -e
sudo bpftool prog loadall build/core.bpf.o /sys/fs/bpf/aoc_run autoattach
sudo bpftool link show pinned /sys/fs/bpf/aoc_run/run
sudo bpftool link show pinned /sys/fs/bpf/aoc_run/task_cleanup
