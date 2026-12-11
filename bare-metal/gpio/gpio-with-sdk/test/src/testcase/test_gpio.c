#include "unity_fixture.h"
#include "gpio.h"
#include "stdlib.h"
#include "test_log.h"
#include "dfx_log.h"

TEST_GROUP(GPIO);

static uint32_t g_mock_regs[GPIO_REG_SIZE][4];

static gpio_reg_t g_gpio_reg[GPIO_REG_SIZE] = {
    {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO3_ID,
    },
    {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO18_ID,
    },
    {
        .gpio_id = GPIO5_ID,
        .gpio_io_id = IO1_ID,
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

        g_gpio_reg[i].mux_reg_addr = (uintptr_t)&g_mock_regs[i][0];
        g_gpio_reg[i].pad_ctl_reg_addr = (uintptr_t)&g_mock_regs[i][1];
        g_gpio_reg[i].gdir_reg_addr = (uintptr_t)&g_mock_regs[i][2];
        g_gpio_reg[i].dr_reg_addr = (uintptr_t)&g_mock_regs[i][3];

        for_test_gpio_inject(&g_gpio_reg[i]);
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
    gpio_io_config_t gpio1_io18_config = {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO18_ID,
        .level = LEVEL_HIGH,
        .direction = DIRECTION_OUT,
        .gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ,
        .gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED,
        .gpio_io_pad_config_u.pue = PUE_1_PULL,
        .gpio_io_pad_config_u.pus = PUS_3_22k_OHM_PULL_UP,
    };
    TEST_ASSERT(gpio_init(&gpio1_io18_config));

    gpio_reg_t gpio1_io18_reg1 = {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO18_ID,
    };

    TEST_ASSERT(for_test_gpio_read(&gpio1_io18_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio1_io18_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0xF080, READ_REG32(gpio1_io18_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x40000, READ_REG32(gpio1_io18_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x40000, READ_REG32(gpio1_io18_reg1.dr_reg_addr));
}

TEST(GPIO, TEST_UPDATE_SUCCESS_0001)
{
    gpio_io_config_t gpio1_io3_config = {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO3_ID,
        .level = LEVEL_HIGH,
        .direction = DIRECTION_OUT,
        .gpio_io_pad_config_u.dse = DSE_6_R0_6,
        .gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ,
        .gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED,
    };
    TEST_ASSERT(gpio_init(&gpio1_io3_config));

    gpio_reg_t gpio1_io3_reg1 = {
        .gpio_id = GPIO1_ID,
        .gpio_io_id = IO3_ID,
    };

    TEST_ASSERT(for_test_gpio_read(&gpio1_io3_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio1_io3_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio1_io3_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x8, READ_REG32(gpio1_io3_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x8, READ_REG32(gpio1_io3_reg1.dr_reg_addr));

    gpio1_io3_config.level = LEVEL_LOW;
    TEST_ASSERT(gpio_io_level_update(gpio1_io3_config.gpio_id, gpio1_io3_config.gpio_io_id, gpio1_io3_config.level));
    TEST_ASSERT(for_test_gpio_read(&gpio1_io3_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio1_io3_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio1_io3_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x8, READ_REG32(gpio1_io3_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x0, READ_REG32(gpio1_io3_reg1.dr_reg_addr));

    gpio1_io3_config.level = LEVEL_HIGH;
    TEST_ASSERT(gpio_io_level_update(gpio1_io3_config.gpio_id, gpio1_io3_config.gpio_io_id, gpio1_io3_config.level));
    TEST_ASSERT(for_test_gpio_read(&gpio1_io3_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio1_io3_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio1_io3_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x8, READ_REG32(gpio1_io3_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x8, READ_REG32(gpio1_io3_reg1.dr_reg_addr));

    gpio1_io3_config.level = LEVEL_LOW;
    TEST_ASSERT(gpio_io_level_update(gpio1_io3_config.gpio_id, gpio1_io3_config.gpio_io_id, gpio1_io3_config.level));
    TEST_ASSERT(for_test_gpio_read(&gpio1_io3_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio1_io3_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio1_io3_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x8, READ_REG32(gpio1_io3_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x0, READ_REG32(gpio1_io3_reg1.dr_reg_addr));
}

TEST(GPIO, TEST_UPDATE_SUCCESS_0002)
{
    gpio_io_config_t gpio5_io1_config = {
        .gpio_id = GPIO5_ID,
        .gpio_io_id = IO1_ID,
        .level = LEVEL_HIGH,
        .direction = DIRECTION_OUT,
        .gpio_io_pad_config_u.dse = DSE_6_R0_6,
        .gpio_io_pad_config_u.speed = SPEED_2_MEDIUM_100MHZ,
        .gpio_io_pad_config_u.pke = PKE_1_PULL_KEEPER_ENABLED,
    };
    TEST_ASSERT(gpio_init(&gpio5_io1_config));

    gpio_reg_t gpio5_io1_reg1 = {
        .gpio_id = GPIO5_ID,
        .gpio_io_id = IO1_ID,
    };

    TEST_ASSERT(for_test_gpio_read(&gpio5_io1_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio5_io1_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio5_io1_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x2, READ_REG32(gpio5_io1_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x2, READ_REG32(gpio5_io1_reg1.dr_reg_addr));

    gpio5_io1_config.level = LEVEL_LOW;
    TEST_ASSERT(gpio_io_level_update(gpio5_io1_reg1.gpio_id, gpio5_io1_config.gpio_io_id, gpio5_io1_config.level));
    TEST_ASSERT(for_test_gpio_read(&gpio5_io1_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio5_io1_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio5_io1_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x2, READ_REG32(gpio5_io1_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x0, READ_REG32(gpio5_io1_reg1.dr_reg_addr));

    gpio5_io1_config.level = LEVEL_HIGH;
    TEST_ASSERT(gpio_io_level_update(gpio5_io1_reg1.gpio_id, gpio5_io1_config.gpio_io_id, gpio5_io1_config.level));
    TEST_ASSERT(for_test_gpio_read(&gpio5_io1_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio5_io1_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio5_io1_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x2, READ_REG32(gpio5_io1_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x2, READ_REG32(gpio5_io1_reg1.dr_reg_addr));

    gpio5_io1_config.level = LEVEL_LOW;
    TEST_ASSERT(gpio_io_level_update(gpio5_io1_config.gpio_id, gpio5_io1_config.gpio_io_id, gpio5_io1_config.level));
    TEST_ASSERT(for_test_gpio_read(&gpio5_io1_reg1));
    TEST_ASSERT_EQUAL(0x5, READ_REG32(gpio5_io1_reg1.mux_reg_addr));
    TEST_ASSERT_EQUAL(0x10B0, READ_REG32(gpio5_io1_reg1.pad_ctl_reg_addr));
    TEST_ASSERT_EQUAL(0x2, READ_REG32(gpio5_io1_reg1.gdir_reg_addr));
    TEST_ASSERT_EQUAL(0x0, READ_REG32(gpio5_io1_reg1.dr_reg_addr));
}

TEST_GROUP_RUNNER(GPIO)
{
    RUN_TEST_CASE(GPIO, TEST_INIT_SUCCESS_0001);
    RUN_TEST_CASE(GPIO, TEST_UPDATE_SUCCESS_0001);
    RUN_TEST_CASE(GPIO, TEST_UPDATE_SUCCESS_0002);
}