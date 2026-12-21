#include "unity_fixture.h"
#include "gpio.h"
#include "beep.h"
#include "test_log.h"

TEST_GROUP(BEEP);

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

TEST_SETUP(BEEP)
{
    log_init();
    init_reg_addr();
}

TEST_TEAR_DOWN(BEEP)
{
    init_reg_addr();
}

TEST(BEEP, TEST_INIT_SUCCESS_0001)
{
    uint32_t beep_status = BEEP_STATUS_ON;
    uint32_t level = LEVEL_LOW;

    TEST_ASSERT(beep_init());
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_OFF, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_HIGH, level);
}

TEST(BEEP, TEST_SET_SUCCESS_0001)
{
    uint32_t beep_status = BEEP_STATUS_ON;
    uint32_t level = LEVEL_LOW;

    TEST_ASSERT(beep_init());
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_OFF, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_HIGH, level);

    beep_status = BEEP_STATUS_ON;
    TEST_ASSERT(beep_status_set(beep_status));
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_ON, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_LOW, level);

    beep_status = BEEP_STATUS_OFF;
    TEST_ASSERT(beep_status_set(beep_status));
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_OFF, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_HIGH, level);

    beep_status = BEEP_STATUS_ON;
    TEST_ASSERT(beep_status_set(beep_status));
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_ON, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_LOW, level);
}

TEST(BEEP, TEST_TOGGLE_SUCCESS_0001)
{
    uint32_t beep_status = BEEP_STATUS_ON;
    uint32_t level = LEVEL_LOW;

    TEST_ASSERT(beep_init());
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_OFF, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_HIGH, level);

    beep_status = BEEP_STATUS_ON;
    TEST_ASSERT(beep_status_set(beep_status));
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_ON, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_LOW, level);

    TEST_ASSERT(beep_status_toggle());
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_OFF, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_HIGH, level);

    TEST_ASSERT(beep_status_toggle());
    TEST_ASSERT(beep_status_get(&beep_status));
    TEST_ASSERT_EQUAL(BEEP_STATUS_ON, beep_status);
    TEST_ASSERT(gpio_io_level_query(GPIO5_ID, IO1_ID, &level));
    TEST_ASSERT_EQUAL(LEVEL_LOW, level);
}

TEST_GROUP_RUNNER(BEEP)
{
    RUN_TEST_CASE(BEEP, TEST_INIT_SUCCESS_0001);
    RUN_TEST_CASE(BEEP, TEST_SET_SUCCESS_0001);
    RUN_TEST_CASE(BEEP, TEST_TOGGLE_SUCCESS_0001);
}