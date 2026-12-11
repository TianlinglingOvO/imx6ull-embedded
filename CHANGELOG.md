# 变更日志 (CHANGELOG)

本文件按时间倒序记录嵌入式原理期末大作业（`~/linux/finalhomework/`）的环境变更、源码改动、编译配置与验证结果。

---

## [2026-12-11] 完成基本要求 6：定制 MfgTool 烧录 `rootfs.ext4` 至 eMMC 并全链路实机验收通过

### 修改与归档
- **升级专属 `mfgtool-cjz` 烧录方案**：
  - 将自制 64 MB `build/rootfs.ext4` 拷贝至 `mfgtool-cjz/Profiles/Linux/OS Firmware/files/filesystem/rootfs.ext4`；
  - 更新 `ucl2.xml` 中 `<LIST name="eMMC-cjz">` 第 7 步，移除原出厂 `rootfs.tar.bz2` / `psplash` 流程，改用 `pipe dd of=/dev/mmcblk1p2 bs=1M conv=fsync` + `frf` 直接整块烧写自制 `rootfs.ext4`（30 条 `<CMD>`，烧录速度显著提升）；
  - 更新 `cfg.ini` 中 `[LIST] name = eMMC-cjz`，并将最新 `cfg.ini` 与 `ucl2.xml` 同步留档至仓库 `mfgtool/` 目录。
- 同步更新 `TASKS.md`（表 1 全部 6 项实践开发与实机验证均已 `[x]` 完工，阶段 1 预热 1~3 全部 `[x]`）与 `README.md`。

### 实机验收结果（全部一次性通过）
- 静态全校验（XML 语法、纯 ASCII、`cfg.ini`/`.vbs` 一致性、9 个引用文件存在性与 4 个核心成品 MD5）100% 通过。
- Windows 下通过 USB-OTG（拨码 `01000000`）运行 `Mfgtool2-cjz-eMMC.vbs` 一次性成功刷入 eMMC。
- 拨回 eMMC 启动（`10100110`）端到端实机验证全部通过：
  - **U-Boot**：串口输出 `U-Boot 2016.03-cjz (Dec 09 2026 - 10:50:58 +0800)`、`Board: IMX6ULL-SUTADY EMMC (202410214103 chenjunzhe)`、`DRAM: 512 MiB`、`MMC: FSL_SDHC: 0, FSL_SDHC: 1`，自定义命令 `ciallo` 与 `myinfo` 正常运行；
  - **内核与专属设备树**：自动加载 `zImage`（7,036,728 B）与 `imx6ull-cjz-emmc-7-1024x600.dtb`（39,503 B），7 寸 LCD 屏全屏显示 `deepseeks` 开机图片，系统内 `cat /proc/device-tree/model` 输出 `IMX6ULL-CJZ-EMMC-7-1024x600 (202410214103 chenjunzhe)`；
  - **自制 BusyBox 根文件系统**：离线从 eMMC 挂载 `rootfs.ext4` 成功，打印欢迎语并正常进入 shell，一级目录完整；
  - **LED 字符设备驱动**：`insmod /drivers/cjz_led.ko` 输出 `cjz_led init ok! major=248, minor=0`，`mdev` 自动创建 `/dev/cjz_led`（`248, 0`），运行 `/drivers/cjz_led_app` 后红灯稳定按 SOS 摩斯电码规律闪烁。

---

## [2026-12-11] 完成基本要求 5：LED 字符设备驱动、SOS 测试程序编译并打包进 `rootfs.ext4`

### 新增与修改
- 补全 `drivers/led/cjz_led.c` 中的 `led_switch()`（操作 `GPIO1_DR` bit 3 低电平点亮/高电平熄灭）与 `led_write()`（`copy_from_user` 安全接收 1 字节，兼容数字 `1`/`0` 与字符 `'1'`/`'0'`）。
- 补全 `drivers/led/cjz_led_app.c` 中的 SOS 摩斯电码规律循环（三短 200ms — 三长 600ms — 三短 200ms — 停顿 1500ms）。
- 更新 `.gitignore` 忽略可重建二进制产物 `drivers/led/cjz_led_app` 与 `rootfs-overlay/drivers/`；同步更新 `TASKS.md` 与 `README.md`。

### 验证与交付
- 执行 `make deploy` 编译生成 `cjz_led.ko`（6.8 KB）与 `cjz_led_app`（11 KB），`modinfo` 确认 `vermagic: 4.1.15 SMP preempt mod_unload modversions ARMv7 p2v8`、`license: GPL`、`author: chenjunzhe` 与内核完全匹配。
- 运行 `scripts/build_rootfs.sh` 重新打包 `build/rootfs.ext4`（64 MB），`debugfs` 确认 `/drivers/cjz_led.ko` 与可执行 `/drivers/cjz_led_app` 已成功打入；确认内核已内置 `CONFIG_EXT4_FS=y`。
- 同步最新 `cjz_led.ko`、`cjz_led_app` 至共享目录 `output/drivers/`，更新 `output/rootfs/rootfs.ext4` 及 `output/README.txt` MD5 清单。

---

## [2026-12-10] 存档：搭建基本要求 5（LED 字符设备驱动）极简骨架

### 新增
- 新建 `drivers/led/` 目录并搭建贴合实验五 + 新字符设备教材风格的极简骨架（未引入多余复杂结构）：
  - `drivers/led/Makefile`：支持一键编译 `cjz_led.ko`、`cjz_led_app` 及 `make deploy` 部署到 `rootfs-overlay/drivers/`；
  - `drivers/led/cjz_led.c`：完成 `GPIO1_IO03` 寄存器映射、动态设备号、`cdev`、自动建 `/dev/cjz_led` 节点与逆序卸载框架，预留 `TODO 1`（`led_switch`）与 `TODO 2`（`led_write`）；
  - `drivers/led/cjz_led_app.c`：完成设备打开与 `blink_once()` 辅助函数，预留 `TODO 3`（规律亮灭循环）。
- 同步更新 `TASKS.md`（标记基本要求 5 为进行中 `[-]`）与 `README.md` 目录说明。

---

## [2026-12-09] 完成任务 2.3（表 1 第 4 项）：BusyBox 根文件系统构建与 `rootfs.ext4` 镜像

### 新增与修改
- **BusyBox 1.29.0 交叉编译（`busybox/`）**：
  - 将 `ResourceLibrary/rootsys/busybox-1.29.0.tar.zip` 归档至 `pkg/` 并解压至 `busybox/`，在 `.gitignore` 中新增 `/busybox/`。
  - 修改 `busybox/Makefile`（`CROSS_COMPILE ?= arm-linux-gnueabihf-`、`ARCH ?= arm`），修改 `busybox/libbb/printable_string.c` 与 `busybox/libbb/unicode.c` 解除 `0x7f` 限制支持中文文件名显示。
  - 执行 `make defconfig`、确认动态链接与 Unicode 支持，交叉编译并安装至 `rootfs/`（ARM 32-bit EABI5 动态链接可执行文件，依赖 `libc.so.6` / `libm.so.6` / `libresolv.so.2`）。
- **核心启动配置文件（`rootfs-overlay/etc/`）**：
  - 新增 `inittab`、`fstab`、`init.d/rcS`（启用 `mount -a`、`mdev -s` 及 `/proc/sys/kernel/hotplug` 以支持后续驱动自动建节点、设置 `hostname imx6ull-cjz` 与 `lo` 回环）、`profile`（设置 `PATH`、`UTF-8` 中文环境与 `[root@imx6ull-cjz:\w]# ` 提示符）。
- **脚本化构建与镜像精简优化（`scripts/build_rootfs.sh`）**：
  - 新增一键构建脚本，自动补齐 16 个标准目录、仅拷贝运行时 `.so*` 动态库并执行 `arm-linux-gnueabihf-strip --strip-debug`，将根文件系统体积从平时实验的 **125 MB** 精简至 **6.0 MB**（缩减约 **95%**，为报告六-3 提供优化对比数据）。
  - 使用 `dd` + `mkfs.ext4 -F -L rootfs -O ^metadata_csum,^64bit,^orphan_file -d rootfs/ build/rootfs.ext4` 生成 64 MB（块大小 4096 B）镜像，显式关闭 Ubuntu 24.04 `mke2fs 1.47` 默认新特性以确保 Linux 4.1.15 内核可正常读写挂载。
- **任务分层整理**：重构 `TASKS.md` 阶段 2 为「2A. 必做主线（表 1）」与「2B. 可选拓展池（表 2）」，同步更新 `README.md`。

### 验证与交付
- 经 `e2fsck -fn`、`dumpe2fs -h` 与 `debugfs` 校验：`build/rootfs.ext4` 文件系统健康、不含 4.1.15 不兼容特性、内部 16 个标准一级目录与 `linuxrc` 完整无误（可用空间 ~50 MB）。
- 已将 `build/rootfs.ext4` 拷贝至共享目录 `/mnt/hgfs/linux_share/finalhomework/output/rootfs/rootfs.ext4`，并刷新 `output/README.txt` MD5 校验清单。

---

## [2026-12-09] 完成任务 2.2：创建专属设备树 `imx6ull-cjz-emmc-7-1024x600.dts` 并编出 `.dtb`

### 新增与修改
- 新增专属设备树源码 `kernel/arch/arm/boot/dts/imx6ull-cjz-emmc-7-1024x600.dts`：
  - 通过 `#include "imx6ull-14x14-emmc-7-1024x600-c.dts"` 继承 7 寸 `1024x600` 电容屏与 eMMC 硬件配置；
  - 设置专属板级标识 `model = "IMX6ULL-CJZ-EMMC-7-1024x600 (202410214103 chenjunzhe)"`（开机后可通过 `/proc/device-tree/model` 验证加载生效）；
  - 禁用内核自带心跳灯节点 `leds { status = "disabled"; }`，防止后续自研 LED 字符设备驱动操作 `GPIO1_IO03` 时产生冲突。
- 在 `kernel/arch/arm/boot/dts/Makefile` 注册 `imx6ull-cjz-emmc-7-1024x600.dtb`，更新 `scripts/boot_ram.uuu` 指向新专属 `.dtb`。
- 调整 `TASKS.md` 策略：优先夯实表 1 全部基本要求，第一段拓展（3 分）已完成，二/三段拓展留作按需可选项。

### 验证与交付
- 执行 `make imx6ull-cjz-emmc-7-1024x600.dtb` 生成 39 KB 二进制设备树，经 `dtc -I dtb -O dts` 反编译确认 `model`、`1024x600`（`0x400 x 0x258`）时序及 `leds` 禁用状态均正确生效。
- 同步最新 `imx6ull-cjz-emmc-7-1024x600.dtb` 至共享目录 `output/kernel/` 与 `mfgtool-cjz/Profiles/Linux/OS Firmware/files/boot/`，刷新 `output/README.txt` MD5 校验清单。

---

## [2026-12-09] 统一对外验收主标识为 `cjz`（保留 `sutady` 彩蛋）

### 修改与同步
- 为便于期末验收与老师辨识，将对外主标识与文件名统一规范为 `cjz`，同时保留个人彩蛋：
  - `uboot/Makefile`：`EXTRAVERSION` 由 `-sutady` 改为 `-cjz`（启动首行输出 `U-Boot 2016.03-cjz`）；
  - `uboot/include/configs/mx6ull_alientek_emmc.h`：默认 `fdt_file` 改为 `imx6ull-cjz-emmc-7-1024x600.dtb`；
  - 保留 `checkboard()` 中的 `Board: IMX6ULL-SUTADY EMMC (202410214103 chenjunzhe)` 与 `myinfo` 交互彩蛋。
- 重编 `uboot/u-boot.imx` 并同步迁移共享目录：`mfgtool-sutady/` → `mfgtool-cjz/`（`Mfgtool2-cjz-eMMC.vbs`、`<LIST name="eMMC-cjz">` 及 `u-boot-imx6ull-cjz-emmc.imx` / `zImage-cjz` / `imx6ull-cjz-emmc-7-1024x600.dtb`），更新仓库 `mfgtool/` 与共享区 `output/` 清单，并重新通过静态 XML/文件/二进制字符串全校验。

---

## [2026-12-09] 完成任务 2.1：完善 U-Boot 板级个人标识与自定义命令 Kconfig 化

### 修改与配置
- **板级个人标识**：修改 `uboot/board/freescale/mx6ull_alientek_emmc/mx6ull_alientek_emmc.c` 第 811 行 `checkboard()`，串口启动输出 `Board: IMX6ULL-SUTADY EMMC (202410214103 chenjunzhe)`。
- **自定义命令 Kconfig 化（满足拓展一段 ①）**：
  - 在 `uboot/cmd/Kconfig` 末尾新增 `menu "Custom command (sutady)"`，定义 `CONFIG_CMD_CIALLO` 与 `CONFIG_CMD_MYINFO`；
  - 将 `uboot/cmd/Makefile` 中 `ciallo.o`、`myinfo.o` 升级为 `obj-$(CONFIG_CMD_CIALLO)` / `obj-$(CONFIG_CMD_MYINFO)`；
  - 在 `uboot/configs/mx6ull_alientek_emmc_defconfig` 显式开启 `CONFIG_CMD_CIALLO=y` 与 `CONFIG_CMD_MYINFO=y`。
- **简化编译**：修改 `uboot/Makefile` 第 249~250 行设置 `ARCH = arm` 与 `CROSS_COMPILE = arm-linux-gnueabihf-`，支持直接 `make mx6ull_alientek_emmc_defconfig && make -j12`。

### 验证与交付
- 重新执行 `make mx6ull_alientek_emmc_defconfig`（校验 `.config` 中两个 `CONFIG_CMD_*` 均生效）并编译生成 `uboot/u-boot.imx`（415 KB）。
- 通过 `uuu SDP: boot -f uboot/u-boot.imx` 纯内存实机启动验证，SecureCRT 完整输出 `U-Boot 2016.03-sutady`、`Board: IMX6ULL-SUTADY EMMC (202410214103 chenjunzhe)`、`DRAM: 512 MiB`、`MMC: FSL_SDHC: 0, FSL_SDHC: 1`，且 `help ciallo`、`ciallo`、`myinfo` 均运行正常。
- 同步更新最新 `u-boot.imx` 至共享目录 `output/uboot/u-boot-imx6ull-sutady-emmc.imx` 与 `mfgtool-sutady/Profiles/Linux/OS Firmware/files/boot/u-boot-imx6ull-sutady-emmc.imx`，更新 `output/README.txt` MD5 校验值。

---

## [2026-12-02] 确定期末大作业正式考核实施方案与阶段 2 清单

### 更新
- 研读共享目录 `doc/课程期末考核要求.docx` 与《考查报告模板.docx》，对照梳理 6 项基本要求与三段系统功能拓展（共 8 分）的完成现状与缺口。
- 确定完整技术路线（个人标签 `sutady`，目标拓展满分 8/8）：
  - **第一段（3 分）**：① U-Boot 自定义命令（在已有 `ciallo`/`myinfo` 基础上补齐 `cmd/Kconfig` 开关与板级 `show_board_info()` 个人标识）；
  - **第二段（2 分）**：③ BusyBox 根文件系统开机用户登录（`getty`/`login` + `/etc/passwd` + `/etc/shadow`），并打包自制 `rootfs.ext4` 镜像；
  - **第三段（3 分）**：⑤ 设备树方式描述 LED 字符设备驱动（专属 `imx6ull-sutady-emmc.dts` + `of_get_named_gpio` + 自动建节点 + 并发保护 + 规律亮灭应用）。
- 更新 `TASKS.md`（细化阶段 2 全部子任务至 2.1~2.6）与 `README.md` 后续目录规划。

---

## [2026-11-26] 完成预热 3 制作与校验：`sutady` 专属 MfgTool 烧录工具（待下周三实机刷写）

### 新增与修改
- **确立大作业个人标签 `sutady`**，并同步升级 U-Boot 以防烧录后找不到专属设备树（对应驱动开发指南 39.5.3 节）：
  - 修改 `uboot/Makefile` 第 8 行设置 `EXTRAVERSION = -sutady`；
  - 修改 `uboot/include/configs/mx6ull_alientek_emmc.h` 第 199 行将默认 `fdt_file` 设为 `imx6ull-sutady-emmc-7-1024x600.dtb`；
  - 重新编译生成 `uboot/u-boot.imx`（415 KB），校验镜像内嵌 `U-Boot 2016.03-sutady` 与 `imx6ull-sutady-emmc-7-1024x600.dtb`。
- **搭建并定制专属 MfgTool 烧录包**（`/mnt/hgfs/linux_share/finalhomework/mfgtool-sutady/`）：
  - 保留 `firmware/` 原厂引导固件不动，将专属成品归位至 `files/boot/`（`u-boot-imx6ull-sutady-emmc.imx`、`zImage-sutady`、`imx6ull-sutady-emmc-7-1024x600.dtb`）与 `files/psplash/`（`psplash`、`psplash-write`）；
  - 新建启动脚本 `Mfgtool2-sutady-eMMC.vbs`（指向 `-l "eMMC-sutady"`）；
  - 在 `Profiles/Linux/OS Firmware/ucl2.xml` 中新增完整纯 ASCII `<LIST name="eMMC-sutady">`（43 条 `<CMD>`），一条龙集成预热 1 的 U-Boot、预热 2 的全屏 `deepseeks` 内核 Logo + `deepseek_taffy` 进度条及专属 `.dtb` 命名。
- **仓库归档与文档同步**：
  - 新增 `mfgtool/` 目录留存 `Mfgtool2-sutady-eMMC.vbs` 与 `ucl2.xml` 配置以便 Git 版本管理；
  - 更新 Windows 共享成品区 `/mnt/hgfs/linux_share/finalhomework/output/` 中的新版 `sutady` U-Boot、`.dtb` 副本及 `README.txt` MD5 清单；
  - 同步更新 `TASKS.md`（预热 3 配置项标 `[x]`，实机烧录标 `[!]` 待下周三平时实验结束后执行）与 `README.md`。

### 验证结果
- 通过自动化脚本完成静态全量校验：`ucl2.xml` 纯 ASCII 无编码隐患、`<LIST name="eMMC-sutady">` XML 解析无误、12 个引用文件全部存在且非空、5 个自编成品 MD5 与 `~/linux/finalhomework/` 源码编译产物 100% 一致。
- 暂未刷写板端 eMMC（保留当前 Lab3 实验环境，待下周三实验结束后再双击 `Mfgtool2-sutady-eMMC.vbs` 实机验收）。

---

## [2026-11-25] 完成预热 2：自定义内核全屏开机 Logo 与 `psplash` 进度条动画

### 新增与修改
- **内核开机 Logo（`kernel/`）**：
  - 将正点原子出厂内核 v2.7（`linux-imx-4.1.15-2.1.0-g3dc0a4b-v2.7.tar.bz2`）解压至独立目录 `kernel/`，原始内核压缩包归档至 `pkg/`。
  - 将 `deepseeks.png`（`1376x768` RGBA）无变形缩放并白底居中填充为 `1024x600`（归档于 `assets/logo/deepseeks_1024x600.png`），经 `netpbm` 转为 221 色 ASCII `P3` 格式替换 `kernel/drivers/video/logo/logo_linux_clut224.ppm`。
  - 修复全屏 Logo 居中偏移硬编码：更新 `kernel/drivers/video/fbdev/core/fbmem.c`（恢复 `image.dx = 0; image.dy = y;`）与 `kernel/drivers/video/console/fbcon.c`（注释旧 `428x214` 高度偏移累加行，避免 `logo_lines > vc->vc_bottom` 导致跳过显示）。
  - 适配 Ubuntu 24.04 编译环境：`kernel/scripts/dtc/dtc-lexer.lex.c_shipped` 为 `yylloc` 添加 `extern`；`kernel/Makefile` 配置默认 `ARCH ?= arm` 与 `CROSS_COMPILE ?= arm-linux-gnueabihf-`。
  - 使用 `imx_v7_defconfig` 交叉编译生成 `zImage`（6.8 MB）与 7 寸电容屏设备树 `imx6ull-14x14-emmc-7-1024x600-c.dtb`（39 KB）。
- **`psplash` 开机进度条动画（`psplash/`）**：
  - 从 Yocto 官方仓库拉取 `psplash` 源码至 `psplash/`。
  - 准备 `420x420` 主 Logo（`assets/psplash/deepseek_taffy_420x420.png`）与定制 `460x28` 圆角蓝白进度条框（`assets/psplash/psplash_bar_460x28.png`），替换至 `psplash/base-images/`。
  - 修改 `psplash/psplash-colors.h` 为纯白背景（`0xff,0xff,0xff`）+ 深蓝/淡蓝进度条配色；修改 `psplash/configure.ac` 将旧宏 `AM_CONFIG_HEADER` 更新为 `AC_CONFIG_HEADERS` 适配 Ubuntu 24.04 `automake`。
  - 使用 `arm-linux-gnueabihf-gcc` 交叉编译生成 `psplash`（544 KB）与 `psplash-write`（14 KB）。
- **调试脚本与仓库整理**：
  - 新增 `scripts/boot_ram.uuu` 支持通过 `uuu` 纯内存加载 U-Boot + 内核 + 设备树。
  - 更新 `.gitignore` 忽略 `kernel/`、`psplash/` 上游/生成文件与大体积 `.ppm`，仅精准跟踪自研改动与轻量 PNG 素材；同步更新 `TASKS.md` 与 `README.md`。

### 验证与交付
- 实机通过 `uuu` 走 USB OTG 纯内存加载验证（零改写 eMMC）：
  - 使用 `scripts/boot_ram.uuu` 挂载 eMMC 根文件系统验证 7 寸 LCD 全屏显示 `deepseeks` 内核开机 Logo 通过；
  - 打包纯内存演示 `initramfs`（`build/psplash-demo/`，含自编译 `psplash`、`psplash-write` 及演示 `/linuxrc`），通过 `uuu` 全自动实机验证完整连播：**全屏 `deepseeks` 开屏（4s）→ `deepseek_taffy` 纯白底 + 蓝白进度条 0%→100% 流畅加载**（支持串口回车重播）。
- 整理 Windows 共享目录 `/mnt/hgfs/linux_share/finalhomework/output/`，按 `uboot/`、`kernel/`、`psplash/` 分类归档全部已验证成品并生成 `README.txt` 清单。

---

## [2026-11-25] 完成预热 1：U-Boot 自定义命令（`ciallo` / `myinfo`）与实机验证

### 新增与修改
- 解压正点原子 U-Boot (`uboot-imx-rel_imx_4.1.15_2.1.0_ga_alientek_v2.4`) 至独立目录 `uboot/`（原始压缩包存放于 `pkg/`）。
- 新增自定义命令 `ciallo`（`uboot/cmd/ciallo.c`）：在 U-Boot 命令行输出 `Ciallo～(∠・ω < )⌒ ☆`，支持回车重复执行，并针对 SecureCRT 东亚模糊宽度字符排版调整间距。
- 新增自定义命令 `myinfo`（`uboot/cmd/myinfo.c`）：打印个人标识 `chenjunzhe-202410214103`，基于 U-Boot 原生 `cli_readline()` 实现交互式 `y/n` 确认、首尾空白裁剪、空输入与非法字符拦截及 `Ctrl+C` 中断退出。
- 在 `uboot/cmd/Makefile` 注册 `ciallo.o` 与 `myinfo.o`。
- 更新 `.gitignore`：忽略 `pkg/` 及 `uboot/` 大型上游源码树，仅精准跟踪 `uboot/cmd/ciallo.c`、`uboot/cmd/myinfo.c` 与 `uboot/cmd/Makefile`。
- 同步更新 `TASKS.md` 与 `README.md`（补充 U-Boot 编译与 `uuu` 纯内存调试说明）。

### 验证与交付
- 使用 `mx6ull_alientek_emmc_defconfig` 交叉编译生成 `uboot/u-boot.imx`（415 KB），`nm`/`strings` 校验 `_u_boot_list_2_cmd_2_ciallo`、`_u_boot_list_2_cmd_2_myinfo` 符号与字符串均正确链接。
- Ubuntu 宿主机安装 NXP 官方 `uuu` 工具，开发板拨码 `01000000`（USB 模式）执行 `sudo uuu SDP: boot -f uboot/u-boot.imx` 纯内存启动（零改写 eMMC），通过 SecureCRT（UTF-8 + 新宋体）实机验证 `help ciallo`、`ciallo`、`help myinfo`、`myinfo` 各分支全部通过。
- 已将最终编译产物拷贝至 Windows 共享目录 `/mnt/hgfs/linux_share/finalhomework/u-boot.imx`。

---

## [2026-11-25] 补充 README 同步检查机制

### 更新
- 在 `/home/cjz/AGENTS.md` 补充 `README.md` 同步维护规范（新增顶层模块/目录、完成阶段功能或调整编译/烧录方式时同步更新）。
- 升级 `~/.gemini/config/hooks/stop_progress_check.py`：在保留原有 `TASKS.md` / `CHANGELOG.md` 智能检测的基础上，新增“顶层模块目录新增”与“构建脚本变动”检测，仅在结构或构建方式变化且 `README.md` 未更新时触发轻量提醒。

---

## [2026-11-25] 初始化本地 Git 仓库并完成首次推送

### 新增与验证
- 新增嵌入式项目专用 `.gitignore`（忽略编译产物、固件镜像、大体积压缩包、上游源码目录 `upstream/`、Qt 临时文件及敏感凭证）。
- 新增项目说明文档 `README.md`。
- 在 `~/linux/finalhomework/` 初始化 Git 仓库（默认分支 `main`），启用 `core.hooksPath = scripts/git-hooks`，关联远程仓库 `https://github.com/TianlinglingOvO/imx6ull-embedded.git`。
- 完成首次推送并校验 `main...origin/main` 同步正常，阶段 0 准备工作全部完成。

---

## [2026-11-25] 完成 Git 与 GitHub CLI 认证配置

### 完成
- 配置全局 Git 身份信息（`user.name` / `user.email`）并完成 `gh auth login --insecure-storage` 登录账号 `TianlinglingOvO`（HTTPS 协议，`repo` / `workflow` 等权限就绪）。
- 执行 `gh auth setup-git`，确保后续 `git push` / `git pull` 自动走 `gh` 认证。

---

## [2026-11-25] 配置 Antigravity Hook 与工作区规则

### 新增
- 新增工作区规则 `/home/cjz/AGENTS.md`，固化期末大作业与平时实验的目录隔离红线、只读权限约束及 `TASKS.md` / `CHANGELOG.md` 同步维护规范。
- 新增全局 Antigravity 钩子配置 `~/.gemini/config/hooks.json` 及 3 个脚本（`~/.gemini/config/hooks/`）：
  - `session_start_brief.py`（`SessionStart`）：新开对话自动读取并注入 `TASKS.md` 待办进度与最新 `CHANGELOG.md` 记录。
  - `pre_tool_guard.py`（`PreToolUse`，匹配 `write_file|edit_file`）：对 `/mnt/hgfs/linux_share/`（`finalhomework/` 以外）、平时实验目录及 `/rootfs` 的写入操作强制弹出确认（`force_ask`）。
  - `stop_progress_check.py`（`Stop`）：智能检测 `~/linux/finalhomework/` 下的实质文件变动，仅在有文件变动且 `TASKS.md` 与 `CHANGELOG.md` 均未更新时提醒检查一次（支持 Git/非 Git 模式，内置 `continuationActive` 防循环）。
- 在 `~/linux/finalhomework/scripts/git-hooks/pre-commit` 预置 Git 提交前检查钩子模板（建库时通过 `git config core.hooksPath scripts/git-hooks` 即可启用）。

---

## [2026-11-25] 环境与工具初始化

### 新增
- 创建独立大作业工作目录 `~/linux/finalhomework/`，与平时实验目录（`uboot`、`kernel`、`busybox`、`tftp`、`/rootfs`）完全隔离。
- 安装 GitHub CLI `gh` `v2.105.0` 至 `/usr/local/bin/gh`。
- 在 `~/.local/bin` 建立便捷软链接：`fd` -> `fdfind`、`bat` -> `batcat`，并将 `~/.local/bin` 追加到 `~/.bashrc` 的 `PATH` 末尾（保持 Linaro 4.9.4 交叉编译器优先级不变）。
- 通过 `apt` 安装大作业所需的辅助工具与构建依赖：
  - 图像与开机画面工具：`netpbm`、`imagemagick`、`libgdk-pixbuf-2.0-dev`
  - 构建系统依赖：`autoconf`、`automake`、`libtool`
  - 代码与文件处理：`dos2unix`、`universal-ctags`、`p7zip-full`、`unar`、`picocom`
- 创建项目跟踪文件 `TASKS.md` 与 `CHANGELOG.md`。

### 检查记录
- 确认系统已预装：`git 2.43.0`、`rg`、`tree`、`jq`、`pdftotext`、`pdfinfo`、`dtc`、`mkimage`、`bison`、`flex`、`libncurses-dev`、`libssl-dev`、`bc`、`cpio`、`rsync`、`lzop`、`xxd`、`patch`、`arm-linux-gnueabihf-gcc (Linaro 4.9.4)`、`python3` + `Pillow`。
- 只读查阅 `/mnt/hgfs/linux_share/实验进度记录.md` 与 `/mnt/hgfs/linux_share/finalhomework/期末大作业考核要求.md`，未改动任何共享目录上级或往期实验文件。
