#include "fsl_iomuxc.h"
#include "gpio.h"
#include "dfx_log.h"

static gpio_reg_t g_gpio_reg[GPIO_REG_SIZE] = {
	{
		.gpio_id = GPIO1_ID,
		.gpio_io_id = IO3_ID,
		.mux_reg_addr = GPIO1_IO03_MUX_ADDR,
		.pad_ctl_reg_addr = GPIO1_IO03_PAD_ADDR,
		.gdir_reg_addr = GPIO1_GDIR_ADDR,
		.dr_reg_addr = GPIO1_DR_ADDR,
	},
	{
		.gpio_id = GPIO1_ID,
		.gpio_io_id = IO18_ID,
		.mux_reg_addr = GPIO1_IO18_MUX_ADDR,
		.pad_ctl_reg_addr = GPIO1_IO18_PAD_ADDR,
		.gdir_reg_addr = GPIO1_GDIR_ADDR,
		.dr_reg_addr = GPIO1_DR_ADDR,
	},
	{
		.gpio_id = GPIO5_ID,
		.gpio_io_id = IO1_ID,
		.mux_reg_addr = GPIO5_IO01_MUX_ADDR,
		.pad_ctl_reg_addr = GPIO5_IO01_PAD_ADDR,
		.gdir_reg_addr = GPIO5_GDIR_ADDR,
		.dr_reg_addr = GPIO5_DR_ADDR,
	},
};

int gpio_init(const gpio_io_config_t *gpio_io_config_ptr)
{
	int ret = RESULT_SUCCESS;
	BSP_CHECK_NULL_RETURN_FAILED(gpio_io_config_ptr, "Invalid input config pointer!");
	ret = gpio_reg_group_update(gpio_io_config_ptr);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO init failed!");
	return ret;
}

static int is_gpio_config_valid(const gpio_io_config_t *gpio_io_config_ptr)
{
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr == NULL, RESULT_FAILED, "Invalid input gpio config!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_id >= GPIO_ID_END, RESULT_FAILED, "Invalid input gpio id!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_id >= IO_ID_END, RESULT_FAILED, "Invalid input gpio io id!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->direction >= DIRECTION_END, RESULT_FAILED, "Invalid input gpio io direction!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->level >= LEVEL_STATUS_END, RESULT_FAILED, "Invalid input gpio io level!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.sre >= SRE_END, RESULT_FAILED, "Invalid input gpio io sre!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.dse >= DSE_END, RESULT_FAILED, "Invalid input gpio io dse!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.speed >= SPEED_END, RESULT_FAILED, "Invalid input gpio io speed!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.ode >= ODE_END, RESULT_FAILED, "Invalid input gpio io ode!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.pke >= PKE_END, RESULT_FAILED, "Invalid input gpio io pke!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.pue >= PUE_END, RESULT_FAILED, "Invalid input gpio io pue!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.pus >= PUS_END, RESULT_FAILED, "Invalid input gpio io pus!");
	BSP_CHECK_ERROR_RETURN_VALUE(gpio_io_config_ptr->gpio_io_pad_config_u.hys >= HYS_STATUS_END, RESULT_FAILED, "Invalid input gpio io hys!");
	return RESULT_SUCCESS;
}

static int gpio_reg_group_find(const uint32_t input_gpio_id, const uint32_t input_gpio_io_id, gpio_reg_t *gpio_reg_group_ptr)
{
	uint32_t i = 0;
	for (; i < GPIO_REG_SIZE; i++)
	{
		uint32_t gpio_id = g_gpio_reg[i].gpio_id;
		uint32_t gpio_io_id = g_gpio_reg[i].gpio_io_id;
		if (gpio_id == input_gpio_id && gpio_io_id == input_gpio_io_id)
		{
			(*gpio_reg_group_ptr) = g_gpio_reg[i];
			return RESULT_SUCCESS;
		}
	}
	return RESULT_FAILED;
}

int gpio_reg_group_update(const gpio_io_config_t *gpio_io_config_ptr)
{
	int ret = RESULT_SUCCESS;
	BSP_CHECK_ERROR_RETURN_VALUE((!is_gpio_config_valid(gpio_io_config_ptr)), RESULT_FAILED, "Invalid input gpio config pointer!");

	uint32_t input_gpio_id = gpio_io_config_ptr->gpio_id;
	uint32_t input_gpio_io_id = gpio_io_config_ptr->gpio_io_id;
	uint32_t input_io_level = gpio_io_config_ptr->level;
	uint32_t input_io_dir = gpio_io_config_ptr->direction;

	gpio_reg_t gpio_reg_group = {0};
	ret = gpio_reg_group_find(input_gpio_id, input_gpio_io_id, &gpio_reg_group);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO reg doesn't exist!");

	UPDATE_REG32_NOT_EQUAL(gpio_reg_group.mux_reg_addr, MUX_MODE_GPIO);
	UPDATE_REG32_NOT_EQUAL(gpio_reg_group.pad_ctl_reg_addr, gpio_io_config_ptr->gpio_io_pad_config_u.value);

	BIT_UPDATE_REG32_BY_COND(gpio_reg_group.dr_reg_addr, input_gpio_io_id, input_io_level == LEVEL_HIGH);
	BIT_UPDATE_REG32_BY_COND(gpio_reg_group.gdir_reg_addr, input_gpio_io_id, input_io_dir == DIRECTION_OUT);

	return ret;
}

int gpio_reg_group_read(const uint32_t gpio_id, const uint32_t gpio_io_id, gpio_io_config_t *gpio_io_config_ptr)
{
	int ret = RESULT_SUCCESS;
	BSP_CHECK_NULL_RETURN_FAILED(gpio_io_config_ptr, "Invalid input config pointer!");
	gpio_reg_t gpio_reg_group = {0};
	ret = gpio_reg_group_find(gpio_id, gpio_io_id, &gpio_reg_group);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO reg doesn't exist!");
	gpio_io_config_ptr->gpio_id = gpio_id;
	gpio_io_config_ptr->gpio_io_id = gpio_io_id;
	gpio_io_config_ptr->direction = BIT_GET_VAR(READ_REG32(gpio_reg_group.gdir_reg_addr), gpio_io_id);
	gpio_io_config_ptr->level = BIT_GET_VAR(READ_REG32(gpio_reg_group.dr_reg_addr), gpio_io_id);
	gpio_io_config_ptr->gpio_io_pad_config_u.value = READ_REG32(gpio_reg_group.pad_ctl_reg_addr);
	return ret;
}

int gpio_io_level_query(const uint32_t gpio_id, const uint32_t gpio_io_id, uint32_t *level_ptr)
{
	int ret = RESULT_SUCCESS;
	BSP_CHECK_NULL_RETURN_FAILED(level_ptr, "Invalid input level pointer!");
	gpio_io_config_t temp = {0};
	ret = gpio_reg_group_read(gpio_id, gpio_io_id, &temp);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO:%u, IO:%u, read failed!", gpio_id, gpio_io_id);
	(*level_ptr) = temp.level;
	return ret;
}

int gpio_io_level_update(const uint32_t gpio_id, const uint32_t gpio_io_id, const uint32_t level)
{
	int ret = RESULT_SUCCESS;
	gpio_io_config_t temp = {0};
	ret = gpio_reg_group_read(gpio_id, gpio_io_id, &temp);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO:%u, IO:%u, read failed!", gpio_id, gpio_io_id);
	temp.level = level;
	ret = gpio_reg_group_update(&temp);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO:%u, IO:%u, update failed!", gpio_id, gpio_io_id);
	return ret;
}

#ifdef TEST
static int for_test_gpio_reg_group_find_ptr(uint32_t input_gpio_id, uint32_t input_gpio_io_id, gpio_reg_t **input_gpio_reg_ptr)
{
	int ret = RESULT_SUCCESS;
	uint32_t i = 0;
	for (; i < GPIO_REG_SIZE; i++)
	{
		uint32_t gpio_id = g_gpio_reg[i].gpio_id;
		uint32_t gpio_io_id = g_gpio_reg[i].gpio_io_id;
		if (gpio_id == input_gpio_id && gpio_io_id == input_gpio_io_id)
		{
			*input_gpio_reg_ptr = &g_gpio_reg[i];
			return ret;
		}
	}
	return ret;
}

int for_test_gpio_inject(gpio_reg_t *input_gpio_reg_ptr)
{
	int ret = RESULT_SUCCESS;
	BSP_CHECK_NULL_RETURN_FAILED(input_gpio_reg_ptr, "Invalid input config pointer!");
	gpio_reg_t *gpio_reg_group;
	ret = for_test_gpio_reg_group_find_ptr(input_gpio_reg_ptr->gpio_id, input_gpio_reg_ptr->gpio_io_id, &gpio_reg_group);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO reg doesn't exist!");

	gpio_reg_group->mux_reg_addr = input_gpio_reg_ptr->mux_reg_addr;
	gpio_reg_group->pad_ctl_reg_addr = input_gpio_reg_ptr->pad_ctl_reg_addr;
	gpio_reg_group->gdir_reg_addr = input_gpio_reg_ptr->gdir_reg_addr;
	gpio_reg_group->dr_reg_addr = input_gpio_reg_ptr->dr_reg_addr;

	return ret;
}

int for_test_gpio_read(gpio_reg_t *input_gpio_reg)
{
	int ret = RESULT_SUCCESS;
	BSP_CHECK_NULL_RETURN_FAILED(input_gpio_reg, "Invalid input config pointer!");
	gpio_reg_t *gpio_reg_group;
	ret = for_test_gpio_reg_group_find_ptr(input_gpio_reg->gpio_id, input_gpio_reg->gpio_io_id, &gpio_reg_group);
	BSP_CHECK_RET_RETURN_FAILED(ret, "GPIO reg doesn't exist!");

	input_gpio_reg->mux_reg_addr = gpio_reg_group->mux_reg_addr;
	input_gpio_reg->pad_ctl_reg_addr = gpio_reg_group->pad_ctl_reg_addr;
	input_gpio_reg->gdir_reg_addr = gpio_reg_group->gdir_reg_addr;
	input_gpio_reg->dr_reg_addr = gpio_reg_group->dr_reg_addr;

	return ret;
}

#endif