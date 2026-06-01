#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 纯逻辑工具函数示例 —— 不依赖任何硬件 / ESP-IDF 外设,
 * 因此既能编进固件,也能在 PC(host/linux target)上做单元测试。
 * 把业务逻辑放到这类组件里,是实现快速 TDD 的关键。
 */

/** 将 value 限制在 [lo, hi] 区间内 */
int app_util_clamp(int value, int lo, int hi);

/** 判断 value 是否在 [lo, hi] 闭区间内 */
bool app_util_in_range(int value, int lo, int hi);

#ifdef __cplusplus
}
#endif
