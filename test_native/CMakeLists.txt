# 原生单元测试 —— 只依赖 gcc/cmake,不依赖 ESP-IDF / FreeRTOS。
# 用于测试 components/ 里的「硬件无关纯逻辑」,任何环境都能秒跑。
#
#   cmake -B build
#   cmake --build build
#   ctest --test-dir build --output-on-failure   # 或直接 ./build/test_native
#
cmake_minimum_required(VERSION 3.16)
project(test_native C)

set(CMAKE_C_STANDARD 11)
add_compile_options(-Wall -Wextra)

set(UNITY_DIR   ${CMAKE_CURRENT_LIST_DIR}/third_party/unity)
set(COMPONENTS  ${CMAKE_CURRENT_LIST_DIR}/../components)

add_executable(test_native
  test_app_util.c
  ${UNITY_DIR}/unity.c
  # ↓ 被测的纯逻辑源文件,新增组件时在这里追加
  ${COMPONENTS}/app_util/app_util.c
)

target_include_directories(test_native PRIVATE
  ${UNITY_DIR}
  ${COMPONENTS}/app_util/include
)

enable_testing()
add_test(NAME unit COMMAND test_native)
