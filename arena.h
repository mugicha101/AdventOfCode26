// useful scx helpers from scx/bpf_arena_common.bpf.h

#ifndef __ARENA_H
#define __ARENA_H

#if defined(__BPF_FEATURE_ADDR_SPACE_CAST) && !defined(BPF_ARENA_FORCE_ASM)
#define __arena __attribute__((address_space(1))) __attribute__((btf_type_tag("arena")))
#define __arena_global __attribute__((address_space(1)))
#define cast_kern(ptr) /* nop for bpf prog. emitted by LLVM */
#define cast_user(ptr) /* nop for bpf prog. emitted by LLVM */
#else
#define __arena __attribute__((btf_type_tag("arena")))
#define __arena_global SEC(".addr_space.1")
#define cast_kern(ptr) bpf_addr_space_cast(ptr, 0, 1)
#define cast_user(ptr) bpf_addr_space_cast(ptr, 1, 0)
#endif

#ifdef __BPF__

// return an aligned view inside an existing buffer or NULL if it won't fit.
static __always_inline void __arena *arena_view(void __arena *base, __u64 capacity,
                                               __u64 offset, __u64 size, __u64 align) {
  if (offset > capacity) return NULL;
  __u64 available = capacity - offset;
  __u64 padding = -((__u64)base + offset) & (align - 1);
  if (padding > available || size > available - padding) return NULL;
  return (char __arena *)base + offset + padding;
}

#define arena_struct(type, buffer, capacity, offset) \
  ((type __arena *)arena_view(buffer, capacity, offset, sizeof(type), _Alignof(type)))
#endif

#endif
