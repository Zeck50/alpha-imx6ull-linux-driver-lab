# 1 硬件原理

## 1.1 硬件框图

```mermaid
block
	columns 3
	block:cpu["i.MX6ULL"]
		columns 1
		gpio1_io03["GPIO1_IO03"]
		gpio1_io18["GPIO1_IO18/UART1_CTS"]
		gpio5_io01["GPIO5_IO01/SVNS_TAMPER1"]
	end
	space:1
	block:board["Board"]
		columns 1
		led0["LED0"]
		key0["KEY0"]
		beep["BEEP0"]
	end
	
	gpio1_io03<-->led0
	gpio1_io18<-->key0
	gpio5_io01<-->beep
```
- GPIO1_IO03通过外接上拉电阻和LED0相连，引脚低电平有效（led亮）
- GPIO1_IO18/UART1_CTS_B通过外接上拉电阻和KEY0相连，KEY0按下输入低电平
- GPIO5_IO01/SNVS_TAMPER1通过PNP 三极管高端开关驱动蜂鸣器beep，引脚低电平有效（蜂鸣器响）
---

# 2 软件原理
## 2.1 用例
~~~mermaid
usecase-beta
direction LR
actor user("user")
systemBoundary "Board"
  pressKey0("Press Key0")
  beepBeeping("Beep Beeping")
  releaseKey0("Release Key0")
  beepSilence("Beep Silence")
  led0Flashing("LED0 Flashing")
end

user-->pressKey0
pressKey0-->beepBeeping
user-->releaseKey0
releaseKey0-->beepSilence

~~~

## 2.2 软件流程

```mermaid
flowchart LR
	配置进入svc模式-->初始化C语言栈指针-->配置GPIO时钟-->配置GPIO复用-->配置GPIO电气属性-->配置GPIO为输入或输出-->配置&读取GPIO电平
```

## 2.3 关键寄存器表

| 流程         | 寄存器                                     | 地址        | 作用                                      | 本次配置值                    |
| ---------- | --------------------------------------- | --------- | --------------------------------------- | ------------------------ |
| 配置特权模式     | cpsr                                    | NA        | 配置进入SVC特权模式                             | 0x13                     |
| 配置SP栈指针    | sp                                      | NA        | 初始化C语言执行环境                              | 0x80200000               |
| 配置GPIO时钟   | CCM_CCGR1                               | 0x20C4006 | GPIO1&GPIO5时钟使能                         | 0xFFFF                   |
| 配置GPIO复用   | IOMUXC_SW_MUX_CTL_PAD_GPIO1_IO03        | 0x20E0068 | GPIO1_IO03引脚复用为GPIO1_IO03               | 0x5                      |
|            | IOMUXC_SW_MUX_CTL_PAD_UART1_CTS_B       | 0x20E008C | UART1_CTS_B引脚复用为GPIO1_IO18              | 0x5                      |
|            | IOMUXC_SNVS_SW_MUX_CTL_PAD_SNVS_TAMPER1 | 0x229000C | SNVS_TAMPER1引脚复用位GPIO5_IO01             | 0x5                      |
| 配置GPIO电气属性 | IOMUXC_SW_PAD_CTL_PAD_GPIO1_IO03        | 0x20E02f4 | GPIO1_IO03电气属性                          | 0x10B0                   |
|            | IOMUXC_SW_PAD_CTL_PAD_UART1_CTS_B       | 0x20E0318 | UART1_CTS_B电气属性                         | 0xF080                   |
|            | IOMUXC_SNVS_SW_PAD_CTL_PAD_SNVS_TAMPER1 | 0x2290050 | SNVS_TAMPER1电气属性                        | 0x10B0                   |
| 配置GPIO引脚方向 | GPIO1_GDIR                              | 0x209C004 | GPIO1_IO03引脚方向为输出<br>GPIO1_IO018引脚方向位输入 | 0x8                      |
|            | GPIO5_GDIR                              | 0x20AC004 | GPIO5引脚方向为输出                            | 0x2                      |
| 配置GPIO引脚电平 | GPIO1_DR                                | 0X209C000 | GPIO1_IO03引脚输出电平                        | 0x0（led亮）<br>0x8（led灭）   |
|            | GPIO5_DR                                | 0x20AC000 | GPIO5_IO01引脚输出电平                        | 0x0（beep响）<br>0x2（beep静） |
| 读取GPIO引脚电平 | GPIO1_DR                                | 0X209C000 | GPIO1_IO18引脚输入电平                        | -                        |


- NXP官方i.mx6ull参考手册中未标明GPIO5的时钟使能bit，但Linux主干时钟驱动文件代码标识GPIO5的时钟使能位是CCGR[31:30]. Linux时钟驱动代码文件参考链接： https://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git/tree/drivers/clk/imx/clk-imx6ul.c ，相关代码如下：
~~~C
clks[IMX6UL_CLK_GPIO5] = imx_clk_gate2("gpio5", "ipg", base + 0x6c, 30);
~~~

## 2.4 工具链
~~~text
arm-linux-gnueabihf-gcc
arm-linux-gnueabihf-ld
arm-linux-gnueabihf-objcopy
arm-linux-gnueabihf-objdump
~~~
---
