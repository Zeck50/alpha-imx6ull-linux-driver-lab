#include "unity_fixture.h"
#include "gpio.h"
#include "stdlib.h"
#include "test_log.h"
#include "dfx_log.h"

TEST_GROUP(GPIO);

static uint32_t g_mock_regs[GPIO_REG_SIZE][4];

static volatile gpio_reg_t g_test_gpio_reg[GPIO_REG_SIZE] ={
	{
		.gpio_id=GPIO1_ID,
		.gpio_io_id=IO3_ID,
		.mux_reg = {
			.reg_addr=GPIO1_IO03_MUX_ADDR,
			.reg_value=MUX_MODE_GPIO,
		},
		.pad_ctl_reg = {
			.reg_addr=GPIO1_IO03_PAD_ADDR,
			.reg_value=0x0U,
		},
		.gdir_reg = {
			.reg_addr=GPIO1_GDIR_ADDR,
			.reg_value=UINT32_MAX,
		},
		.dr_reg = {
			.reg_addr=GPIO1_DR_ADDR,
			.reg_value=UINT32_MAX,
		},
	},
	{
		.gpio_id=GPIO1_ID,
		.gpio_io_id=IO18_ID,
		.mux_reg = {
			.reg_addr=GPIO1_IO18_MUX_ADDR,
			.reg_value=MUX_MODE_GPIO,
		},
		.pad_ctl_reg = {
			.reg_addr=GPIO1_IO18_PAD_ADDR,
			.reg_value=0x0U,
		},
		.gdir_reg = {
			.reg_addr=GPIO1_GDIR_ADDR,
			.reg_value=UINT32_MAX,
		},
		.dr_reg = {
			.reg_addr=GPIO1_DR_ADDR,
			.reg_value=UINT32_MAX,
		},
	},
	{
		.gpio_id=GPIO5_ID,
		.gpio_io_id=IO1_ID,
		.mux_reg = {
			.reg_addr=GPIO5_IO01_MUX_ADDR,
			.reg_value=MUX_MODE_GPIO,
		},
		.pad_ctl_reg = {
			.reg_addr=GPIO5_IO01_PAD_ADDR,
			.reg_value=0x0U,
		},
		.gdir_reg = {
			.reg_addr=GPIO5_GDIR_ADDR,
			.reg_value=UINT32_MAX,
		},
		.dr_reg = {
			.reg_addr=GPIO5_DR_ADDR,
			.reg_value=UINT32_MAX,
		},
	},
};

static void init_reg_addr()
{
    for (uint32_t i = 0; i < GPIO_REG_SIZE; ++i)
    {
        g_mock_regs[i][0] = 0;
        g_mock_regs[i][1] = 0;
        g_mock_regs[i][2] = 0;
        g_mock_regs[i][3] = 0;

        g_test_gpio_reg[i].mux_reg.reg_addr =
            (uintptr_t)&g_mock_regs[i][0];
        g_test_gpio_reg[i].pad_ctl_reg.reg_addr =
            (uintptr_t)&g_mock_regs[i][1];
        g_test_gpio_reg[i].gdir_reg.reg_addr =
            (uintptr_t)&g_mock_regs[i][2];
        g_test_gpio_reg[i].dr_reg.reg_addr =
            (uintptr_t)&g_mock_regs[i][3];

        for_test_gpio_inject(&g_test_gpio_reg[i]);
    }
}

TEST_SETUP(GPIO)
{
    log_init();
    init_reg_addr();
}

TEST_TEAR_DOWN(GPIO)
{
    init_reg_addr();
}

TEST(GPIO, TEST_INIT_SUCCESS_0001)
{
    gpio_io_config_t gpio1_io3_config = {0};
    gpio1_io3_config.gpio_id = GPIO1_ID;
    gpio1_io3_config.gpio_io_id = IO3_ID;
    gpio1_io3_config.level = LEVEL_HIGH;
    gpio1_io3_config.direction = DIRECTION_OUT;
    gpio1_io3_config.gpio_io_pad_config_u.dse = DSE_6_R0_6;
    gpio1_io3_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio1_io3_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio_init(&gpio1_io3_config);

    gpio_reg_t gpio1_io3_reg1 = {0};
    gpio1_io3_reg1.gpio_id = GPIO1_ID;
    gpio1_io3_reg1.gpio_io_id = IO3_ID;
    for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);
    TEST_LOG_INFO("gpio1_io3_reg1.mux_reg.reg_value:%u", gpio1_io3_reg1.mux_reg.reg_value);
    TEST_LOG_INFO("gpio1_io3_reg1.pad_ctl_reg.reg_value:%u", gpio1_io3_reg1.pad_ctl_reg.reg_value);
    TEST_LOG_INFO("gpio1_io3_reg1.gdir_reg.reg_value:%u", gpio1_io3_reg1.gdir_reg.reg_value);
    TEST_LOG_INFO("gpio1_io3_reg1.dr_reg.reg_value:%u", gpio1_io3_reg1.dr_reg.reg_value);
}

TEST(GPIO, TEST_INIT_SUCCESS_0002)
{
    gpio_io_config_t gpio5_io1_config = {0};
    gpio5_io1_config.gpio_id = GPIO5_ID;
    gpio5_io1_config.gpio_io_id = IO1_ID;
    gpio5_io1_config.level = LEVEL_HIGH;
    gpio5_io1_config.direction = DIRECTION_OUT;
    gpio5_io1_config.gpio_io_pad_config_u.dse = DSE_6_R0_6;
    gpio5_io1_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio5_io1_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio_init(&gpio5_io1_config);

    gpio_reg_t gpio1_io5_reg1 = {0};
    gpio1_io5_reg1.gpio_id = GPIO5_ID;
    gpio1_io5_reg1.gpio_io_id = IO1_ID;
    for_test_gpio_read(&gpio1_io5_reg1);
    TEST_ASSERT_EQUAL(gpio1_io5_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io5_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio1_io5_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio1_io5_reg1.dr_reg.reg_value, UINT32_MAX);
    TEST_LOG_INFO("gpio1_io5_reg1.mux_reg.reg_value:%u", gpio1_io5_reg1.mux_reg.reg_value);
    TEST_LOG_INFO("gpio1_io5_reg1.pad_ctl_reg.reg_value:%u", gpio1_io5_reg1.pad_ctl_reg.reg_value);
    TEST_LOG_INFO("gpio1_io5_reg1.gdir_reg.reg_value:%u", gpio1_io5_reg1.gdir_reg.reg_value);
    TEST_LOG_INFO("gpio1_io5_reg1.dr_reg.reg_value:%u", gpio1_io5_reg1.dr_reg.reg_value);
}

TEST(GPIO, TEST_INIT_SUCCESS_0003)
{
    gpio_io_config_t gpio1_io18_config = {0};
    gpio1_io18_config.gpio_id = GPIO1_ID;
    gpio1_io18_config.gpio_io_id = IO18_ID;
    gpio1_io18_config.level = LEVEL_HIGH;
    gpio1_io18_config.direction = DIRECTION_OUT;
    gpio1_io18_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio1_io18_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio1_io18_config.gpio_io_pad_config_u.pue = PUE_1_PULL;
    gpio1_io18_config.gpio_io_pad_config_u.pus = PUS_3_22k_OHM_PULL_UP;
    gpio_init(&gpio1_io18_config);

    gpio_reg_t gpio1_io1_reg18 = {0};
    gpio1_io1_reg18.gpio_id = GPIO1_ID;
    gpio1_io1_reg18.gpio_io_id = IO18_ID;
    for_test_gpio_read(&gpio1_io1_reg18);
    TEST_ASSERT_EQUAL(gpio1_io1_reg18.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io1_reg18.pad_ctl_reg.reg_value, 0xF080);
    TEST_ASSERT_EQUAL(gpio1_io1_reg18.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio1_io1_reg18.dr_reg.reg_value, UINT32_MAX);
    TEST_LOG_INFO("gpio1_io1_reg18.mux_reg.reg_value:0x%x", gpio1_io1_reg18.mux_reg.reg_value);
    TEST_LOG_INFO("gpio1_io1_reg18.pad_ctl_reg.reg_value:0x%x", gpio1_io1_reg18.pad_ctl_reg.reg_value);
    TEST_LOG_INFO("gpio1_io1_reg18.gdir_reg.reg_value:0x%x", gpio1_io1_reg18.gdir_reg.reg_value);
    TEST_LOG_INFO("gpio1_io1_reg18.dr_reg.reg_value:0x%x", gpio1_io1_reg18.dr_reg.reg_value);
}

TEST(GPIO, TEST_UPDATE_SUCCESS_0001)
{
    gpio_io_config_t gpio1_io3_config = {0};
    gpio1_io3_config.gpio_id = GPIO1_ID;
    gpio1_io3_config.gpio_io_id = IO3_ID;
    gpio1_io3_config.level = LEVEL_HIGH;
    gpio1_io3_config.direction = DIRECTION_OUT;
    gpio1_io3_config.gpio_io_pad_config_u.dse = DSE_6_R0_6;
    gpio1_io3_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio1_io3_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio_init(&gpio1_io3_config);

    gpio_reg_t gpio1_io3_reg1 = {0};
    gpio1_io3_reg1.gpio_id = GPIO1_ID;
    gpio1_io3_reg1.gpio_io_id = IO3_ID;

    for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);

    gpio1_io3_config.level = LEVEL_LOW;
    gpio_update_io_level(&gpio1_io3_config);
    for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_LOG_INFO("## gpio1_io3_reg1.dr_reg.reg_value:%x", gpio1_io3_reg1.dr_reg.reg_value);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, 0xFFFFFFF7);

    gpio1_io3_config.level = LEVEL_HIGH;
    gpio_update_io_level(&gpio1_io3_config);
    for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);
    

    gpio1_io3_config.level = LEVEL_LOW;
    gpio_update_io_level(&gpio1_io3_config);
    for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, 0xFFFFFFF7);
}

TEST(GPIO, TEST_UPDATE_SUCCESS_0002)
{
    gpio_io_config_t gpio5_io1_config = {0};
    gpio5_io1_config.gpio_id = GPIO5_ID;
    gpio5_io1_config.gpio_io_id = IO1_ID;
    gpio5_io1_config.level = LEVEL_HIGH;
    gpio5_io1_config.direction = DIRECTION_OUT;
    gpio5_io1_config.gpio_io_pad_config_u.dse = DSE_6_R0_6;
    gpio5_io1_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio5_io1_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio_init(&gpio5_io1_config);

    gpio_reg_t gpio5_io1_reg1 = {0};
    gpio5_io1_reg1.gpio_id = GPIO5_ID;
    gpio5_io1_reg1.gpio_io_id = IO1_ID;

    for_test_gpio_read(&gpio5_io1_reg1);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.dr_reg.reg_value, UINT32_MAX);

    gpio5_io1_config.level = LEVEL_LOW;
    gpio_update_io_level(&gpio5_io1_config);
    for_test_gpio_read(&gpio5_io1_reg1);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.dr_reg.reg_value, 0xFFFFFFFD);

    gpio5_io1_config.level = LEVEL_HIGH;
    gpio_update_io_level(&gpio5_io1_config);
    for_test_gpio_read(&gpio5_io1_reg1);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.dr_reg.reg_value, UINT32_MAX);

    gpio5_io1_config.level = LEVEL_LOW;
    gpio_update_io_level(&gpio5_io1_config);
    for_test_gpio_read(&gpio5_io1_reg1);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.pad_ctl_reg.reg_value, 0x10B0);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.gdir_reg.reg_value, UINT32_MAX);
    TEST_ASSERT_EQUAL(gpio5_io1_reg1.dr_reg.reg_value, 0xFFFFFFFD);
}

TEST(GPIO, TEST_UPDATE_SUCCESS_0003)
{
    gpio_io_config_t gpio1_io18_config = {0};
    gpio1_io18_config.gpio_id = GPIO1_ID;
    gpio1_io18_config.gpio_io_id = IO18_ID;
    gpio1_io18_config.level = LEVEL_HIGH;
    gpio1_io18_config.direction = DIRECTION_IN;
    gpio1_io18_config.gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ;
    gpio1_io18_config.gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED;
    gpio1_io18_config.gpio_io_pad_config_u.pue = PUE_1_PULL;
    gpio1_io18_config.gpio_io_pad_config_u.pus = PUS_3_22k_OHM_PULL_UP;
    gpio_init(&gpio1_io18_config);

    gpio_reg_t gpio1_io18_reg1 = {0};
    gpio1_io18_reg1.gpio_id = GPIO1_ID;
    gpio1_io18_reg1.gpio_io_id = IO18_ID;

    for_test_gpio_read(&gpio1_io18_reg1);
    TEST_ASSERT_EQUAL(gpio1_io18_reg1.mux_reg.reg_value, 0x5);
    TEST_ASSERT_EQUAL(gpio1_io18_reg1.pad_ctl_reg.reg_value, 0xF080);
    TEST_ASSERT_EQUAL(gpio1_io18_reg1.gdir_reg.reg_value, 0XFFFBFFFF);
    TEST_ASSERT_EQUAL(gpio1_io18_reg1.dr_reg.reg_value, UINT32_MAX);

    gpio1_io18_reg1.dr_reg.reg_value = 0XFFFBFFFF;
    for_test_gpio_inject(&gpio1_io18_reg1);
    for_test_gpio_read(&gpio1_io18_reg1);
    TEST_ASSERT_EQUAL(gpio1_io18_reg1.dr_reg.reg_value, 0XFFFBFFFF);
}
    


TEST_GROUP_RUNNER(GPIO)
{
    RUN_TEST_CASE(GPIO, TEST_INIT_SUCCESS_0001);
    RUN_TEST_CASE(GPIO, TEST_INIT_SUCCESS_0002);
    RUN_TEST_CASE(GPIO, TEST_INIT_SUCCESS_0003);
    RUN_TEST_CASE(GPIO, TEST_UPDATE_SUCCESS_0001);
    RUN_TEST_CASE(GPIO, TEST_UPDATE_SUCCESS_0002);
    RUN_TEST_CASE(GPIO, TEST_UPDATE_SUCCESS_0003);
}