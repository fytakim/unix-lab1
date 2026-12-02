obj-m += blkzero.o

KDIR ?= /lib/modules/$(shell uname -r)/build

.PHONY: all clean

all:
	@set -e; \
	build_dir=$$(mktemp -d /tmp/blkzero-build-XXXXXX); \
	trap 'rm -rf "$$build_dir"' EXIT; \
	cp blkzero.c Makefile "$$build_dir/"; \
	$(MAKE) -C "$(KDIR)" M="$$build_dir" modules; \
	cp "$$build_dir/blkzero.ko" .

clean:
	rm -f blkzero.ko
