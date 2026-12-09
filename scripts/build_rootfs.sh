#!/bin/bash
# ==============================================================================
# 嵌入式原理期末大作业 — 根文件系统组装与 rootfs.ext4 一键打包脚本
# 作者：chenjunzhe (cjz, 202410214103)
# 用途：
#   1. 在 ~/linux/finalhomework/rootfs/ 中补齐 Linux 标准目录骨架；
#   2. 从 Linaro 4.9.4 工具链拷贝运行必需的动态库并 strip 调试符号精简体积；
#   3. 同步 rootfs-overlay/etc/ 下的核心启动配置（inittab / fstab / rcS / profile）；
#   4. 生成兼容 Linux 4.1.15 内核的 build/rootfs.ext4 镜像并执行 e2fsck 校验。
# ==============================================================================

set -euo pipefail

BASE_DIR="/home/cjz/linux/finalhomework"
ROOTFS_DIR="$BASE_DIR/rootfs"
OVERLAY_DIR="$BASE_DIR/rootfs-overlay"
OUT_IMG="$BASE_DIR/build/rootfs.ext4"
IMG_SIZE_MB=64

# 0. 检查前置条件（BusyBox 与 4 个核心 /etc 配置文件）
if [ ! -x "$ROOTFS_DIR/bin/busybox" ]; then
    echo "[ERROR] 未找到 $ROOTFS_DIR/bin/busybox，请先编译并安装 BusyBox！" >&2
    exit 1
fi

for f in etc/inittab etc/fstab etc/init.d/rcS etc/profile; do
    if [ ! -f "$OVERLAY_DIR/$f" ]; then
        echo "[ERROR] 缺少配置文件：$OVERLAY_DIR/$f，请先编写后再运行本脚本！" >&2
        exit 1
    fi
done

echo "=== [1/4] 补齐根文件系统标准一级目录 ==="
mkdir -p "$ROOTFS_DIR"/{dev,proc,sys,etc/init.d,lib/modules,usr/lib,usr/bin,tmp,var,mnt,root,home,run,drivers}
chmod 1777 "$ROOTFS_DIR/tmp"

echo "=== [2/4] 拷贝 Linaro 4.9.4 运行时动态库并精简调试符号 ==="
SYSROOT="$(arm-linux-gnueabihf-gcc -print-sysroot)"
TOOLBASE="$(dirname "$SYSROOT")"

# 仅拷贝 .so* 动态库（跳过体积庞大的 .a 静态库），并实体化 ld-linux-armhf.so.3
cp -a "$SYSROOT/lib/"*.so* "$ROOTFS_DIR/lib/"
rm -f "$ROOTFS_DIR/lib/ld-linux-armhf.so.3"
cp -L "$SYSROOT/lib/ld-linux-armhf.so.3" "$ROOTFS_DIR/lib/ld-linux-armhf.so.3"

# 拷贝 libgcc_s 等基础运行库（若存在）
cp -a "$TOOLBASE/lib/libgcc_s.so"* "$ROOTFS_DIR/lib/" 2>/dev/null || true

# 对动态库副本执行 --strip-debug（安全去除调试符号，大幅缩小镜像体积）
find "$ROOTFS_DIR/lib" -type f -name "*.so*" -exec chmod u+w {} +
find "$ROOTFS_DIR/lib" -type f -name "*.so*" -exec arm-linux-gnueabihf-strip --strip-debug {} + 2>/dev/null || true

echo "=== [3/4] 同步 rootfs-overlay 配置文件（/etc 等） ==="
cp -a "$OVERLAY_DIR"/* "$ROOTFS_DIR/"
chmod 755 "$ROOTFS_DIR/etc/init.d/rcS"
# 确保配置文件使用 Unix LF 换行符（防止 Windows 编辑引入 CRLF 导致脚本无法执行）
dos2unix -q "$ROOTFS_DIR/etc/inittab" "$ROOTFS_DIR/etc/fstab" "$ROOTFS_DIR/etc/init.d/rcS" "$ROOTFS_DIR/etc/profile"

echo "当前 rootfs 目录总大小：$(du -sh "$ROOTFS_DIR" | awk '{print $1}')"

echo "=== [4/4] 生成兼容 Linux 4.1.15 的 rootfs.ext4 镜像 (${IMG_SIZE_MB}MB) ==="
mkdir -p "$(dirname "$OUT_IMG")"
rm -f "$OUT_IMG"
dd if=/dev/zero of="$OUT_IMG" bs=1M count="$IMG_SIZE_MB" status=progress
# 关闭 Ubuntu 24.04 mke2fs 1.47 默认开启的新特性，保证 Linux 4.1.15 可正常读写挂载
mkfs.ext4 -F -L rootfs -O ^metadata_csum,^64bit,^orphan_file -d "$ROOTFS_DIR" "$OUT_IMG"

echo "=== 校验 rootfs.ext4 镜像完整性 ==="
e2fsck -fn "$OUT_IMG"

echo ""
echo "[OK] 根文件系统镜像生成成功：$OUT_IMG ($(ls -lh "$OUT_IMG" | awk '{print $5}'))"
