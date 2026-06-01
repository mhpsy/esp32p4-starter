# Host(linux target)单元测试工程 —— 在 PC 上编译运行,不需要真板子
cmake_minimum_required(VERSION 3.16)

# 复用项目根的 components/(把要测的纯逻辑组件加入搜索路径)
set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/../components")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(host_test)
