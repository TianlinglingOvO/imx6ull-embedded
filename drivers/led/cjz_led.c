/*
 * I.MX6ULL LED 字符设备驱动（GPIO1_IO03，低电平点亮）
 * 作者：chenjunzhe (cjz, 202410214103)
 * 参考：实验五 led.c + 新字符设备驱动框架（动态设备号 + cdev + 自动创建 /dev 节点）
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/io.h>

#define LED_NAME	"cjz_led"
#define LED_OFF		0
#define LED_ON		1

/* GPIO1_IO03 物理寄存器地址（与实验五完全一致） */
#define CCM_CCGR1_BASE		0x020C406C
#define SW_MUX_GPIO1_IO03_BASE	0x020E0068
#define SW_PAD_GPIO1_IO03_BASE	0x020E02F4
#define GPIO1_DR_BASE		0x0209C000
#define GPIO1_GDIR_BASE		0x0209C004

/* 映射后的虚拟地址 */
static void __iomem *CCM_CCGR1;
static void __iomem *SW_MUX_GPIO1_IO03;
static void __iomem *SW_PAD_GPIO1_IO03;
static void __iomem *GPIO1_DR;
static void __iomem *GPIO1_GDIR;

/* 字符设备相关变量 */
static dev_t led_devid;		/* 设备号 */
static struct cdev led_cdev;	/* cdev 字符设备结构体 */
static struct class *led_class;	/* 设备类（用于自动创建 /dev 节点） */
static struct device *led_dev;	/* 设备节点 /dev/cjz_led */

/* 控制 LED 亮灭（GPIO1_IO03 低电平点亮，高电平熄灭） */
static void led_switch(u8 sta)
{
	u32 val;

	val = readl(GPIO1_DR);
	if (sta == LED_ON)
		val &= ~(1 << 3);
	else
		val |= (1 << 3);
	writel(val, GPIO1_DR);
}

static int led_open(struct inode *inode, struct file *filp)
{
	return 0;
}

static int led_release(struct inode *inode, struct file *filp)
{
	return 0;
}

/* 接收用户态写过来的 1 个字节（兼容数字 1/0 与字符 '1'/'0'） */
static ssize_t led_write(struct file *filp, const char __user *buf,
			 size_t cnt, loff_t *offt)
{
	unsigned char databuf[1];

	if (cnt == 0)
		return 0;

	if (copy_from_user(databuf, buf, 1) != 0)
		return -EFAULT;

	if (databuf[0] == LED_ON || databuf[0] == '1')
		led_switch(LED_ON);
	else if (databuf[0] == LED_OFF || databuf[0] == '0')
		led_switch(LED_OFF);

	return cnt;
}

static struct file_operations led_fops = {
	.owner   = THIS_MODULE,
	.open    = led_open,
	.write   = led_write,
	.release = led_release,
};

static int __init led_init(void)
{
	u32 val;

	/* 1. 寄存器物理地址映射（同实验五） */
	CCM_CCGR1         = ioremap(CCM_CCGR1_BASE, 4);
	SW_MUX_GPIO1_IO03 = ioremap(SW_MUX_GPIO1_IO03_BASE, 4);
	SW_PAD_GPIO1_IO03 = ioremap(SW_PAD_GPIO1_IO03_BASE, 4);
	GPIO1_DR          = ioremap(GPIO1_DR_BASE, 4);
	GPIO1_GDIR        = ioremap(GPIO1_GDIR_BASE, 4);

	/* 2. 使能 GPIO1 时钟、复用为 GPIO1_IO03、设为输出、默认熄灭 */
	val = readl(CCM_CCGR1);
	val |= (3 << 26);
	writel(val, CCM_CCGR1);

	writel(0x5, SW_MUX_GPIO1_IO03);
	writel(0x10B0, SW_PAD_GPIO1_IO03);

	val = readl(GPIO1_GDIR);
	val |= (1 << 3);
	writel(val, GPIO1_GDIR);

	led_switch(LED_OFF);

	/* 3. 动态申请设备号 */
	alloc_chrdev_region(&led_devid, 0, 1, LED_NAME);

	/* 4. 注册 cdev */
	cdev_init(&led_cdev, &led_fops);
	cdev_add(&led_cdev, led_devid, 1);

	/* 5. 自动创建设备节点 /dev/cjz_led */
	led_class = class_create(THIS_MODULE, LED_NAME);
	led_dev = device_create(led_class, NULL, led_devid, NULL, LED_NAME);

	printk("cjz_led init ok! major=%d, minor=%d\n",
	       MAJOR(led_devid), MINOR(led_devid));
	return 0;
}

static void __exit led_exit(void)
{
	led_switch(LED_OFF);

	/* 按申请的逆序释放资源 */
	device_destroy(led_class, led_devid);
	class_destroy(led_class);
	cdev_del(&led_cdev);
	unregister_chrdev_region(led_devid, 1);

	iounmap(CCM_CCGR1);
	iounmap(SW_MUX_GPIO1_IO03);
	iounmap(SW_PAD_GPIO1_IO03);
	iounmap(GPIO1_DR);
	iounmap(GPIO1_GDIR);

	printk("cjz_led exit ok!\n");
}

module_init(led_init);
module_exit(led_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("chenjunzhe");
