# esp32p4-starter

一个 **ESP32-P4** 的 ESP-IDF 起步模板,开箱即用,集成了组件分层、单元测试骨架、代码风格、编辑器配置与 CI。面向后续做 MIPI-DSI + LVGL 的项目打底。

- **目标芯片**:ESP32-P4
- **ESP-IDF**:v5.5.2
- **Flash**:32MB(自定义分区表:双 OTA + 16MB assets)
- **PSRAM**:已启用(LVGL framebuffer 需要)

## 目录结构

```
.
├── CMakeLists.txt          # 顶层工程
├── sdkconfig.defaults      # 默认配置(会提交;sdkconfig 本身被 gitignore)
├── partitions.csv          # 32MB 自定义分区表
├── main/                   # 应用入口
│   ├── main.cc             # app_main(C++,extern "C")
│   ├── idf_component.yml   # 组件管理器依赖清单(lvgl 等在此声明)
│   └── CMakeLists.txt
├── components/             # 业务/驱动组件(从 main 拆分,便于复用与 host 测试)
│   └── app_util/           # 纯逻辑示例组件(无硬件依赖 -> 可在 PC 上测)
├── test_native/            # 原生单元测试(gcc/cmake,零 IDF 依赖,推荐日常用)
├── host_test/              # host(linux target)测试,用于依赖 IDF/FreeRTOS 的代码
├── .github/workflows/      # CI:编译固件 + 跑 host 测试
├── .clang-format           # 代码风格(Google 基底,4 空格,100 列)
├── .clangd                 # clangd 代码提示配置
├── .editorconfig           # 跨编辑器统一缩进/换行
├── .pre-commit-config.yaml # 提交前自动格式化/检查
└── .vscode/                # clangd 提示 + OpenOCD 调试配置
```

## 快速开始

```bash
get_idf                    # 加载 ESP-IDF 环境(alias: . $IDF_PATH/export.sh)
idf.py set-target esp32p4  # 首次设置目标(已有 sdkconfig.defaults 会自动套用配置)
idf.py build               # 编译
idf.py -p <PORT> flash monitor   # 烧录 + 串口监视
```

> 串口建议用稳定路径:`/dev/serial/by-id/...`(不随插拔顺序变)。

## 测试

本模板采用「**分层 + 多级测试**」的最佳实践:把硬件无关的逻辑放进 `components/`,即可在 PC 上做秒级单元测试,无需烧录。提供**两套** host 测试,按代码是否依赖 ESP-IDF/FreeRTOS 选择。

### 1. 原生测试 `test_native/`(✅ 推荐日常用,最稳)

只依赖 `gcc`/`cmake`,**不碰 ESP-IDF / FreeRTOS**,任何环境都能秒跑(Unity 已 vendored 进 `test_native/third_party/`)。适合 `components/` 里的纯逻辑:

```bash
cd test_native
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure   # 或直接 ./build/test_native
```

新增可测逻辑:把源文件加进 `test_native/CMakeLists.txt` 的 `add_executable`,在 `test_app_util.c` 里加 `RUN_TEST(...)`。

> 为什么不用下面的 host_test 做日常?ESP-IDF 的 linux target 会拉入用 POSIX 信号做调度的
> FreeRTOS 模拟器,在受限/沙箱环境里运行 elf 容易被信号干扰。纯逻辑用原生测试更省心。

### 2. host_test/(ESP-IDF linux target,需要 IDF/FreeRTOS API 时)

当被测代码用到 ESP-IDF 的 API(日志、NVS mock、FreeRTOS 等)时,用 IDF 的 linux target:

```bash
cd host_test
idf.py --preview set-target linux
idf.py build
./build/host_test.elf      # 真机/CI 上正常;受限沙箱里可能被信号拦截
```

### 3. On-target 单元测试(需要外设时)

依赖具体外设(I2C/SPI/MIPI 等)的代码用 Unity 在真芯片上测,可配合
[pytest-embedded](https://docs.espressif.com/projects/pytest-embedded/) 自动化:

```bash
pip install pytest-embedded-idf pytest-embedded-serial-esp
pytest --target esp32p4    # 自动 flash + 抓串口 + 断言
```

### 3. 测试层级一览

| 层级 | 工具 | 何时用 |
|------|------|--------|
| 纯逻辑单测(最常跑) | `test_native/`:gcc + Unity | UI 状态、数据处理、协议解析(无 IDF 依赖) |
| IDF 逻辑单测 | `host_test/`:linux target + Unity | 用到 IDF/FreeRTOS API 的逻辑 |
| 驱动单测 | Unity on-target | 外设时序、寄存器交互 |
| 集成/回归 | pytest-embedded | 整机启动、屏幕、LVGL 渲染流程 |
| CI | esp-idf-ci-action | 每次提交自动编译固件 + 跑原生测试 |

## 代码提示(clangd)

代码提示用 **clangd**(非微软 C/C++ 引擎,已在 `.vscode/settings.json` 关闭后者):

1. 装 VSCode 扩展 `llvm-vs-code-extensions.vscode-clangd`
2. `idf.py reconfigure` 生成 `build/compile_commands.json`
3. 重载窗口,等待后台索引完成

新增源文件/改 CMakeLists/加组件后,跑一次 `idf.py reconfigure` 刷新数据库。
保存时会按 `.clang-format` 自动格式化。

## 代码风格 / pre-commit

```bash
pip install pre-commit
pre-commit install              # 安装 git 钩子
pre-commit run --all-files      # 手动全量检查
```

## CI

`.github/workflows/build.yml` 在每次 push / PR 时:
- 编译 esp32p4 固件(`espressif/esp-idf-ci-action`)
- 跑 `test_native` 原生单元测试(`ctest`,最可靠)
- 编译 `host_test`(linux target,验证可构建)

## License

MIT
