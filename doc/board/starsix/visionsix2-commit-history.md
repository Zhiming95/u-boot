# Starsix VisionSix2 U-Boot Commit 拆分说明

本文记录 `starsix-split-port` 分支中 Starsix ZM7110 / VisionSix2 U-Boot 移植提交的拆分意图。目标不是让每一个中间提交都能独立上板启动，而是让每个提交的职责清晰、便于审查、学习和回滚。

原始保护点：

```text
starsix-board-validated-snapshot -> 1b472519340 add starsix
starsix-board-validated-20260613 -> 1b472519340 add starsix
```

拆分后的代码树与 `starsix-board-validated-snapshot` 保持一致；新增内容只有本文档。

## 拆分原则

- 基础平台、板级代码、DTS、驱动和 defconfig 分开提交。
- 每个驱动子系统尽量独立成一条 commit。
- 早期结构性 commit 只要求代码审查，不要求上板。
- 阶段末尾再做板级验证，避免为了“每条都能启动”破坏提交边界。
- StarFive 基线行为尽量保持不变，只做 Starsix/ZM7110/VisionSix2 命名和独立路径迁移。

## 提交清单

| 顺序 | Commit | 目的 | 主要内容 | 验证层级 |
|------|--------|------|----------|----------|
| 1 | `a31230d2cd1 riscv: add starsix zm7110 cpu support` | 引入 Starsix SoC 的 RISC-V CPU/SPL 基础入口 | `arch/riscv/Kconfig`、`arch/riscv/cpu/zm7110/`、`arch/riscv/include/asm/arch-zm7110/` | 代码审查；后续 defconfig 后统一构建 |
| 2 | `b6f1cd11119 dt-bindings: add starsix zm7110 headers` | 提供 DTS 和驱动共享的 clock/reset/power/pinctrl ID | `dts/upstream/include/dt-bindings/...starsix...`、`include/dt-bindings/pinctrl/pinctrl-starsix-zm7110.h` | 代码审查；DTS 编译时验证 |
| 3 | `4cd7ec08dad riscv: dts: add starsix visionsix2 device trees` | 建立 Starsix SoC/board 设备树描述 | `dts/upstream/src/riscv/starsix/`、`arch/riscv/dts/starsix-visionsix2-*.dtsi` | DTC/构建验证；最终板级验证 |
| 4 | `dec93e04522 board: add starsix visionsix2 support` | 添加 VisionSix2 板级初始化和 EEPROM 读取逻辑 | `board/starsix/visionsix2/`、`include/configs/starsix-visionsix2.h` | 代码审查；SPL/U-Boot 启动阶段验证 |
| 5 | `e7d107596e1 clk: add starsix zm7110 clock drivers` | 添加 ZM7110 clock tree 和 PLL 支持 | `drivers/clk/starsix/`、`drivers/clk/Kconfig`、`drivers/clk/Makefile` | 构建验证；U-Boot probe 日志验证 |
| 6 | `19b1f8c3438 reset: add starsix zm7110 reset driver` | 添加 ZM7110 reset controller 支持 | `drivers/reset/reset-zm7110.c`、reset Kconfig/Makefile | 构建验证；依赖设备 probe 验证 |
| 7 | `cfbc13bfad7 pinctrl: add starsix zm7110 pinctrl drivers` | 添加 SYS/AON pinctrl 和 GPIO mux 支持 | `drivers/pinctrl/starsix/`、pinctrl Kconfig/Makefile | 构建验证；网卡/USB/I2C 相关 pinmux 间接验证 |
| 8 | `69c121f2bc2 ram: add starsix zm7110 ddr support` | 添加 SPL DDR 初始化依赖的 RAM/DDR 驱动 | `drivers/ram/starsix/`、RAM Kconfig/Makefile | SPL 从 SPI 启动和 DDR 初始化板级验证 |
| 9 | `fd7d3176e7b timer: add starsix zm7110 timer driver` | 添加平台 timer 驱动 | `drivers/timer/starsix-timer.c`、timer Kconfig/Makefile | 构建验证；启动过程中定时器基础功能验证 |
| 10 | `e602111ee27 rng: add starsix zm7110 rng driver` | 添加 ZM7110 TRNG 驱动 | `drivers/rng/zm7110_rng.c`、rng Kconfig/Makefile | 构建验证；可后续用 U-Boot rng 命令验证 |
| 11 | `4751269e9d2 watchdog: add starsix zm7110 watchdog driver` | 添加 Starsix watchdog 驱动 | `drivers/watchdog/starsix_wdt.c`、watchdog Kconfig/Makefile | 构建验证；日志中 `WDT: Not starting watchdog@13070000` |
| 12 | `918eb851deb net: add starsix zm7110 dwmac support` | 添加双千兆以太网 glue 驱动 | `drivers/net/dwc_eth_qos_starsix.c`、DWC EQOS glue 修改 | 板级验证：`eth0`、`eth1` 识别，TFTP/ping 可用 |
| 13 | `a10676b5a61 pci: add starsix zm7110 pcie support` | 添加 ZM7110 PCIe host 支持 | `drivers/pci/pcie_starsix_zm7110.c`、PCI Kconfig/Makefile | 板级验证：PCIe root port 和 USB endpoint 枚举 |
| 14 | `2740acf9b8e phy: add starsix zm7110 usb and pcie phys` | 添加 USB2/PCIe PHY 支持和 syscon helper | `drivers/phy/starsix/`、PHY Kconfig/Makefile | 板级验证：PCIe/USB 链路依赖 |
| 15 | `4aa743c4016 usb: add starsix zm7110 cdns3 support` | 添加 Cadence USB3 Starsix glue | `drivers/usb/cdns3/cdns3-starsix.c`、USB CDNS3 Kconfig/Makefile | 板级验证：`USB XHCI 1.00` |
| 16 | `7c9ad0860be configs: add starsix visionsix2 defconfig` | 添加最终可构建配置 | `configs/starsix_visionsix2_defconfig` | 完整 U-Boot 构建验证；烧录后板级验证 |

## 阶段验证点

| 阶段 | 应验证内容 | 期望证据 |
|------|------------|----------|
| 基础结构后 | 文件边界和命名是否自洽 | 无意 StarFive/JH7110 耦合；路径和 Kconfig 合理 |
| defconfig 后 | U-Boot 是否完整构建 | `u-boot.bin`、`spl/u-boot-spl.bin` 生成 |
| SPI 烧录后 | SPL 是否能读 payload | `Trying to boot from SPI` |
| OpenSBI 后 | M-mode 固件是否识别平台 | `Platform Name : Starsix VisionSix 2 v1.3B` |
| U-Boot proper 后 | 完整 board DTB 是否传入 | `Core: 153 devices, 28 uclasses, devicetree: board` |
| 网络验证 | 双网口是否 probe | `Net: eth0: ethernet@16030000, eth1: ethernet@16040000` |
| USB/PCIe 验证 | PCIe xHCI 路径是否 probe | `USB XHCI 1.00` |

## FIT DTB 注意点

本次 bring-up 中的关键问题不是 `CONFIG_OF_BOARD=y` 本身。StarFive 基线使用 OF_BOARD 路线是合理的，Starsix 也保持这个配置。

早期失败的直接原因是 `visionsix2_fw_payload.img` 只携带 OpenSBI `fw_payload.bin`，没有把完整 `u-boot-build/dts/dt.dtb` 作为 `fdt-1` 放进 FIT。结果 U-Boot proper 拿到的是 SPL 裁剪 DTB，表现为：

```text
Core:  86 devices, 18 uclasses, devicetree: board
Net:   No ethernet found.
starting USB...
No USB controllers found
```

修复 FIT 打包后，保持 `CONFIG_OF_BOARD=y` 也能得到完整设备：

```text
Core:  153 devices, 28 uclasses, devicetree: board
Net:   eth0: ethernet@16030000, eth1: ethernet@16040000
starting USB...
USB XHCI 1.00
```

因此 DTSI 中不应额外扩大 `bootph-pre-ram` 范围来掩盖问题。`starsix-visionsix2-binman.dtsi` 和 `starsix-visionsix2-u-boot.dtsi` 已收敛到与 StarFive 对应文件只保留命名差异。

## 学习建议

阅读这组提交时，建议按以下顺序理解：

1. 先看 CPU/board/DTS 三条提交，理解平台如何接入 U-Boot。
2. 再看 clock/reset/pinctrl/RAM，理解 SPL 和早期设备模型依赖。
3. 然后看 net/PCIe/PHY/USB，理解真实板外设如何逐步恢复。
4. 最后看 defconfig 和 FIT DTB 说明，理解为什么配置正确但镜像打包错误仍会导致外设消失。
