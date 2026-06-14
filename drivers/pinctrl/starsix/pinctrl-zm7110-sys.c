// SPDX-License-Identifier: GPL-2.0
/*
 * Pinctrl / GPIO driver for Starsix ZM7110 SoC
 *
 * Copyright (C) 2022 Starsix Technology Co., Ltd.
 *   Author: Lee Kuan Lim <kuanlim.lee@starsixtech.com>
 *   Author: Jianlong Huang <jianlong.huang@starsixtech.com>
 */

#include <dm/read.h>
#include <dm/device_compat.h>
#include <linux/io.h>

#include <dt-bindings/pinctrl/pinctrl-starsix-zm7110.h>
#include "pinctrl-starsix.h"

#define ZM7110_SYS_NGPIO		64
#define ZM7110_SYS_GC_BASE		0

/* registers */
#define ZM7110_SYS_DOEN		0x000
#define ZM7110_SYS_DOUT		0x040
#define ZM7110_SYS_GPI			0x080
#define ZM7110_SYS_GPIOIN		0x118

#define ZM7110_SYS_GPIOEN		0x0dc
#define ZM7110_SYS_GPIOIS0		0x0e0
#define ZM7110_SYS_GPIOIS1		0x0e4
#define ZM7110_SYS_GPIOIC0		0x0e8
#define ZM7110_SYS_GPIOIC1		0x0ec
#define ZM7110_SYS_GPIOIBE0		0x0f0
#define ZM7110_SYS_GPIOIBE1		0x0f4
#define ZM7110_SYS_GPIOIEV0		0x0f8
#define ZM7110_SYS_GPIOIEV1		0x0fc
#define ZM7110_SYS_GPIOIE0		0x100
#define ZM7110_SYS_GPIOIE1		0x104
#define ZM7110_SYS_GPIORIS0		0x108
#define ZM7110_SYS_GPIORIS1		0x10c
#define ZM7110_SYS_GPIOMIS0		0x110
#define ZM7110_SYS_GPIOMIS1		0x114

#define SYS_GPO_PDA_0_74_CFG		0x120
#define SYS_GPO_PDA_89_94_CFG		0x284

static const struct starsix_pinctrl_pin zm7110_sys_pins[] = {
	STARSIX_PINCTRL(PAD_GPIO0,		"GPIO0"),
	STARSIX_PINCTRL(PAD_GPIO1,		"GPIO1"),
	STARSIX_PINCTRL(PAD_GPIO2,		"GPIO2"),
	STARSIX_PINCTRL(PAD_GPIO3,		"GPIO3"),
	STARSIX_PINCTRL(PAD_GPIO4,		"GPIO4"),
	STARSIX_PINCTRL(PAD_GPIO5,		"GPIO5"),
	STARSIX_PINCTRL(PAD_GPIO6,		"GPIO6"),
	STARSIX_PINCTRL(PAD_GPIO7,		"GPIO7"),
	STARSIX_PINCTRL(PAD_GPIO8,		"GPIO8"),
	STARSIX_PINCTRL(PAD_GPIO9,		"GPIO9"),
	STARSIX_PINCTRL(PAD_GPIO10,		"GPIO10"),
	STARSIX_PINCTRL(PAD_GPIO11,		"GPIO11"),
	STARSIX_PINCTRL(PAD_GPIO12,		"GPIO12"),
	STARSIX_PINCTRL(PAD_GPIO13,		"GPIO13"),
	STARSIX_PINCTRL(PAD_GPIO14,		"GPIO14"),
	STARSIX_PINCTRL(PAD_GPIO15,		"GPIO15"),
	STARSIX_PINCTRL(PAD_GPIO16,		"GPIO16"),
	STARSIX_PINCTRL(PAD_GPIO17,		"GPIO17"),
	STARSIX_PINCTRL(PAD_GPIO18,		"GPIO18"),
	STARSIX_PINCTRL(PAD_GPIO19,		"GPIO19"),
	STARSIX_PINCTRL(PAD_GPIO20,		"GPIO20"),
	STARSIX_PINCTRL(PAD_GPIO21,		"GPIO21"),
	STARSIX_PINCTRL(PAD_GPIO22,		"GPIO22"),
	STARSIX_PINCTRL(PAD_GPIO23,		"GPIO23"),
	STARSIX_PINCTRL(PAD_GPIO24,		"GPIO24"),
	STARSIX_PINCTRL(PAD_GPIO25,		"GPIO25"),
	STARSIX_PINCTRL(PAD_GPIO26,		"GPIO26"),
	STARSIX_PINCTRL(PAD_GPIO27,		"GPIO27"),
	STARSIX_PINCTRL(PAD_GPIO28,		"GPIO28"),
	STARSIX_PINCTRL(PAD_GPIO29,		"GPIO29"),
	STARSIX_PINCTRL(PAD_GPIO30,		"GPIO30"),
	STARSIX_PINCTRL(PAD_GPIO31,		"GPIO31"),
	STARSIX_PINCTRL(PAD_GPIO32,		"GPIO32"),
	STARSIX_PINCTRL(PAD_GPIO33,		"GPIO33"),
	STARSIX_PINCTRL(PAD_GPIO34,		"GPIO34"),
	STARSIX_PINCTRL(PAD_GPIO35,		"GPIO35"),
	STARSIX_PINCTRL(PAD_GPIO36,		"GPIO36"),
	STARSIX_PINCTRL(PAD_GPIO37,		"GPIO37"),
	STARSIX_PINCTRL(PAD_GPIO38,		"GPIO38"),
	STARSIX_PINCTRL(PAD_GPIO39,		"GPIO39"),
	STARSIX_PINCTRL(PAD_GPIO40,		"GPIO40"),
	STARSIX_PINCTRL(PAD_GPIO41,		"GPIO41"),
	STARSIX_PINCTRL(PAD_GPIO42,		"GPIO42"),
	STARSIX_PINCTRL(PAD_GPIO43,		"GPIO43"),
	STARSIX_PINCTRL(PAD_GPIO44,		"GPIO44"),
	STARSIX_PINCTRL(PAD_GPIO45,		"GPIO45"),
	STARSIX_PINCTRL(PAD_GPIO46,		"GPIO46"),
	STARSIX_PINCTRL(PAD_GPIO47,		"GPIO47"),
	STARSIX_PINCTRL(PAD_GPIO48,		"GPIO48"),
	STARSIX_PINCTRL(PAD_GPIO49,		"GPIO49"),
	STARSIX_PINCTRL(PAD_GPIO50,		"GPIO50"),
	STARSIX_PINCTRL(PAD_GPIO51,		"GPIO51"),
	STARSIX_PINCTRL(PAD_GPIO52,		"GPIO52"),
	STARSIX_PINCTRL(PAD_GPIO53,		"GPIO53"),
	STARSIX_PINCTRL(PAD_GPIO54,		"GPIO54"),
	STARSIX_PINCTRL(PAD_GPIO55,		"GPIO55"),
	STARSIX_PINCTRL(PAD_GPIO56,		"GPIO56"),
	STARSIX_PINCTRL(PAD_GPIO57,		"GPIO57"),
	STARSIX_PINCTRL(PAD_GPIO58,		"GPIO58"),
	STARSIX_PINCTRL(PAD_GPIO59,		"GPIO59"),
	STARSIX_PINCTRL(PAD_GPIO60,		"GPIO60"),
	STARSIX_PINCTRL(PAD_GPIO61,		"GPIO61"),
	STARSIX_PINCTRL(PAD_GPIO62,		"GPIO62"),
	STARSIX_PINCTRL(PAD_GPIO63,		"GPIO63"),
	STARSIX_PINCTRL(PAD_SD0_CLK,		"SD0_CLK"),
	STARSIX_PINCTRL(PAD_SD0_CMD,		"SD0_CMD"),
	STARSIX_PINCTRL(PAD_SD0_DATA0,		"SD0_DATA0"),
	STARSIX_PINCTRL(PAD_SD0_DATA1,		"SD0_DATA1"),
	STARSIX_PINCTRL(PAD_SD0_DATA2,		"SD0_DATA2"),
	STARSIX_PINCTRL(PAD_SD0_DATA3,		"SD0_DATA3"),
	STARSIX_PINCTRL(PAD_SD0_DATA4,		"SD0_DATA4"),
	STARSIX_PINCTRL(PAD_SD0_DATA5,		"SD0_DATA5"),
	STARSIX_PINCTRL(PAD_SD0_DATA6,		"SD0_DATA6"),
	STARSIX_PINCTRL(PAD_SD0_DATA7,		"SD0_DATA7"),
	STARSIX_PINCTRL(PAD_SD0_STRB,		"SD0_STRB"),
	STARSIX_PINCTRL(PAD_GMAC1_MDC,		"GMAC1_MDC"),
	STARSIX_PINCTRL(PAD_GMAC1_MDIO,	"GMAC1_MDIO"),
	STARSIX_PINCTRL(PAD_GMAC1_RXD0,	"GMAC1_RXD0"),
	STARSIX_PINCTRL(PAD_GMAC1_RXD1,	"GMAC1_RXD1"),
	STARSIX_PINCTRL(PAD_GMAC1_RXD2,	"GMAC1_RXD2"),
	STARSIX_PINCTRL(PAD_GMAC1_RXD3,	"GMAC1_RXD3"),
	STARSIX_PINCTRL(PAD_GMAC1_RXDV,	"GMAC1_RXDV"),
	STARSIX_PINCTRL(PAD_GMAC1_RXC,		"GMAC1_RXC"),
	STARSIX_PINCTRL(PAD_GMAC1_TXD0,	"GMAC1_TXD0"),
	STARSIX_PINCTRL(PAD_GMAC1_TXD1,	"GMAC1_TXD1"),
	STARSIX_PINCTRL(PAD_GMAC1_TXD2,	"GMAC1_TXD2"),
	STARSIX_PINCTRL(PAD_GMAC1_TXD3,	"GMAC1_TXD3"),
	STARSIX_PINCTRL(PAD_GMAC1_TXEN,	"GMAC1_TXEN"),
	STARSIX_PINCTRL(PAD_GMAC1_TXC,		"GMAC1_TXC"),
	STARSIX_PINCTRL(PAD_QSPI_SCLK,		"QSPI_SCLK"),
	STARSIX_PINCTRL(PAD_QSPI_CS0,		"QSPI_CS0"),
	STARSIX_PINCTRL(PAD_QSPI_DATA0,	"QSPI_DATA0"),
	STARSIX_PINCTRL(PAD_QSPI_DATA1,	"QSPI_DATA1"),
	STARSIX_PINCTRL(PAD_QSPI_DATA2,	"QSPI_DATA2"),
	STARSIX_PINCTRL(PAD_QSPI_DATA3,	"QSPI_DATA3"),
};

struct zm7110_func_sel {
	u16 offset;
	u8 shift;
	u8 max;
};

static const struct zm7110_func_sel
	zm7110_sys_func_sel[ARRAY_SIZE(zm7110_sys_pins)] = {
	[PAD_GMAC1_RXC] = { 0x29c,  0, 1 },
	[PAD_GPIO10]    = { 0x29c,  2, 3 },
	[PAD_GPIO11]    = { 0x29c,  5, 3 },
	[PAD_GPIO12]    = { 0x29c,  8, 3 },
	[PAD_GPIO13]    = { 0x29c, 11, 3 },
	[PAD_GPIO14]    = { 0x29c, 14, 3 },
	[PAD_GPIO15]    = { 0x29c, 17, 3 },
	[PAD_GPIO16]    = { 0x29c, 20, 3 },
	[PAD_GPIO17]    = { 0x29c, 23, 3 },
	[PAD_GPIO18]    = { 0x29c, 26, 3 },
	[PAD_GPIO19]    = { 0x29c, 29, 3 },

	[PAD_GPIO20]    = { 0x2a0,  0, 3 },
	[PAD_GPIO21]    = { 0x2a0,  3, 3 },
	[PAD_GPIO22]    = { 0x2a0,  6, 3 },
	[PAD_GPIO23]    = { 0x2a0,  9, 3 },
	[PAD_GPIO24]    = { 0x2a0, 12, 3 },
	[PAD_GPIO25]    = { 0x2a0, 15, 3 },
	[PAD_GPIO26]    = { 0x2a0, 18, 3 },
	[PAD_GPIO27]    = { 0x2a0, 21, 3 },
	[PAD_GPIO28]    = { 0x2a0, 24, 3 },
	[PAD_GPIO29]    = { 0x2a0, 27, 3 },

	[PAD_GPIO30]    = { 0x2a4,  0, 3 },
	[PAD_GPIO31]    = { 0x2a4,  3, 3 },
	[PAD_GPIO32]    = { 0x2a4,  6, 3 },
	[PAD_GPIO33]    = { 0x2a4,  9, 3 },
	[PAD_GPIO34]    = { 0x2a4, 12, 3 },
	[PAD_GPIO35]    = { 0x2a4, 15, 3 },
	[PAD_GPIO36]    = { 0x2a4, 17, 3 },
	[PAD_GPIO37]    = { 0x2a4, 20, 3 },
	[PAD_GPIO38]    = { 0x2a4, 23, 3 },
	[PAD_GPIO39]    = { 0x2a4, 26, 3 },
	[PAD_GPIO40]    = { 0x2a4, 29, 3 },

	[PAD_GPIO41]    = { 0x2a8,  0, 3 },
	[PAD_GPIO42]    = { 0x2a8,  3, 3 },
	[PAD_GPIO43]    = { 0x2a8,  6, 3 },
	[PAD_GPIO44]    = { 0x2a8,  9, 3 },
	[PAD_GPIO45]    = { 0x2a8, 12, 3 },
	[PAD_GPIO46]    = { 0x2a8, 15, 3 },
	[PAD_GPIO47]    = { 0x2a8, 18, 3 },
	[PAD_GPIO48]    = { 0x2a8, 21, 3 },
	[PAD_GPIO49]    = { 0x2a8, 24, 3 },
	[PAD_GPIO50]    = { 0x2a8, 27, 3 },
	[PAD_GPIO51]    = { 0x2a8, 30, 3 },

	[PAD_GPIO52]    = { 0x2ac,  0, 3 },
	[PAD_GPIO53]    = { 0x2ac,  2, 3 },
	[PAD_GPIO54]    = { 0x2ac,  4, 3 },
	[PAD_GPIO55]    = { 0x2ac,  6, 3 },
	[PAD_GPIO56]    = { 0x2ac,  9, 3 },
	[PAD_GPIO57]    = { 0x2ac, 12, 3 },
	[PAD_GPIO58]    = { 0x2ac, 15, 3 },
	[PAD_GPIO59]    = { 0x2ac, 18, 3 },
	[PAD_GPIO60]    = { 0x2ac, 21, 3 },
	[PAD_GPIO61]    = { 0x2ac, 24, 3 },
	[PAD_GPIO62]    = { 0x2ac, 27, 3 },
	[PAD_GPIO63]    = { 0x2ac, 30, 3 },

	[PAD_GPIO6]     = { 0x2b0,  0, 3 },
	[PAD_GPIO7]     = { 0x2b0,  2, 3 },
	[PAD_GPIO8]     = { 0x2b0,  5, 3 },
	[PAD_GPIO9]     = { 0x2b0,  8, 3 },
};

struct zm7110_vin_group_sel {
	u16 offset;
	u8 shift;
	u8 group;
};

static const struct zm7110_vin_group_sel
	zm7110_sys_vin_group_sel[ARRAY_SIZE(zm7110_sys_pins)] = {
	[PAD_GPIO6]     = { 0x2b4, 21, 0 },
	[PAD_GPIO7]     = { 0x2b4, 18, 0 },
	[PAD_GPIO8]     = { 0x2b4, 15, 0 },
	[PAD_GPIO9]     = { 0x2b0, 11, 0 },
	[PAD_GPIO10]    = { 0x2b0, 20, 0 },
	[PAD_GPIO11]    = { 0x2b0, 23, 0 },
	[PAD_GPIO12]    = { 0x2b0, 26, 0 },
	[PAD_GPIO13]    = { 0x2b0, 29, 0 },
	[PAD_GPIO14]    = { 0x2b4,  0, 0 },
	[PAD_GPIO15]    = { 0x2b4,  3, 0 },
	[PAD_GPIO16]    = { 0x2b4,  6, 0 },
	[PAD_GPIO17]    = { 0x2b4,  9, 0 },
	[PAD_GPIO18]    = { 0x2b4, 12, 0 },
	[PAD_GPIO19]    = { 0x2b0, 14, 0 },
	[PAD_GPIO20]    = { 0x2b0, 17, 0 },

	[PAD_GPIO21]    = { 0x2b4, 21, 1 },
	[PAD_GPIO22]    = { 0x2b4, 18, 1 },
	[PAD_GPIO23]    = { 0x2b4, 15, 1 },
	[PAD_GPIO24]    = { 0x2b0, 11, 1 },
	[PAD_GPIO25]    = { 0x2b0, 20, 1 },
	[PAD_GPIO26]    = { 0x2b0, 23, 1 },
	[PAD_GPIO27]    = { 0x2b0, 26, 1 },
	[PAD_GPIO28]    = { 0x2b0, 29, 1 },
	[PAD_GPIO29]    = { 0x2b4,  0, 1 },
	[PAD_GPIO30]    = { 0x2b4,  3, 1 },
	[PAD_GPIO31]    = { 0x2b4,  6, 1 },
	[PAD_GPIO32]    = { 0x2b4,  9, 1 },
	[PAD_GPIO33]    = { 0x2b4, 12, 1 },
	[PAD_GPIO34]    = { 0x2b0, 14, 1 },
	[PAD_GPIO35]    = { 0x2b0, 17, 1 },

	[PAD_GPIO36]    = { 0x2b4, 21, 2 },
	[PAD_GPIO37]    = { 0x2b4, 18, 2 },
	[PAD_GPIO38]    = { 0x2b4, 15, 2 },
	[PAD_GPIO39]    = { 0x2b0, 11, 2 },
	[PAD_GPIO40]    = { 0x2b0, 20, 2 },
	[PAD_GPIO41]    = { 0x2b0, 23, 2 },
	[PAD_GPIO42]    = { 0x2b0, 26, 2 },
	[PAD_GPIO43]    = { 0x2b0, 29, 2 },
	[PAD_GPIO44]    = { 0x2b4,  0, 2 },
	[PAD_GPIO45]    = { 0x2b4,  3, 2 },
	[PAD_GPIO46]    = { 0x2b4,  6, 2 },
	[PAD_GPIO47]    = { 0x2b4,  9, 2 },
	[PAD_GPIO48]    = { 0x2b4, 12, 2 },
	[PAD_GPIO49]    = { 0x2b0, 14, 2 },
	[PAD_GPIO50]    = { 0x2b0, 17, 2 },
};

static void zm7110_set_function(struct udevice *dev,
				unsigned int pin, u32 func)
{
	const struct zm7110_func_sel *fs = &zm7110_sys_func_sel[pin];
	struct starsix_pinctrl_priv *priv = dev_get_priv(dev);
	void __iomem *reg;
	u32 mask;

	if (!fs->offset)
		return;

	if (func > fs->max)
		return;

	reg = priv->base + fs->offset;
	func = func << fs->shift;
	mask = 0x3U << fs->shift;

	func |= readl(reg) & ~mask;
	writel(func, reg);
}

static void zm7110_set_vin_group(struct udevice *dev, unsigned int pin)
{
	const struct zm7110_vin_group_sel *gs =
		&zm7110_sys_vin_group_sel[pin];
	struct starsix_pinctrl_priv *priv = dev_get_priv(dev);
	void __iomem *reg;
	u32 mask;
	u32 grp;

	if (!gs->offset)
		return;

	reg = priv->base + gs->offset;
	grp = gs->group << gs->shift;
	mask = 0x3U << gs->shift;

	grp |= readl(reg) & ~mask;
	writel(grp, reg);
}

static int zm7110_sys_set_one_pin_mux(struct udevice *dev, unsigned int pin,
				      unsigned int din, u32 dout, u32 doen, u32 func)
{
	struct starsix_pinctrl_priv *priv = dev_get_priv(dev);

	if (pin < priv->info->ngpios && func == 0)
		starsix_set_gpiomux(dev, pin, din, dout, doen);

	zm7110_set_function(dev, pin, func);

	if (pin < priv->info->ngpios && func == 2)
		zm7110_set_vin_group(dev, pin);

	return 0;
}

static int zm7110_sys_get_padcfg_base(struct udevice *dev,
				      unsigned int pin)
{
	if (pin < PAD_GMAC1_MDC)
		return SYS_GPO_PDA_0_74_CFG;
	else if (pin > PAD_GMAC1_TXC && pin <= PAD_QSPI_DATA3)
		return SYS_GPO_PDA_89_94_CFG;
	else
		return -1;
}

static void zm7110_sys_init_hw(struct udevice *dev)
{
	struct starsix_pinctrl_priv *priv = dev_get_priv(dev);

	/* mask all GPIO interrupts */
	writel(0U, priv->base + ZM7110_SYS_GPIOIE0);
	writel(0U, priv->base + ZM7110_SYS_GPIOIE1);
	/* clear edge interrupt flags */
	writel(~0U, priv->base + ZM7110_SYS_GPIOIC0);
	writel(~0U, priv->base + ZM7110_SYS_GPIOIC1);
	/* enable GPIO interrupts */
	writel(1U, priv->base + ZM7110_SYS_GPIOEN);
}

const struct starsix_pinctrl_soc_info zm7110_sys_pinctrl_info = {
	/* pin conf */
	.set_one_pinmux = zm7110_sys_set_one_pin_mux,
	.get_padcfg_base = zm7110_sys_get_padcfg_base,

	/* gpio dout/doen/din/gpioinput register */
	.dout_reg_base = ZM7110_SYS_DOUT,
	.dout_mask = GENMASK(6, 0),
	.doen_reg_base = ZM7110_SYS_DOEN,
	.doen_mask = GENMASK(5, 0),
	.gpi_reg_base = ZM7110_SYS_GPI,
	.gpi_mask = GENMASK(6, 0),
	.gpioin_reg_base = ZM7110_SYS_GPIOIN,

	/* gpio */
	.gpio_bank_name = "GPIO",
	.ngpios = ZM7110_SYS_NGPIO,
	.gpio_init_hw = zm7110_sys_init_hw,
};

static int zm7110_sys_pinctrl_probe(struct udevice *dev)
{
	struct starsix_pinctrl_soc_info *info =
		(struct starsix_pinctrl_soc_info *)dev_get_driver_data(dev);

	return starsix_pinctrl_probe(dev, info);
}

static const struct udevice_id zm7110_sys_pinctrl_ids[] = {
	/* ZM7110 sys pinctrl */
	{ .compatible = "starsix,zm7110-sys-pinctrl",
	  .data = (ulong)&zm7110_sys_pinctrl_info, },
	{ /* sentinel */ }
};

U_BOOT_DRIVER(zm7110_sys_pinctrl) = {
	.name		= "zm7110-sys-pinctrl",
	.id		= UCLASS_PINCTRL,
	.of_match	= zm7110_sys_pinctrl_ids,
	.priv_auto	= sizeof(struct starsix_pinctrl_priv),
	.ops		= &starsix_pinctrl_ops,
	.probe		= zm7110_sys_pinctrl_probe,
};
