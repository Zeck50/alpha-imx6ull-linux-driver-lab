#include "test_log.h"
#include "dfx_log.h"
#include "stdio.h"

void test_log_fn(const char* str)
{
    printf("%s", str);
}

void log_init()
{
    log_register(test_log_fn);
}