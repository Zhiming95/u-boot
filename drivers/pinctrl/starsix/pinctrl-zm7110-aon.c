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

#define ZM7110_AON_NGPIO		4
#define ZM7110_AON_GC_BASE		64

/* registers */
#define ZM7110_AON_DOEN		0x0
#define ZM7110_AON_DOUT		0x4
#define ZM7110_AON_GPI			0x8
#define ZM7110_AON_GPIOIN		0x2c

#define ZM7110_AON_GPIOEN		0xc
#define ZM7110_AON_GPIOIS		0x10
#define ZM7110_AON_GPIOIC		0x14
#define ZM7110_AON_GPIOIBE		0x18
#define ZM7110_AON_GPIOIEV		0x1c
#define ZM7110_AON_GPIOIE		0x20
#define ZM7110_AON_GPIORIS		0x28
#define ZM7110_AON_GPIOMIS		0x28

#define AON_GPO_PDA_0_5_CFG		0x30

static int zm7110_aon_set_one_pin_mux(struct udevice *dev, unsigned int pin,
				      unsigned int din, u32 dout,
				      u32 doen, u32 func)
{
	struct starsix_pinctrl_priv *priv = dev_get_priv(dev);

	if (pin < priv->info->ngpios && func == 0)
		starsix_set_gpiomux(dev, pin, din, dout, doen);

	return 0;
}

static int zm7110_aon_get_padcfg_base(struct udevice *dev,
				      unsigned int pin)
{
	if (pin < PAD_GMAC0_MDC)
		return AON_GPO_PDA_0_5_CFG;

	return -1;
}

static void zm7110_aon_init_hw(struct udevice *dev)
{
	struct starsix_pinctrl_priv *priv = dev_get_priv(dev);

	/* mask all GPIO interrupts */
	writel(0, priv->base + ZM7110_AON_GPIOIE);
	/* clear edge interrupt flags */
	writel(0, priv->base + ZM7110_AON_GPIOIC);
	writel(0x0f, priv->base + ZM7110_AON_GPIOIC);
	/* enable GPIO interrupts */
	writel(1, priv->base + ZM7110_AON_GPIOEN);
}

const struct starsix_pinctrl_soc_info zm7110_aon_pinctrl_info = {
	/* pin conf */
	.set_one_pinmux = zm7110_aon_set_one_pin_mux,
	.get_padcfg_base  = zm7110_aon_get_padcfg_base,

	/* gpio dout/doen/din/gpioinput register */
	.dout_reg_base = ZM7110_AON_DOUT,
	.dout_mask = GENMASK(3, 0),
	.doen_reg_base = ZM7110_AON_DOEN,
	.doen_mask = GENMASK(2, 0),
	.gpi_reg_base = ZM7110_AON_GPI,
	.gpi_mask = GENMASK(3, 0),
	.gpioin_reg_base = ZM7110_AON_GPIOIN,

	/* gpio */
	.gpio_bank_name = "RGPIO",
	.ngpios = ZM7110_AON_NGPIO,
	.gpio_init_hw = zm7110_aon_init_hw,
};

static int zm7110_aon_pinctrl_probe(struct udevice *dev)
{
	struct starsix_pinctrl_soc_info *info =
		(struct starsix_pinctrl_soc_info *)dev_get_driver_data(dev);

	return starsix_pinctrl_probe(dev, info);
}

static const struct udevice_id zm7110_aon_pinctrl_ids[] = {
	/* ZM7110 aon pinctrl */
	{ .compatible = "starsix,zm7110-aon-pinctrl",
	  .data = (ulong)&zm7110_aon_pinctrl_info, },
	{ /* sentinel */ }
};

U_BOOT_DRIVER(zm7110_aon_pinctrl) = {
	.name		= "zm7110-aon-pinctrl",
	.id		= UCLASS_PINCTRL,
	.of_match	= zm7110_aon_pinctrl_ids,
	.priv_auto	= sizeof(struct starsix_pinctrl_priv),
	.ops		= &starsix_pinctrl_ops,
	.probe		= zm7110_aon_pinctrl_probe,
};
