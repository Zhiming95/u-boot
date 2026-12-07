/* SPDX-License-Identifier: GPL-2.0+ */

#ifndef __CONFIG_CANGYAO_RV64_H
#define __CONFIG_CANGYAO_RV64_H

#define CFG_SYS_SDRAM_BASE 0x90000000

#ifdef CONFIG_CMD_MMC
#define BOOT_TARGET_MMC(func) \
	func(MMC, mmc, 0) \
	func(MMC, mmc, 1) \
	func(MMC, mmc, 2)
#else
#define BOOT_TARGET_MMC(func)
#endif

#define BOOT_TARGET_DEVICES(func) \
	BOOT_TARGET_MMC(func) \
	func(VIRTIO, virtio, 0)

#include <config_distro_bootcmd.h>

#define CFG_EXTRA_ENV_SETTINGS \
	"kernel_addr_r=0x90400000\0" \
	"ramdisk_addr_r=0x92200000\0" \
	"scriptaddr=0x96000000\0" \
	"pxefile_addr_r=0x96100000\0" \
	"fdt_addr_r=0x96200000\0" \
	"initrd_high=0xffffffffffffffff\0" \
	BOOTENV

#endif
