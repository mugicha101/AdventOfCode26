.PHONY: all clean

# need clang-22 for arena memory
CLANG := clang-22

all:
	mkdir -p build
	$(CLANG) -O2 -g -target bpf -D__TARGET_ARCH_x86 -c core.bpf.c -o build/core.bpf.o
	bpftool gen skeleton build/core.bpf.o > build/core.skel.h
	cc -O2 -g -Ibuild run.c -o build/run -lbpf

clean:
	rm -rf build
