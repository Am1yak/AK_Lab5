ifneq ($(KERNELRELEASE),)
obj-m := hello1/ hello2/
else

KDIR ?= /root/repos/linux-stable
PWD := $(shell pwd)

default:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

endif
