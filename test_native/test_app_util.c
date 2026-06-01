#include "app_util.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

static void test_clamp(void) {
    TEST_ASSERT_EQUAL_INT(5, app_util_clamp(10, 0, 5));  // 超上界 -> hi
    TEST_ASSERT_EQUAL_INT(0, app_util_clamp(-3, 0, 5));  // 超下界 -> lo
    TEST_ASSERT_EQUAL_INT(3, app_util_clamp(3, 0, 5));   // 区间内 -> 原值
}

static void test_in_range(void) {
    TEST_ASSERT_TRUE(app_util_in_range(0, 0, 5));
    TEST_ASSERT_TRUE(app_util_in_range(5, 0, 5));
    TEST_ASSERT_FALSE(app_util_in_range(6, 0, 5));
    TEST_ASSERT_FALSE(app_util_in_range(-1, 0, 5));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_clamp);
    RUN_TEST(test_in_range);
    return UNITY_END();  // 返回失败用例数,CI 直接据此判定
}
