/*
 * 用户态 LED 规律亮灭测试程序
 * 作者：chenjunzhe (cjz, 202410214103)
 * 用法：./cjz_led_app
 */

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

#define LED_DEV "/dev/cjz_led"

static void set_led(int fd, unsigned char val)
{
	write(fd, &val, 1);
}

/* 辅助函数：点亮 on_ms 毫秒，再熄灭 off_ms 毫秒 */
static void blink_once(int fd, int on_ms, int off_ms)
{
	set_led(fd, 1);
	usleep(on_ms * 1000);
	set_led(fd, 0);
	usleep(off_ms * 1000);
}

int main(void)
{
	int fd = open(LED_DEV, O_RDWR);
	if (fd < 0) {
		perror("open /dev/cjz_led failed");
		return -1;
	}

	printf("cjz_led_app running: SOS pattern (Ctrl+C to stop)\n");

	/*
	 * TODO 3：用 while(1) 和 blink_once(fd, 亮ms, 灭ms) 写出规律亮灭
	 * 例如 SOS 摩斯电码规律：
	 *   - 三短：for 循环 3 次 blink_once(fd, 200, 200);
	 *   - 间隔：usleep(400 * 1000);
	 *   - 三长：for 循环 3 次 blink_once(fd, 600, 200);
	 *   - 间隔：usleep(400 * 1000);
	 *   - 三短：for 循环 3 次 blink_once(fd, 200, 200);
	 *   - 每轮停顿：usleep(1500 * 1000);
	 */
	while (1) {
		/* 请在这里完成 TODO 3 */
	}

	close(fd);
	return 0;
}
