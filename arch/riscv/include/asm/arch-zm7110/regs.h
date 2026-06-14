/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022 Starsix Technology Co., Ltd.
 * Author: Yanhong Wang <yanhong.wang@starfivetech.com>
 */

#ifndef __STARSIX_ZM7110_REGS_H
#define __STARSIX_ZM7110_REGS_H

#define ZM7110_SYS_CRG			0x13020000
#define ZM7110_SYS_SYSCON		0x13030000
#define ZM7110_SYS_IOMUX		0x13040000
#define ZM7110_AON_CRG			0x17000000
#define ZM7110_AON_SYSCON		0x17010000

#define ZM7110_BOOT_MODE_SELECT_REG	0x1702002c
#define ZM7110_BOOT_MODE_SELECT_MASK	GENMASK(1, 0)

#endif /* __STARSIX_ZM7110_REGS_H */
