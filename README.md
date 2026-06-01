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
├── host_test/              # host(linux target)单元测试工程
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

本模板采用「**分层 + 多级测试**」的最佳实践:把硬件无关的逻辑放进 `components/`,即可在 PC 上做秒级单元测试,无需烧录。

### 1. Host 单元测试(最快,推荐日常用)

在 PC 上把纯逻辑组件编译成本机可执行文件直接跑,不需要真板子:

```bash
cd host_test
idf.py --preview set-target linux
idf.py build
./build/host_test.elf      # 运行 Unity 测试,退出码 = 失败用例数
```

测试用例见 `host_test/main/test_app_util.c`,被测代码在 `components/app_util/`。
新增可测逻辑时:写进 `components/<your_comp>/`,在 `host_test` 里加 `TEST_CASE` 即可。

### 2. On-target 单元测试(需要外设时)

依赖具体外设(I2C/SPI/MIPI 等)的代码用 Unity 在真芯片上测,可配合
[pytest-embedded](https://docs.espressif.com/projects/pytest-embedded/) 自动化:

```bash
pip install pytest-embedded-idf pytest-embedded-serial-esp
pytest --target esp32p4    # 自动 flash + 抓串口 + 断言
```

### 3. 测试层级一览

| 层级 | 工具 | 何时用 |
|------|------|--------|
| 逻辑单测(最常跑) | host/linux target + Unity | UI 状态、数据处理、协议解析 |
| 驱动单测 | Unity on-target | 外设时序、寄存器交互 |
| 集成/回归 | pytest-embedded | 整机启动、屏幕、LVGL 渲染流程 |
| CI | esp-idf-ci-action | 每次提交自动编译 + 跑 host 测试 |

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
- 用 `espressif/esp-idf-ci-action` 编译 esp32p4 固件
- 编译并运行 `host_test` 单元测试

## License

MIT
