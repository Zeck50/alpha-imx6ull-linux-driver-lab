#ifndef __GPIO_H
#define __GPIO_H

#include <stdint.h>
#include "common.h"

#define GPIO_REG_SIZE 3

#define GPIO1_IO03_MUX_ADDR 0x020E0068U
#define GPIO1_IO18_MUX_ADDR 0x020E008CU
#define GPIO5_IO01_MUX_ADDR 0x0229000CU

#define GPIO1_IO03_PAD_ADDR 0x0020E02F4
#define GPIO1_IO18_PAD_ADDR 0x0020E0318
#define GPIO5_IO01_PAD_ADDR 0x02290050U

#define GPIO1_GDIR_ADDR 0x209C004
#define GPIO5_GDIR_ADDR 0x20AC004
#define GPIO1_DR_ADDR 0X209C000
#define GPIO5_DR_ADDR 0X20AC000

#define MUX_MODE_GPIO 0x5
#define MUX_MODE_GPIO_MASK 0xF

typedef enum gpio_id
{
    GPIO1_ID = 1,
    GPIO5_ID = 5,
    GPIO_ID_END,

} gpio_id_t;

typedef enum gpio_io_id
{
    IO1_ID = 1,
    IO3_ID = 3,
    IO18_ID = 18,
    IO_ID_END,
} gpio_io_id_t;

typedef enum hys_status
{
    HYS_STATUS_DISABLED,
    HYS_STATUS_ENABLED,
    HYS_STATUS_END,
} hys_status_t;

typedef enum pus_status
{
    PUS_0_100k_OHM_PULL_DOWN,
    PUS_1_47k_OHM_PULL_UP,
    PUS_2_100k_OHM_PULL_UP,
    PUS_3_22k_OHM_PULL_UP,
    PUS_END,
} pus_status_t;

typedef enum pue_status
{
    PUE_0_KEEPER,
    PUE_1_PULL,
    PUE_END,
} pue_status_t;

typedef enum pke_status
{
    PKE_0_PULL_KEEPER_DISABLED,
    PKE_1_PULL_KEEPER_ENABLED,
    PKE_END,
} pke_status_t;

typedef enum ode_status
{
    ODE_0_OPEN_DRAIN_DISABLED,
    ODE_1_OPEN_DRAIN_ENABLED,
    ODE_END,
} ode_status_t;

typedef enum speed_status
{
    SPEED_0_LOW_50MHZ,
    SPEED_1_MEDIUM_100MHZ,
    SPEED_2_MEDIUM_100MHZ,
    SPEED_3_MAX_200MHZ,
    SPEED_END,
} speed_status_t;

typedef enum dse_status
{
    DSE_0_OUTPUT_DRIVER_DISABLED,
    DSE_1_R0_260_OHM__3_3V_150_OHM_1_8V_240OHM_FOR_DDR,
    DSE_2_R0_2,
    DSE_3_R0_3,
    DSE_4_R0_4,
    DSE_5_R0_5,
    DSE_6_R0_6,
    DSE_7_R0_7,
    DSE_END,
} dse_status_t;

typedef enum sre_status
{
    SRE_0_SLOW_SLEW_RATE,
    SRE_1_FAST_SLEW_RATE,
    SRE_END,
} sre_status_t;

typedef enum gpio_io_level
{
    LEVEL_LOW,
    LEVEL_HIGH,
    LEVEL_STATUS_END,
} gpio_io_level_t;

typedef enum gpio_io_direction
{
    DIRECTION_IN,
    DIRECTION_OUT,
    DIRECTION_END
} gpio_io_direction_t;

typedef union
{
    uint32_t value;
    struct
    {
        uint8_t sre : 1;
        uint8_t reserved0 : 2;
        uint8_t dse : 3;
        uint8_t speed : 2;
        uint8_t reserved1 : 3;
        uint8_t ode : 1;
        uint8_t pke : 1;
        uint8_t pue : 1;
        uint8_t pus : 2;
        uint8_t hys : 1;
        uint8_t reserved3 : 7;
        uint8_t reserved4 : 8;
    }
} gpio_io_sw_pad_ctl_config_union_t;

typedef struct gpio_io_config
{
    enum gpio_id gpio_id;
    enum gpio_io_id gpio_io_id;
    enum gpio_io_direction direction;
    enum gpio_io_level level;
    gpio_io_sw_pad_ctl_config_union_t gpio_io_pad_config_u;
} gpio_io_config_t;

typedef struct gpio_io_reg
{
    volatile uintptr_t reg_addr;
    volatile uint32_t reg_value;

} gpio_io_reg_t;

typedef struct gpio_reg
{
    enum gpio_id gpio_id;
    enum gpio_io_id gpio_io_id;
    volatile uintptr_t mux_reg_addr;
    volatile uintptr_t pad_ctl_reg_addr;
    volatile uintptr_t gdir_reg_addr;
    volatile uintptr_t dr_reg_addr;
} gpio_reg_t;

int gpio_init(const gpio_io_config_t *gpio_io_config_ptr);
int gpio_io_level_query(const uint32_t gpio_id, const uint32_t gpio_io_id, uint32_t *level_ptr);
int gpio_io_level_update(const uint32_t gpio_id, const uint32_t gpio_io_id, const uint32_t level);
int gpio_reg_group_update(const gpio_io_config_t *gpio_io_config_ptr);
int gpio_reg_group_read(const uint32_t gpio_id, const uint32_t gpio_io_id, gpio_io_config_t *gpio_io_config_ptr);
#ifdef TEST
int for_test_gpio_inject(gpio_reg_t *input_gpio_reg_ptr);
int for_test_gpio_read(gpio_reg_t *input_gpio_reg);
#endif

#endif
