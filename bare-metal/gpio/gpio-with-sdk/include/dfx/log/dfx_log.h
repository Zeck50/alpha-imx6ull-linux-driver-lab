#ifndef __DFX_LOG_H
#define __DFX_LOG_H

#include "stdarg.h"

typedef void (*dfx_log_fn)(const char* str);

#define TEST_LOG_INFO(fmt, ...)  test_log_info(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define TEST_LOG_ERROR(fmt, ...)  test_log_error(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define BSP_LOG_INFO(fmt, ...)  bsp_log_info(__func__, __LINE__, fmt, ##__VA_ARGS__)
#define BSP_LOG_ERROR(fmt, ...)  bsp_log_error(__func__, __LINE__, fmt, ##__VA_ARGS__)

void default_fn(const char* str);
void log_register(dfx_log_fn  fn);
void log_v(const char* module_name, const char* log_level, const char* func_name, const int line_num, const char *fmt, va_list ap);
void drv_log_info(const char* func_name, const int line_num, const char *fmt, ...);
void drv_log_error(const char* func_name, const int line_num, const char *fmt, ...);
void bsp_log_info(const char* func_name, const int line_num, const char *fmt, ...);
void bsp_log_error(const char* func_name, const int line_num, const char *fmt, ...);
void app_log_info(const char* func_name, const int line_num, const char *fmt, ...);
void app_log_error(const char* func_name, const int line_num, const char *fmt, ...);
void test_log_info(const char* func_name, const int line_num, const char *fmt, ...);
void test_log_error(const char* func_name, const int line_num, const char *fmt, ...);

#endif