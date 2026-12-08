#ifndef __COMMON_H
#define __COMMON_H

#include <stdint.h>

#define     __I     volatile
#define     __O     volatile
#define     __IO    volatile

#define BIT_GET_VAR(VAR, BIT) ((VAR >> BIT) & 0x1U)
#define BIT_SET_VAR(VAR, BIT) (VAR |= (0x1U << BIT))
#define BIT_CLR_VAR(VAR, BIT) (VAR &= ~(0x1U << BIT))
#define BIT_TOGGLE_VAR(VAR, BIT) (VAR ^= (0x1U << BIT))

#define BIT_GET_REG32(ADDR, BIT) BIT_GET_VAR((*((volatile uint32_t *)ADDR)), BIT)
#define BIT_SET_REG32(ADDR, BIT) BIT_SET_VAR((*((volatile uint32_t *)ADDR)), BIT)
#define BIT_CLR_REG32(ADDR, BIT) BIT_CLR_VAR((*((volatile uint32_t *)ADDR)), BIT)
#define BIT_TOGGLE_REG32(ADDR, BIT) BIT_TOGGLE_VAR((*((volatile uint32_t *)ADDR)), BIT)

#define WRITE_REG32(ADDR, VALUE) ((*(volatile uint32_t *)ADDR) = VALUE)
#define READ_REG32(ADDR) ((uint32_t)((*(volatile uint32_t *)ADDR)))
#define READ_REG32_BIT(ADDR, BIT) ((uint32_t)(((*((volatile uint32_t *)ADDR)) >> BIT) & 0x1U))

#endif
