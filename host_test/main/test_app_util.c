#include <stdlib.h>
#include "app_util.h"
#include "unity.h"

TEST_CASE("clamp 把值限制在区间内", "[app_util]") {
    TEST_ASSERT_EQUAL_INT(5, app_util_clamp(10, 0, 5));  // 超上界 -> hi
    TEST_ASSERT_EQUAL_INT(0, app_util_clamp(-3, 0, 5));  // 超下界 -> lo
    TEST_ASSERT_EQUAL_INT(3, app_util_clamp(3, 0, 5));   // 区间内 -> 原值
}

TEST_CASE("in_range 闭区间判断", "[app_util]") {
    TEST_ASSERT_TRUE(app_util_in_range(0, 0, 5));
    TEST_ASSERT_TRUE(app_util_in_range(5, 0, 5));
    TEST_ASSERT_FALSE(app_util_in_range(6, 0, 5));
    TEST_ASSERT_FALSE(app_util_in_range(-1, 0, 5));
}

void app_main(void) {
    UNITY_BEGIN();
    unity_run_all_tests();
    int failures = UNITY_END();
    // host(linux target)下主动退出,否则 FreeRTOS 调度器会让进程挂起;
    // 退出码 = 失败用例数,方便 CI 直接判定
    exit(failures == 0 ? 0 : 1);
}
