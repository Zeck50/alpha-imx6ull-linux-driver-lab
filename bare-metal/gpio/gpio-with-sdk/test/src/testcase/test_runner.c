#include "unity_fixture.h"

static void run_all_tests(void)
{
    RUN_TEST_GROUP(GPIO);
    RUN_TEST_GROUP(LED);
    RUN_TEST_GROUP(BEEP); 
    RUN_TEST_GROUP(KEY);
}

int main(int argc, const char *argv[])
{
    return UnityMain(argc, argv, run_all_tests);
}