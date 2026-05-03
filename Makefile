PWD := ${shell pwd}
DRV_NAME := project_work
BUILD_DIR := $(PWD)/build

CROSS_COMPILE := /home/mechanic/Projects/linux/otus/projectWork/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-linux-gnueabihf/bin/arm-none-linux-gnueabihf-
ARCH := arm
KERNEL_DIR := /home/mechanic/Projects/linux/otus/projectWork/linux-5.4.31 

.PHONY: build clean format check 

build:
	mkdir -p $(BUILD_DIR)
	bear --output $(BUILD_DIR)/compile_commands.json -- \
	$(MAKE) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) -C $(KERNEL_DIR) M=$(PWD) modules

clean:
	$(MAKE) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) -C $(KERNEL_DIR) M=$(PWD) clean 

format:
	find src -type f \( -name "*.c" -o -name "*.h" \) \
		-exec clang-format -i {} +

check:
	./check.sh

