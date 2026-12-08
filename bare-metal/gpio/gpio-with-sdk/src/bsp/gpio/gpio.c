#include "fsl_iomuxc.h"
#include "gpio.h"
#include "dfx_log.h"

static uint32_t g_gpio1_io3_level = UINT32_MAX;
static uint32_t g_gpio1_io18_level = UINT32_MAX;
static uint32_t g_gpio5_io1_level = UINT32_MAX;

static volatile gpio_reg_t g_gpio_reg[GPIO_REG_SIZE] = {
	{
		.gpio_id = GPIO1_ID,
		.gpio_io_id = IO3_ID,
		.mux_reg = {
			.reg_addr = GPIO1_IO03_MUX_ADDR,
			.reg_value = MUX_MODE_GPIO,
		},
		.pad_ctl_reg = {
			.reg_addr = GPIO1_IO03_PAD_ADDR,
			.reg_value = 0x0U,
		},
		.gdir_reg = {
			.reg_addr = GPIO1_GDIR_ADDR,
			.reg_value = UINT32_MAX,
		},
		.dr_reg = {
			.reg_addr = GPIO1_DR_ADDR,
			.reg_value = UINT32_MAX,
		},
	},
	{
		.gpio_id = GPIO1_ID,
		.gpio_io_id = IO18_ID,
		.mux_reg = {
			.reg_addr = GPIO1_IO18_MUX_ADDR,
			.reg_value = MUX_MODE_GPIO,
		},
		.pad_ctl_reg = {
			.reg_addr = GPIO1_IO18_PAD_ADDR,
			.reg_value = 0x0U,
		},
		.gdir_reg = {
			.reg_addr = GPIO1_GDIR_ADDR,
			.reg_value = UINT32_MAX,
		},
		.dr_reg = {
			.reg_addr = GPIO1_DR_ADDR,
			.reg_value = UINT32_MAX,
		},
	},
	{
		.gpio_id = GPIO5_ID,
		.gpio_io_id = IO1_ID,
		.mux_reg = {
			.reg_addr = GPIO5_IO01_MUX_ADDR,
			.reg_value = MUX_MODE_GPIO,
		},
		.pad_ctl_reg = {
			.reg_addr = GPIO5_IO01_PAD_ADDR,
			.reg_value = 0x0U,
		},
		.gdir_reg = {
			.reg_addr = GPIO5_GDIR_ADDR,
			.reg_value = UINT32_MAX,
		},
		.dr_reg = {
			.reg_addr = GPIO5_DR_ADDR,
			.reg_value = UINT32_MAX,
		},
	},
};

void gpio_reg_update(const gpio_io_config_t *gpio_io_config)
{
	uint32_t i = 0;
	for (; i < GPIO_REG_SIZE; i++)
	{

		uint32_t input_gpio_id = gpio_io_config->gpio_id;
		uint32_t input_gpio_io_id = gpio_io_config->gpio_io_id;
		uint32_t input_pad_ctl_reg_value = gpio_io_config->gpio_io_pad_config_u.value;
		uint32_t input_io_dir = gpio_io_config->direction;
		uint32_t input_io_level = gpio_io_config->level;

		uint32_t g_gpio_id = g_gpio_reg[i].gpio_id;
		uint32_t g_gpio_io_id = g_gpio_reg[i].gpio_io_id;
		uint32_t g_pad_ctl_reg_value = g_gpio_reg[i].pad_ctl_reg.reg_value;
		uint32_t g_io_dir = BIT_GET_VAR(g_gpio_reg[i].gdir_reg.reg_value, g_gpio_io_id);
		uint32_t g_io_level = BIT_GET_VAR(g_gpio_reg[i].dr_reg.reg_value, g_gpio_io_id);

		if (g_gpio_id == input_gpio_id && g_gpio_io_id == input_gpio_io_id)
		{
			bool is_mux_reg_need_update = (READ_REG32(g_gpio_reg[i].mux_reg.reg_addr) != MUX_MODE_GPIO);
			bool is_pad_reg_need_update = (g_gpio_reg[i].pad_ctl_reg.reg_value != input_pad_ctl_reg_value);
			bool is_gdir_need_update = (g_io_dir != input_io_dir);
			bool is_dr_need_update = (g_io_level != input_io_level);
			BSP_LOG_INFO("g_io_level:%u, input_io_level:%u\n", g_io_level, input_io_level);
			BSP_LOG_INFO("is_mux_reg_need_update:%u, is_pad_reg_need_update:%u, is_gdir_need_update:%u, is_dr_need_update:%u \n", 
					is_mux_reg_need_update, is_pad_reg_need_update, is_gdir_need_update, is_dr_need_update);

			if (is_mux_reg_need_update)
			{
				g_gpio_reg[i].mux_reg.reg_value = MUX_MODE_GPIO;
				WRITE_REG32(g_gpio_reg[i].mux_reg.reg_addr, MUX_MODE_GPIO);
			}
			if (is_pad_reg_need_update)
			{
				g_gpio_reg[i].pad_ctl_reg.reg_value = input_pad_ctl_reg_value;
				WRITE_REG32(g_gpio_reg[i].pad_ctl_reg.reg_addr, g_gpio_reg[i].pad_ctl_reg.reg_value);
			}
			if (is_gdir_need_update)
			{
				if (input_io_dir == DIRECTION_OUT)
				{
					BIT_SET_VAR(g_gpio_reg[i].gdir_reg.reg_value, g_gpio_io_id);
				}
				if (input_io_dir == DIRECTION_IN)
				{
					BIT_CLR_VAR(g_gpio_reg[i].gdir_reg.reg_value, g_gpio_io_id);
				}
				WRITE_REG32(g_gpio_reg[i].dr_reg.reg_addr, g_gpio_reg[i].gdir_reg.reg_value);
			}
			if (is_dr_need_update)
			{
				if (input_io_level == LEVEL_HIGH)
				{
					BIT_SET_VAR(g_gpio_reg[i].dr_reg.reg_value, g_gpio_io_id);
				}
				if (input_io_level == LEVEL_LOW)
				{
					BIT_CLR_VAR(g_gpio_reg[i].dr_reg.reg_value, g_gpio_io_id);
				}
				WRITE_REG32(g_gpio_reg[i].dr_reg.reg_addr, g_gpio_reg[i].gdir_reg.reg_value);
			}
		}
	}
}

void gpio_reg_read(gpio_io_config_t *gpio_io_config)
{
	uint32_t i = 0;
	for (; i < GPIO_REG_SIZE; i++)
	{
		uint32_t input_gpio_id = gpio_io_config->gpio_id;
		uint32_t input_gpio_io_id = gpio_io_config->gpio_io_id;
		uint32_t g_gpio_id = g_gpio_reg[i].gpio_id;
		uint32_t g_gpio_io_id = g_gpio_reg[i].gpio_io_id;

		if (g_gpio_id == input_gpio_id && g_gpio_io_id == input_gpio_io_id)
		{
			uint32_t g_pad_ctl_reg_value = g_gpio_reg[i].pad_ctl_reg.reg_value;
			uint32_t g_io_dir = BIT_GET_VAR(g_gpio_reg[i].gdir_reg.reg_value, g_gpio_io_id);
			uint32_t g_io_level = BIT_GET_VAR(g_gpio_reg[i].dr_reg.reg_value, g_gpio_io_id);

			gpio_io_config->direction = g_io_dir;
			gpio_io_config->level = g_io_level;
			gpio_io_config->gpio_io_pad_config_u.value = g_pad_ctl_reg_value;
		}
	}
}

void gpio_init(const gpio_io_config_t *gpio_io_config)
{
	gpio_reg_update(gpio_io_config);
}

void gpio_query_io_level(gpio_io_config_t *gpio_io_config)
{
	gpio_io_config_t temp = {0};
	temp.gpio_id = gpio_io_config->gpio_id;
	temp.gpio_io_id = gpio_io_config->gpio_io_id;
	gpio_reg_read(&temp);
	gpio_io_config->level = temp.level;
}

void gpio_update_io_level(gpio_io_config_t *gpio_io_config)
{
	gpio_io_config_t temp = {0};
	temp.gpio_id = gpio_io_config->gpio_id;
	temp.gpio_io_id = gpio_io_config->gpio_io_id;
	gpio_reg_read(&temp);
	BSP_LOG_INFO("## before temp.level:%u, gpio_io_config->level:%u\n", temp.level, gpio_io_config->level);
	temp.level = gpio_io_config->level;
	BSP_LOG_INFO("## after temp.level:%u, gpio_io_config->level:%u\n", temp.level, gpio_io_config->level);
	gpio_reg_update(gpio_io_config);
}

#ifdef TEST
void for_test_gpio_inject(gpio_reg_t *input_gpio_reg)
{
	for (uint32_t i = 0; i < GPIO_REG_SIZE; i++)
	{
		uint32_t g_gpio_id = g_gpio_reg[i].gpio_id;
		uint32_t g_gpio_io_id = g_gpio_reg[i].gpio_io_id;
		bool is_gpio_id_match = (g_gpio_id == input_gpio_reg->gpio_id);
		bool is_gpio_io_id_match = (g_gpio_io_id == input_gpio_reg->gpio_io_id);
		if (is_gpio_id_match && is_gpio_io_id_match)
		{
			g_gpio_reg[i].mux_reg.reg_addr = input_gpio_reg->mux_reg.reg_addr;
			g_gpio_reg[i].mux_reg.reg_value = input_gpio_reg->mux_reg.reg_value;
			g_gpio_reg[i].pad_ctl_reg.reg_addr = input_gpio_reg->pad_ctl_reg.reg_addr;
			g_gpio_reg[i].pad_ctl_reg.reg_value = input_gpio_reg->pad_ctl_reg.reg_value;
			g_gpio_reg[i].gdir_reg.reg_addr = input_gpio_reg->gdir_reg.reg_addr;
			g_gpio_reg[i].gdir_reg.reg_value = input_gpio_reg->gdir_reg.reg_value;
			g_gpio_reg[i].dr_reg.reg_addr = input_gpio_reg->dr_reg.reg_addr;
			g_gpio_reg[i].dr_reg.reg_value = input_gpio_reg->dr_reg.reg_value;
		}
	}
}

void for_test_gpio_read(gpio_reg_t *input_gpio_reg)
{
	for (uint32_t i = 0; i < GPIO_REG_SIZE; i++)
	{
		uint32_t g_gpio_id = g_gpio_reg[i].gpio_id;
		uint32_t g_gpio_io_id = g_gpio_reg[i].gpio_io_id;
		bool is_gpio_id_match = (g_gpio_id == input_gpio_reg->gpio_id);
		bool is_gpio_io_id_match = (g_gpio_io_id == input_gpio_reg->gpio_io_id);
		if (is_gpio_id_match && is_gpio_io_id_match)
		{
			input_gpio_reg->mux_reg.reg_addr = g_gpio_reg[i].mux_reg.reg_addr;
			input_gpio_reg->mux_reg.reg_value = g_gpio_reg[i].mux_reg.reg_value;
			input_gpio_reg->pad_ctl_reg.reg_addr = g_gpio_reg[i].pad_ctl_reg.reg_addr;
			input_gpio_reg->pad_ctl_reg.reg_value = g_gpio_reg[i].pad_ctl_reg.reg_value;
			input_gpio_reg->gdir_reg.reg_addr = g_gpio_reg[i].gdir_reg.reg_addr;
			input_gpio_reg->gdir_reg.reg_value = g_gpio_reg[i].gdir_reg.reg_value;
			input_gpio_reg->dr_reg.reg_addr = g_gpio_reg[i].dr_reg.reg_addr;
			input_gpio_reg->dr_reg.reg_value = g_gpio_reg[i].dr_reg.reg_value;
		}
	}
}

#endif