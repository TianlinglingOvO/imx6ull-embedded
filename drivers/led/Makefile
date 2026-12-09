# ==============================================================================
# 嵌入式原理期末大作业 — LED 字符设备驱动与测试程序 Makefile
# 作者：chenjunzhe (cjz, 202410214103)
# ==============================================================================

KDIR := /home/cjz/linux/finalhomework/kernel
PWD  := $(shell pwd)
CC   := arm-linux-gnueabihf-gcc

obj-m := cjz_led.o

.PHONY: all module app clean deploy

all: module app

module:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- modules

app: cjz_led_app.c
	$(CC) -O2 -Wall cjz_led_app.c -o cjz_led_app

deploy: all
	mkdir -p /home/cjz/linux/finalhomework/rootfs-overlay/drivers
	cp cjz_led.ko cjz_led_app /home/cjz/linux/finalhomework/rootfs-overlay/drivers/
	chmod +x /home/cjz/linux/finalhomework/rootfs-overlay/drivers/cjz_led_app
	@echo "[OK] 已部署 cjz_led.ko 与 cjz_led_app 至 rootfs-overlay/drivers/"

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- clean
	rm -f cjz_led_app
