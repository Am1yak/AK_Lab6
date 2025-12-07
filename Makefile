ifneq ($(KERNELRELEASE),)

obj-m := hello_bug.o

ccflags-y += -g -O0 -fno-omit-frame-pointer
ccflags-y += -Wall -Wextra

else

KDIR ?= /root/repos/linux-stable
PWD := $(shell pwd)

ARCH ?= arm
CROSS_COMPILE ?= arm-linux-gnueabihf-

default:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

endif
