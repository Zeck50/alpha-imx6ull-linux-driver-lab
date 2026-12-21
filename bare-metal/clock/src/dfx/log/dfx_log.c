#include "dfx_log.h"
#ifdef TEST
#include "stdarg.h"
#include "stdio.h"
#else
#include "vsprintf.h"
#endif
static dfx_log_fn g_fn = default_fn;

void default_fn(const char *str)
{
    printf("%s", str);
}

void log_register(dfx_log_fn fn)
{
    g_fn = fn;
}

void log_v(const char *module_name, const char *log_level, const char *func_name, const int line_num, const char *fmt, va_list ap)
{
    char buf[256];
    int off = snprintf(buf, sizeof(buf), "[%s][%s][%s:%d]", module_name, log_level, func_name, line_num);
    if (off < 0)
    {
        return;
    }

    size_t len = (size_t)off;
    if (len >= sizeof(buf) - 1)
    {
        len = sizeof(buf) - 2;
    }

    int written = vsnprintf(buf + len, sizeof(buf) - len - 1, fmt, ap);
    if (written < 0)
    {
        return;
    }
    if ((size_t)written > sizeof(buf) - len - 2)
    {
        len = sizeof(buf) - 2;
    }
    else
    {
        len += (size_t)written;
    }

    if (len == 0 || (buf[len - 1] != '\n'))
    {
        buf[len++] = '\r';
        buf[len++] = '\n';
    }
    buf[len] = '\0';
    g_fn(buf);
}

void log_dfx(const char* module_name, const char* level, const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v(module_name, level, func_name, line_num, fmt, ap);
    va_end(ap);
}

void drv_log_info(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("DRIVER", "INFO", func_name, line_num, fmt, ap);
    va_end(ap);
}

void drv_log_error(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("DRIVER", "ERROR", func_name, line_num, fmt, ap);
    va_end(ap);
}

void bsp_log_info(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("BSP", "INFO", func_name, line_num, fmt, ap);
    va_end(ap);
}

void bsp_log_error(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("BSP", "ERROR", func_name, line_num, fmt, ap);
    va_end(ap);
}

void usr_log_info(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("APP", "INFO", func_name, line_num, fmt, ap);
    va_end(ap);
}

void usr_log_error(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("APP", "ERROR", func_name, line_num, fmt, ap);
    va_end(ap);
}

void test_log_info(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("TEST", "INFO", func_name, line_num, fmt, ap);
    va_end(ap);
}

void test_log_error(const char *func_name, const int line_num, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    log_v("TEST", "ERROR", func_name, line_num, fmt, ap);
    va_end(ap);
}