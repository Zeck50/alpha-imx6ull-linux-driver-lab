#include "fsl_clock.h"
#include "common.h"
#include "clk.h"

int clk_enable(void)
{
    CLOCK_EnableClock(kCLOCK_Uart1);
    CLOCK_EnableClock(kCLOCK_Gpio1);
    CLOCK_EnableClock(kCLOCK_Gpio5);
    CLOCK_EnableClock(kCLOCK_Iomuxc);
    CLOCK_EnableClock(kCLOCK_IomuxcSnvs);

    return RESULT_SUCCESS;
}

static int arm_core_clk_init()
{
    // 1. set arm core clk freq to 792MHz.
    // 1.1 switch arm pll src.
    if (CLOCK_GetMux(kCLOCK_Pll1SwMux) == 0)
    {
        // set step clk freq to 24MHz.
        CLOCK_SetMux(kCLOCK_StepMux, 0);
        // switch clk src to step_clk.
        CLOCK_SetMux(kCLOCK_Pll1SwMux, 1);
    }

    // 1.2 set arm pll1 module freq.
    clock_arm_pll_config_t arm_pll_cfg = {.loopDivider = 0x58};
    CLOCK_InitArmPll(&arm_pll_cfg);

    // 1.3 switch arm clk freq to arm pll.
    CLOCK_SetMux(kCLOCK_Pll1SwMux, 0);

    // 1.4 set divider value to 2, which means arm_core_freq = pllfreq / 2.
    CLOCK_SetDiv(kCLOCK_ArmDiv, 1);

    return RESULT_SUCCESS;
}

static int pll2_clk_init()
{
    CLOCK_InitSysPfd(kCLOCK_Pfd0, 27);
    CLOCK_InitSysPfd(kCLOCK_Pfd1, 16);
    // Do not disable pll2 pdf2 clk, which is clk src of DDR where stack and instructions located.
    // CLOCK_InitSysPfd(kCLOCK_Pfd2, 24);
    CLOCK_InitSysPfd(kCLOCK_Pfd3, 32);

    return RESULT_SUCCESS;
}

static int pll3_clk_init()
{
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd0, 12);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd1, 16);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd2, 17);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd3, 19);

    return RESULT_SUCCESS;
}

static int pll3_clk_init()
{
    CLOCK_SetMux(kCLOCK_PrePeriphMux, 1);
    CLOCK_SetMux(kCLOCK_PeriphMux, 0);

    return RESULT_SUCCESS;
}

static int ipg_clk_init()
{
    CLOCK_SetDiv(kCLOCK_IpgDiv, 1);

    return RESULT_SUCCESS;
}

static int per_clk_init()
{
    CLOCK_SetMux(kCLOCK_PerclkMux, 0);
    CLOCK_SetDiv(kCLOCK_PerclkDiv, 0);

    return RESULT_SUCCESS;
}

static int xtal_init()
{
    CLOCK_SetXtalFreq(24000000U);
    CLOCK_SetRtcXtalFreq(32768U);

    return RESULT_SUCCESS;
}

int clk_init()
{
    xtal_init();
    arm_core_clk_init();
    pll2_clk_init();
    pll3_clk_init();
    ahb_clk_init();
    ipg_clk_init();
    per_clk_init();

    return RESULT_SUCCESS;
}

static void delay_basic(uint32_t n)
{
    while (n--)
    {
    }
}

void delay_ms(uint32_t n)
{
    while (n--)
    {
        delay_basic(0x7ff);
    }
}

void delay_s(uint32_t n)
{
    while (n--)
    {
        delay_ms(1000);
    }
}
