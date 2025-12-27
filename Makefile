PWD := ${shell pwd}
KERNEL_DIR ?= /lib/modules/${shell uname -r}/build
DRV_NAME := parametrs

.PHONY: biold run remove install uninstall clean format check

build: 
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) modules

run:
	insmod $(PWD)/$(DRV_NAME).ko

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
	clang-format -i *.c

check:
	./check.sh

