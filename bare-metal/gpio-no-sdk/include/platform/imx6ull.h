#ifndef __IMX6ULL_H
#define __IMX6ULL_H

#define uint32_t volatile unsigned int
#define uint8_t volatile unsigned char

#define CCM_CCGR0                                  (*((uint32_t *)0X020C4068))
#define CCM_CCGR1                                  (*((uint32_t *)0X020C406C))
#define CCM_CCGR2                                  (*((uint32_t *)0X020C4070))
#define CCM_CCGR3                                  (*((uint32_t *)0X020C4074))
#define CCM_CCGR4                                  (*((uint32_t *)0X020C4078))
#define CCM_CCGR5                                  (*((uint32_t *)0X020C407C))
#define CCM_CCGR6                                  (*((uint32_t *)0X020C4080))

#define IOMUXC_SW_MUX_CTL_PAD_GPIO1_IO03           (*((uint32_t *)0x20E0068))
#define IOMUXC_SW_MUX_CTL_PAD_UART1_CTS_B          (*((uint32_t *)0x20E008C))
#define IOMUXC_SNVS_SW_MUX_CTL_PAD_SNVS_TAMPER1    (*((uint32_t *)0x229000C))

#define IOMUXC_SW_PAD_CTL_PAD_GPIO1_IO03           (*((uint32_t *)0x20E02f4))
#define IOMUXC_SW_PAD_CTL_PAD_UART1_CTS_B          (*((uint32_t *)0x20E0318))
#define IOMUXC_SNVS_SW_PAD_CTL_PAD_SNVS_TAMPER1    (*((uint32_t *)0x2290050))

#define GPIO1_GDIR                                 (*((uint32_t *)0x209C004))
#define GPIO5_GDIR                                 (*((uint32_t *)0x20AC004))

#define GPIO1_DR                                   (*((uint32_t *)0X209C000))
#define GPIO5_DR                                   (*((uint32_t *)0X209C000))

#endif