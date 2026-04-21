PWD := ${shell pwd}
KERNEL_DIR ?= /lib/modules/${shell uname -r}/build
DRV_NAME := kernel_workqueue
BUILD_DIR := $(PWD)/build

.PHONY: build run remove install uninstall clean format check 

build:
	mkdir -p $(BUILD_DIR)
	bear --output $(BUILD_DIR)/compile_commands.json -- \
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) modules

run:
	insmod $(PWD)/$(DRV_NAME).ko fifo_size=64 num_events=500 interval_us=170 consumer_type=0

remove:
	rmmod $(DRV_NAME).ko

install:
	cp ${DRV_NAME}.ko /lib/modules/$(shell uname -r)
	/sbin/depmod -a
	/sbin/modprobe $(DRV_NAME)

uninstall:
	/sbin/modprobe -r ${DRV_NAME}
	rm -f /lib/modules/$(shell uname -r)/$(DRV_NAME).ko
	/sbin/depmod -a

clean:
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) clean

format:
	find src -type f \( -name "*.c" -o -name "*.h" \) \
		-exec clang-format -i {} +

check:
	./check.sh

