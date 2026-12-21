#ifndef __DFX_LOG_H
#define __DFX_LOG_H

#include "stdio.h"
#include "common.h"

typedef void (*dfx_log_fn)(const char *str);

#define TEST_LOG_INFO(fmt, ...) test_log_info(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define TEST_LOG_ERROR(fmt, ...) test_log_error(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define BSP_LOG_INFO(fmt, ...) bsp_log_info(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define BSP_LOG_ERROR(fmt, ...) bsp_log_error(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define DRV_LOG_INFO(fmt, ...) drv_log_info(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define DRV_LOG_ERROR(fmt, ...) drv_log_error(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define USR_LOG_INFO(fmt, ...) usr_log_info(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define USR_LOG_ERROR(fmt, ...) usr_log_error(__func__, __LINE__, fmt, ##__VA_ARGS__)

void default_fn(const char *str);
void log_register(dfx_log_fn fn);
void log_v(const char *module_name, const char *log_level, const char *func_name, const int line_num, const char *fmt, va_list ap);
void log_dfx(const char *module_name, const char *level, const char *func_name, const int line_num, const char *fmt, ...);
void drv_log_info(const char *func_name, const int line_num, const char *fmt, ...);
void drv_log_error(const char *func_name, const int line_num, const char *fmt, ...);
void bsp_log_info(const char *func_name, const int line_num, const char *fmt, ...);
void bsp_log_error(const char *func_name, const int line_num, const char *fmt, ...);
void usr_log_info(const char *func_name, const int line_num, const char *fmt, ...);
void usr_log_error(const char *func_name, const int line_num, const char *fmt, ...);
void test_log_info(const char *func_name, const int line_num, const char *fmt, ...);
void test_log_error(const char *func_name, const int line_num, const char *fmt, ...);

#define CHECK_RETURN_VOID(MODULE, LEVEL, COND, fmt, ...)                \
    do                                                                  \
    {                                                                   \
        if (COND)                                                       \
        {                                                               \
            log_dfx(MODULE, LEVEL, __func__, __LINE__, fmt, ##__VA_ARGS__); \
            return;                                                     \
        }                                                               \
    } while (0)

#define CHECK_RETURN_VALUE(MODULE, LEVEL, COND, VALUE, fmt, ...)        \
    do                                                                  \
    {                                                                   \
        if (COND)                                                       \
        {                                                               \
            log_dfx(MODULE, LEVEL, __func__, __LINE__, fmt, ##__VA_ARGS__); \
            return VALUE;                                               \
        }                                                               \
    } while (0)

#define BSP_CHECK_ERROR_RETURN_VOID(COND, fmt, ...) CHECK_RETURN_VOID("BSP", "ERROR", COND, fmt, ##__VA_ARGS__)
#define DRV_CHECK_ERROR_RETURN_VOID(COND, fmt, ...) CHECK_RETURN_VOID("DRV", "ERROR", COND, fmt, ##__VA_ARGS__)
#define USR_CHECK_ERROR_RETURN_VOID(COND, fmt, ...) CHECK_RETURN_VOID("USR", "ERROR", COND, fmt, ##__VA_ARGS__)

#define BSP_CHECK_ERROR_RETURN_VALUE(COND, VALUE, fmt, ...) CHECK_RETURN_VALUE("BSP", "ERROR", COND, VALUE, fmt, ##__VA_ARGS__)
#define DRV_CHECK_ERROR_RETURN_VALUE(COND, VALUE, fmt, ...) CHECK_RETURN_VALUE("DRV", "ERROR", COND, VALUE, fmt, ##__VA_ARGS__)
#define USR_CHECK_ERROR_RETURN_VALUE(COND, VALUE, fmt, ...) CHECK_RETURN_VALUE("USR", "ERROR", COND, VALUE, fmt, ##__VA_ARGS__)

#define BSP_CHECK_RET_RETURN_FAILED(RET, fmt, ...) BSP_CHECK_ERROR_RETURN_VALUE((RET != RESULT_SUCCESS), RESULT_FAILED, fmt, ##__VA_ARGS__)
#define DRV_CHECK_RET_RETURN_FAILED(RET, fmt, ...) DRV_CHECK_ERROR_RETURN_VALUE((RET != RESULT_SUCCESS), RESULT_FAILED, fmt, ##__VA_ARGS__)
#define USR_CHECK_RET_RETURN_FAILED(RET, fmt, ...) USR_CHECK_ERROR_RETURN_VALUE((RET != RESULT_SUCCESS), RESULT_FAILED, fmt, ##__VA_ARGS__)

#define BSP_CHECK_NULL_RETURN_FAILED(VALUE, fmt, ...) BSP_CHECK_ERROR_RETURN_VALUE((VALUE == NULL), RESULT_FAILED, fmt, ##__VA_ARGS__)
#define DRV_CHECK_NULL_RETURN_FAILED(VALUE, fmt, ...) DRV_CHECK_ERROR_RETURN_VALUE((VALUE == NULL), RESULT_FAILED, fmt, ##__VA_ARGS__)
#define USR_CHECK_NULL_RETURN_FAILED(VALUE, fmt, ...) USR_CHECK_ERROR_RETURN_VALUE((VALUE == NULL), RESULT_FAILED, fmt, ##__VA_ARGS__)

#endif