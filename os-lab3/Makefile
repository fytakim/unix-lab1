obj-m += tsulab.o

KDIR ?= /lib/modules/$(shell uname -r)/build

.PHONY: all clean

all:
	@set -e; \
	build_dir=$$(mktemp -d /tmp/tsulab-build-XXXXXX); \
	trap 'rm -rf "$$build_dir"' EXIT; \
	cp tsulab.c Makefile "$$build_dir/"; \
	$(MAKE) -C "$(KDIR)" M="$$build_dir" modules; \
	cp "$$build_dir/tsulab.ko" .

clean:
	rm -f tsulab.ko
