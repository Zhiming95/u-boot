/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022 Starsix Technology Co., Ltd.
 * Author:	Yanhong Wang <yanhong.wang@starsixtech.com>
 */

#ifndef __CLK_STARSIX_H
#define __CLK_STARSIX_H

/* the number of fixed clocks in DTS */
#define ZM7110_EXTCLK_END	12

#define _ZM7110_CLK_OPS(_name)					\
static const struct clk_ops zm7110_##_name##_clk_ops = {	\
	.set_rate = ccf_clk_set_rate,				\
	.get_rate = ccf_clk_get_rate,				\
	.set_parent = ccf_clk_set_parent,			\
	.enable = ccf_clk_enable,				\
	.disable = ccf_clk_disable,				\
	.of_xlate = zm7110_##_name##_clk_of_xlate,		\
}

#define ZM7110_CLK_OPS(name) _ZM7110_CLK_OPS(name)

#endif
