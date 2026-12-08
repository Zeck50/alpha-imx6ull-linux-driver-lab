#include "unity_fixture.h"
#include "gpio.h"
#include "led.h"

TEST_GROUP(LED);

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

TEST_SETUP(LED)
{
    init_reg_addr();
}

TEST_TEAR_DOWN(LED)
{
    init_reg_addr();
}

TEST(LED, TEST_INIT_SUCCESS_0001)
{
	gpio_reg_t gpio1_io3_reg1 = {0};
    gpio1_io3_reg1.gpio_id = GPIO1_ID;
    gpio1_io3_reg1.gpio_io_id = IO3_ID;
    
    led_init();
    TEST_ASSERT_EQUAL(LED_STATUS_OFF, led_get_status());

	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);
}

TEST(LED, TEST_SET_SUCCESS_0001)
{
	gpio_io_config_t gpio_io_config = {0};
    gpio_io_config.gpio_id = GPIO1_ID;
    gpio_io_config.gpio_io_id = IO3_ID;

    gpio_reg_t gpio1_io3_reg1 = {0};
    gpio1_io3_reg1.gpio_id = GPIO1_ID;
    gpio1_io3_reg1.gpio_io_id = IO3_ID;

    led_init();
    TEST_ASSERT_EQUAL(LED_STATUS_OFF, led_get_status());
    gpio_query_io_level(&gpio_io_config);
    TEST_ASSERT_EQUAL(LEVEL_HIGH, gpio_io_config.level);
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);

    led_set_status(LED_STATUS_ON);
    TEST_ASSERT_EQUAL(LED_STATUS_ON, led_get_status());
    gpio_query_io_level(&gpio_io_config);
    TEST_ASSERT_EQUAL(LEVEL_LOW, gpio_io_config.level);
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, 0XFFFFFFF7);


    led_set_status(LED_STATUS_OFF);
    TEST_ASSERT_EQUAL(LED_STATUS_OFF, led_get_status());
    gpio_query_io_level(&gpio_io_config);
    TEST_ASSERT_EQUAL(LEVEL_HIGH, gpio_io_config.level);
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);

    led_set_status(LED_STATUS_ON);
    TEST_ASSERT_EQUAL(LED_STATUS_ON, led_get_status());
    gpio_query_io_level(&gpio_io_config);
    TEST_ASSERT_EQUAL(LEVEL_LOW, gpio_io_config.level);
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, 0XFFFFFFF7);
}

TEST(LED, TEST_TOGGLE_SUCCESS_0001)
{
    gpio_io_config_t gpio_io_config = {0};
    gpio_io_config.gpio_id = GPIO1_ID;
    gpio_io_config.gpio_io_id = IO3_ID;

	gpio_reg_t gpio1_io3_reg1 = {0};
    gpio1_io3_reg1.gpio_id = GPIO1_ID;
    gpio1_io3_reg1.gpio_io_id = IO3_ID;

    led_init();
    TEST_ASSERT_EQUAL(LED_STATUS_OFF, led_get_status());
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);


    led_set_status(LED_STATUS_ON);
    TEST_ASSERT_EQUAL(LED_STATUS_ON, led_get_status());
    gpio_query_io_level(&gpio_io_config);
    TEST_ASSERT_EQUAL(LEVEL_LOW, gpio_io_config.level);
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, 0XFFFFFFF7);

    led_toggle();
    TEST_ASSERT_EQUAL(LED_STATUS_OFF, led_get_status());
    gpio_query_io_level(&gpio_io_config);
    TEST_ASSERT_EQUAL(LEVEL_HIGH, gpio_io_config.level);
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, UINT32_MAX);

    led_toggle();
    TEST_ASSERT_EQUAL(LED_STATUS_ON, led_get_status());
    gpio_query_io_level(&gpio_io_config);
    TEST_ASSERT_EQUAL(LEVEL_LOW, gpio_io_config.level);
	for_test_gpio_read(&gpio1_io3_reg1);
    TEST_ASSERT_EQUAL(gpio1_io3_reg1.dr_reg.reg_value, 0XFFFFFFF7);
}

TEST_GROUP_RUNNER(LED)
{
    RUN_TEST_CASE(LED, TEST_INIT_SUCCESS_0001);
    RUN_TEST_CASE(LED, TEST_SET_SUCCESS_0001);
    RUN_TEST_CASE(LED, TEST_TOGGLE_SUCCESS_0001);
}