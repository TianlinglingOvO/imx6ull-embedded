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
- [-] **预热 3 — 制作专属 MfgTool 烧录工具（主标识：`cjz`）**
  - [x] 获取 MfgTool 基础包（复用 `ResourceLibrary/developmentTools/mfgtool-1.zip` 解压搭建 `mfgtool-cjz/`）
  - [x] 修改 U-Boot 版本标签（`-cjz`）与默认 `fdt_file`（`imx6ull-cjz-emmc-7-1024x600.dtb`），更新专属 `.vbs` 与 `ucl2.xml`（集成 U-Boot / `zImage` / `.dtb` / `psplash`）并通过静态 XML/文件/MD5 全校验
  - [!] 实机验证专属 MfgTool 烧录流程（待完成自制 `rootfs.ext4` 与 LED 驱动后统一刷入 eMMC 验收）

## 阶段 2：期末大作业正式考核实施（对照 `doc/课程期末考核要求.docx`）

> **项目名称**：基于 I.MX6ULL 的嵌入式 Linux 系统构建与驱动开发（主标识：`cjz` · 彩蛋标签：`sutady`）
> **功能拓展策略**：保底稳拿 **第一段 ① U-Boot 自定义命令（3 分，已完成）**；优先将表 1 六项基本要求全部打磨扎实，二段（用户登录 2 分）/ 三段（设备树 LED 3 分）视后续时间与把握度按需决定是否加做

- [x] 研读《课程期末考核要求.docx》与《考查报告模板.docx》，确定 6 项基本要求与推进路线
- [x] **2.1 完善 U-Boot 移植与个性化（基本要求 2 + 拓展一段 ①）**
  - [x] 在 `uboot/cmd/Kconfig` 新增 `CONFIG_CMD_CIALLO` / `CONFIG_CMD_MYINFO`，改 `cmd/Makefile` 为 `obj-$(CONFIG_CMD_...)` 并在 `mx6ull_alientek_emmc_defconfig` 中开启
  - [x] 统一外部标识为 `-cjz` / `imx6ull-cjz-emmc-7-1024x600.dtb`，保留 `checkboard()` 中的 `Board: IMX6ULL-SUTADY EMMC (202410214103 chenjunzhe)` 与 `myinfo` 彩蛋，重编 `u-boot.imx` 并同步校验
- [x] **2.2 专属设备树 `.dts` 与内核整理（基本要求 3）**
  - [x] 创建专属设备树 `kernel/arch/arm/boot/dts/imx6ull-cjz-emmc-7-1024x600.dts`（继承 7 寸 `1024x600` 屏、写入个人 `model` 标识并禁用原厂 `leds` 心跳灯），加入 `dts/Makefile` 编译生成 `imx6ull-cjz-emmc-7-1024x600.dtb` 并经 `dtc` 反编译校验通过
- [ ] **2.3 BusyBox 根文件系统构建与 `rootfs.ext4` 镜像（基本要求 4，可选拓展二段 ③）**
  - [ ] 解压 `ResourceLibrary/rootsys/busybox-1.29.0.tar.zip` 至 `busybox/` 并交叉编译
  - [ ] 编写脚本化根文件系统构建脚本（完整目录结构、动态库、`/etc/inittab`、`/etc/init.d/rcS`、`/etc/fstab`、`/etc/profile`，集成 `psplash` 进度条）
  - [ ] （可选拓展二段 ③）配置 `getty`/`login` 与 `/etc/passwd`、`/etc/shadow` 实现开机账号密码登录
  - [ ] 制作 `rootfs.ext4` 镜像并记录制作命令、镜像大小与优化对比数据
- [ ] **2.4 LED 字符设备驱动与规律亮灭测试程序（基本要求 5，可选拓展三段 ⑤）**
  - [ ] 在 `drivers/led/` 编写字符设备驱动（`alloc_chrdev_region`、`cdev`、`file_operations`、`class_create`/`device_create` 自动建节点、并发互斥/原子锁保护；若做拓展三段 ⑤ 则补加设备树 `of_get_named_gpio`）
  - [ ] 编写用户态规律亮灭测试程序（可复现节奏，如 SOS / 心跳闪烁），集成到根文件系统并完成加载与实测
- [ ] **2.5 定制 MfgTool 烧录 `rootfs.ext4` 与 eMMC 全链路实机验收（基本要求 6 + 预热 3 收尾）**
  - [ ] 更新 `mfgtool-cjz`（`cfg.ini`、`ucl2.xml`、专属镜像）支持将自制 `rootfs.ext4` + 专属 U-Boot/内核/`.dtb`/驱动完整烧录至 eMMC
  - [ ] 通过 USB-OTG 实机刷入 eMMC，切回 eMMC（`10100110`）启动完成全部 6 项端到端测试并留存截图
- [ ] **2.6 交付材料打包与考查报告撰写（附录 A & B）**
  - [ ] 拍摄 ≤3 分钟 eMMC 启动全过程演示视频（上电 → 开机图 → 用户登录 → 命令行 → LED 规律亮灭）
  - [ ] 导出 U-Boot / 内核改动补丁（diff）、`.config`/`.dts`、驱动与测试程序、rootfs 构建脚本、mfgtool 配置与全部镜像并打包
  - [ ] 按模板完成 12 页+ Word 考查报告（七大模块 + 附录 A/B）并推送最终代码至 GitHub
