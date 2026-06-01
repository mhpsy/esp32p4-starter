# CLAUDE.md

本文件为 Claude Code 在此仓库工作时提供指引。

## 项目概览

ESP32-P4 的 ESP-IDF 起步模板(ESP-IDF v5.5.2)。目标是为后续 MIPI-DSI + LVGL 项目打底:
组件分层、host/on-target 测试骨架、clangd 提示、统一代码风格、CI。

## 环境

- 加载工具链:`get_idf`(= `. $IDF_PATH/export.sh`),`IDF_PATH=/home/mhpsy/esp/v5.5.2/esp-idf`。**任何 `idf.py` 命令前都要先 `get_idf`**。
- 目标芯片固定为 `esp32p4`,配置见 `sdkconfig.defaults`(`sdkconfig` 是生成物,已 gitignore,不要提交、不要手改)。

## 常用命令

```bash
get_idf
idf.py build                     # 编译固件
idf.py -p <PORT> flash monitor   # 烧录 + 串口
idf.py reconfigure               # 改了 CMakeLists/加组件后刷新 compile_commands.json

# 原生单元测试(推荐:gcc/cmake,零 IDF 依赖,任何环境秒跑)
cd test_native && cmake -B build && cmake --build build && ctest --test-dir build --output-on-failure

# host 测试(仅当被测代码依赖 IDF/FreeRTOS API 时)
cd host_test && idf.py --preview set-target linux && idf.py build && ./build/host_test.elf
```

## 架构约定

- **逻辑与硬件解耦**:业务/算法等硬件无关代码放进 `components/<name>/`(纯 C/C++,不碰寄存器),这样能在 host 上做单元测试。`components/app_util/` 是范例。
- **main 只做编排**:`main/main.cc` 里 `app_main` 负责初始化和调用各组件,尽量不写复杂逻辑。
- **组件依赖**:在组件的 `CMakeLists.txt` 用 `REQUIRES`/`PRIV_REQUIRES` 声明;第三方依赖(lvgl 等)写进 `main/idf_component.yml`。

## 测试要求

- **纯逻辑(默认)**:测试写进 `test_native/`(在 `CMakeLists.txt` 的 `add_executable` 追加源文件,`test_app_util.c` 里加 `RUN_TEST`)。这是首选——零 IDF 依赖、任何环境都能跑。
- **依赖 IDF/FreeRTOS API 的逻辑**:用 `host_test/`(IDF linux target),在 `host_test/main/` 加 `TEST_CASE`。注意 linux target 的 FreeRTOS 用信号调度,受限沙箱里运行 elf 可能失败——这是环境问题,优先用 `test_native`。
- 改完逻辑后本地至少跑一次 `test_native`(见上)确认通过。
- 依赖外设的代码用 on-target 测试(Unity + pytest-embedded),不要硬塞进 host 测试。

## 代码风格

- 提交的 C/C++ 必须符合根目录 `.clang-format`(Google 基底,4 空格缩进,100 列,指针左对齐)。编辑器保存时会自动格式化;CI/pre-commit 会校验。
- 遵守 `.editorconfig`(LF 换行、去尾空格、文件末尾留空行)。

## 验证清单(改完代码后)

1. `get_idf && idf.py build` 固件编译通过
2. 涉及 `components/` 逻辑时,`host_test` 通过
3. 代码已按 `.clang-format` 格式化

## 注意

- 不要提交 `build/`、`sdkconfig`、`managed_components/`、`dependencies.lock`(已在 `.gitignore`)。
- 代码提示用 **clangd**,不是微软 C/C++ 引擎(`.vscode/settings.json` 已禁用后者)。
