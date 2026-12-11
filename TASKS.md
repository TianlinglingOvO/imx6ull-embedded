# 嵌入式原理期末大作业 — 任务清单 (TASKS)

> **工作区**：`~/linux/finalhomework/`（与平时实验严格隔离）
> **共享资料目录**：`/mnt/hgfs/linux_share/finalhomework/`（仅此目录及子目录可读写，上级目录及往期 `Lab*` 目录只读）
> **变更日志**：见 [`CHANGELOG.md`](./CHANGELOG.md)

状态说明：`[ ]` 待办 · `[-]` 进行中 · `[x]` 已完成 · `[!]` 阻塞/待确认

---

## 阶段 0：环境与工程初始化

- [x] 检查交叉编译工具链、基础命令与工作目录隔离
- [x] 创建独立大作业工作区 `~/linux/finalhomework/`
- [x] 安装开发辅助工具（`gh`、图像处理与 `psplash` 编译依赖、解压与代码索引工具等）
- [x] 建立任务清单（`TASKS.md`）与变更日志（`CHANGELOG.md`）跟踪机制
- [x] 配置 Antigravity 生命周期 Hook、工作区规则（`AGENTS.md`）与 Git `pre-commit` 钩子模板
- [x] 配置 Git 身份信息（`user.name` / `user.email`）并完成 `gh auth login` 登录 GitHub
- [x] 在 `~/linux/finalhomework/` 初始化 Git 仓库与 `.gitignore`，启用 `pre-commit` 钩子并关联 GitHub 远程仓库（已完成首次推送至 `origin/main`）

## 阶段 1：预热任务（来自 `期末大作业考核要求.md`）

- [x] **预热 1 — U-Boot 自定义命令**
  - [x] 准备独立的大作业 U-Boot 源码与编译脚本
  - [x] 修改 U-Boot 源码，实现自定义命令（`ciallo`、`myinfo`）并在开发板 U-Boot 命令行通过 `uuu` 纯内存启动验证执行
- [x] **预热 2 — 修改内核开机画面与进度条动画**
  - [x] 准备独立的大作业 Linux 内核源码（正点原子 v2.7）与编译配置
  - [x] 制作并替换自定义内核开机 Logo（`1024x600` 全屏 `deepseeks`）及 `fbmem.c`/`fbcon.c` 全屏显示验证
  - [x] 拉取、定制配色与图片（`deepseek_taffy` + 蓝白进度条）并交叉编译 `psplash`，通过 `uuu` 纯内存 `initramfs` 实机验证 0%→100% 动画效果
- [x] **预热 3 — 制作专属 MfgTool 烧录工具（主标识：`cjz`）**
  - [x] 获取 MfgTool 基础包（复用 `ResourceLibrary/developmentTools/mfgtool-1.zip` 解压搭建 `mfgtool-cjz/`）
  - [x] 修改 U-Boot 版本标签（`-cjz`）与默认 `fdt_file`（`imx6ull-cjz-emmc-7-1024x600.dtb`），更新专属 `.vbs`、`cfg.ini` 与 `ucl2.xml` 并通过静态 XML/文件/MD5 全校验
  - [x] 实机验证专属 MfgTool 烧录流程（已升级为烧录自制 `rootfs.ext4`，并完成 eMMC 实机启动验收）

## 阶段 2：期末大作业正式考核实施（对照 `doc/课程期末考核要求.docx`）

> **项目名称**：基于 I.MX6ULL 的嵌入式 Linux 系统构建与驱动开发（主标识：`cjz` · 彩蛋：`sutady`）
> **策略说明**：清晰区分为 **「必做主线（表 1）」** 与 **「可选拓展池（表 2）」**——优先 100% 夯实必做主线，拓展项按余力决定，不构成负担。

### 2A. 必做主线（表 1 基本要求 1~6 + 交付材料）

- [x] **基本要求 1 — 开发环境搭建**：交叉编译链（Linaro 4.9.4）、串口、TFTP/NFS 就绪
- [x] **基本要求 2 — U-Boot 移植与个性化**
  - [x] `EXTRAVERSION=-cjz`、默认 `fdt_file=imx6ull-cjz-emmc-7-1024x600.dtb`、`checkboard()` 打印 `Board: IMX6ULL-SUTADY EMMC (202410214103 chenjunzhe)`，已实机验证
- [x] **基本要求 3 — 内核移植、开机图片与专属设备树**
  - [x] `1024x600` 全屏 `deepseeks` 开机 Logo 实机验证通过
  - [x] 创建 `imx6ull-cjz-emmc-7-1024x600.dts`（个人 `model` + 禁用原厂 `leds` 心跳灯）并编出 `.dtb`
- [x] **基本要求 4 — BusyBox 根文件系统与 `rootfs.ext4` 镜像**
  - [x] 解压并交叉编译安装 `busybox-1.29.0` 至 `rootfs/`（含中文显示支持）
  - [x] 在 `rootfs-overlay/etc/` 编写 4 个核心启动配置（`inittab`、`fstab`、`init.d/rcS`、`profile`）
  - [x] 编写并运行 `scripts/build_rootfs.sh`，精简动态库至 `6.0 MB`（较平时实验 `125 MB` 缩减 95%），打包兼容 Linux 4.1.15 的 64 MB `build/rootfs.ext4` 并通过 `e2fsck`/`dumpe2fs`/`debugfs` 校验
- [x] **基本要求 5 — LED 字符设备驱动与规律亮灭测试程序**
  - [x] 搭建极简教材风格 `drivers/led/` 骨架（`Makefile`、`cjz_led.c`、`cjz_led_app.c`）
  - [x] 补全 `cjz_led.c`（`led_switch`、`led_write`）与 `cjz_led_app.c`（SOS 摩斯电码规律亮灭）
  - [x] 编译生成 `cjz_led.ko`（`vermagic: 4.1.15`）与 `cjz_led_app`，部署至 `rootfs-overlay/drivers/` 并重新打包校验 `build/rootfs.ext4`（待第 6 项刷入 eMMC 后实机点亮验收）
- [x] **基本要求 6 — 定制 MfgTool 烧录 `rootfs.ext4` 与 eMMC 启动实机验收**
  - [x] 更新 `mfgtool-cjz`（`cfg.ini` 默认 `eMMC-cjz`、`ucl2.xml` 改用 `pipe dd` 烧写自制 `rootfs.ext4`），通过全部 6 项静态校验并经 USB-OTG 一次性成功刷入 eMMC
  - [x] 切回 eMMC（`10100110`）启动完成全链路实机验收：U-Boot 标识与 `ciallo`/`myinfo`、7 寸屏全屏 `deepseeks` 开机图、专属设备树 `model`、自制 `rootfs.ext4` 离线启动、`insmod /drivers/cjz_led.ko` 自动建 `/dev/cjz_led`（major=248）及 `cjz_led_app` SOS 规律亮灭全部通过
- [ ] **交付材料与考查报告（附录 A & B）**
  - [ ] 拍摄 ≤3 分钟 eMMC 启动全过程演示视频（上电 → 开机图 → 命令行 → LED 规律亮灭）
  - [ ] 打包源码补丁、`.config`/`.dts`、驱动与测试程序、rootfs 脚本与镜像，按模板完成 12 页+ 考查报告并推送最终代码

### 2B. 可选拓展池（表 2 三段共 8 分，按需选做、不强求）

- [x] **第一段（3 分）① U-Boot 自定义命令**：已通过 `cmd/Kconfig` + `cmd/Makefile` + `defconfig` 完整接入 `ciallo` / `myinfo` 并实机验证（**已稳拿 3 分**）
- [ ] **第二段（2 分，可选）**：② 内核 USB 驱动模块化 / ③ 开机进入用户登录（`getty`/`login` + `/etc/passwd` + `/etc/shadow`）
- [ ] **第三段（3 分，可选）**：④ 其他外设驱动 / ⑤ 设备树方式描述 LED（`of_get_named_gpio`）/ ⑥ Qt 应用集成
