<div align="center">

# Version Help Widget

**一个单头文件、纯参数传入的 Qt 版本说明弹窗**

![Header-only](https://img.shields.io/badge/header--only-1%20file-2f81f7?style=flat-square)
![Qt](https://img.shields.io/badge/Qt-5%20%7C%206-41CD52?style=flat-square)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square)
[![License](https://img.shields.io/badge/license-MIT-2ea44f?style=flat-square)](LICENSE)

简体中文 · [English](README.en.md)

[效果预览](#效果预览) · [30 秒上手](#30-秒上手) · [CMake 接入](#作为-cmake-依赖使用) · [设计文章](docs/article.md) · [FAQ](#faq)

</div>

![Version Help Widget 预览：主界面的“版本帮助”按钮与点击后的改动历史弹窗](docs/preview.png)

> **约 150 行，1 个头文件，0 个 `.cpp`，0 个 moc，0 个 `.qrc`，0 次文件 I/O。**
> 把版本号和改动历史作为普通 `QString` 参数传进去，点击“版本帮助”，就能得到一个排版清爽的版本说明弹窗。

## 为什么需要它

版本说明是一件很小、但很容易被敷衍的事。

README 里的 Changelog 没人翻；直接 `QMessageBox::information()` 展示，是一团没有层级的文字；运行时读 `version.h`，又要处理路径、权限、编码，以及“发布时忘了带文件”的意外。

Version Help Widget 的选择很克制：**不读文件，不做运行时发现，把版本信息当作参数值**。调用方只需要准备两段文字，组件负责把它们排成有标题、有分点、有秩序的弹窗。

它适合：桌面工具的“关于 / 更新记录”、内部工具的版本帮助按钮、以及在 Qt 项目里想认真展示 Changelog 的人。

## 特性

- 🧩 **单头文件**：只有一个 `version_help_widget.h`，所有实现 `inline`；无需 `.cpp`、moc 或 `.qrc`。
- 🧼 **零文件 I/O**：`version` 和 `historyText` 都是 `QString` 参数，没有路径与权限问题，发布目录无需附带版本文件。
- 🖍 **排版友好**：支持 `##` 标题、无序 / 有序列表、普通段落；行首 `//` 注释前缀会自动去除。
- 🛡 **安全渲染**：所有文本经过 `toHtmlEscaped()`，不会被当作 HTML 执行。
- 🪶 **轻量**：原生 Qt Widgets，除 Qt Widgets 外没有第三方依赖。
- 📦 **现代 CMake**：header-only 的 `INTERFACE` 目标 `version_help::widget`，支持 `add_subdirectory`、`FetchContent`，以及 `install` 后的 `find_package`。
- 🔁 **Qt 5 / Qt 6 自动检测**，要求 C++17。
- ✅ **自带质量保障**：Qt Test 单元测试 + GitHub Actions（Linux Qt5/Qt6、Windows MSVC Qt6）。

## 效果预览

上图左侧是 Demo 主界面，右侧是点击“版本帮助”后的弹窗：顶部显示应用名和版本号，正文显示分层级、分点的改动历史。

预览图由同一套样式在 Qt 中渲染。弹窗的深色主题、间距与配色都写在唯一那个头文件里，随时可以按你的应用风格修改。

## 30 秒上手

只需要三步：**复制头文件 → 准备两段文字 → 显示弹窗**。

```cpp
#include "version_help_widget.h"

// 1) 版本号与改动历史都是普通 QString 参数
const QString version = QStringLiteral("2.2.14-v1.2");
const QString history = QStringLiteral(
    "## 2.2.14-v1.2 2026-12-24\n"
    "- 编辑器顶部“保存”按钮旁新增“?”版本帮助按钮。\n"
    "- 版本信息改为通过调用参数传入，不再读取任何文件。\n"
    "\n"
    "## 2.2.14-v1.1\n"
    "- 部署工具基础版本。\n");

// 2) 在按钮的点击回调里显示
connect(helpButton, &QPushButton::clicked, this, [this]() {
    version_help::VersionHelpDialog dialog(
        version, history, QStringLiteral("我的工具"), this);
    dialog.exec();
});
```

不需要 `Q_OBJECT`，不需要 `AUTOMOC`，不需要 `.qrc`，也不需要把 `version.h` 放到发布目录里。

### 直接复制的构建要求（CMake）

```cmake
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

target_link_libraries(my_app PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_compile_features(my_app PRIVATE cxx_std_17)

# 本项目源码为 UTF-8（无 BOM）；MSVC 需要 /utf-8 才能正确处理中文字符串。
if(MSVC)
  target_compile_options(my_app PRIVATE /utf-8)
endif()
```

> 如果用 `version_help::widget` CMake 目标接入，它会自动带上 Qt Widgets、C++17 与 MSVC 的 `/utf-8`，无需手写这些设置。

## 改动历史怎么写

`historyText` 就是一个普通的多行字符串，规则非常小：

| 写法 | 显示效果 |
| --- | --- |
| `## 版本号 日期` | 绿色加粗的版本标题 |
| `- 内容`、`* 内容`、`+ 内容`、`• 内容` | 缩进的无序圆点条目 |
| `1. 内容`、`2. 内容`、`1、内容`、`1) 内容` | 缩进的有序条目 |
| 其他非空行 | 原样逐行显示，可自由补充说明 |
| 空行 | 忽略，用于分隔段落 |

补充说明：

- 每行行首的 `//`（一个或多个 `/`）会被自动去掉，因此也可以直接粘贴带 `//` 注释的旧式 `version.h` 文本。
- 不再需要 `改动历史 BEGIN` / `改动历史 END` 标记，也不需要 `#define` 版本宏。
- 所有动态文本都会被 HTML 转义，可以放心显示包含 `<`、`&` 等字符的说明。

## 参数与 API

```cpp
namespace version_help {

class VersionHelpDialog : public QDialog {
public:
    VersionHelpDialog(const QString& version,
                      const QString& historyText,
                      const QString& applicationName = QString(),
                      QWidget* parent = nullptr);
};

}
```

| 参数 | 说明 |
| --- | --- |
| `version` | 版本号，显示在窗口标题和弹窗顶部标题中；为空时显示“未标注”。 |
| `historyText` | 多行改动历史正文。按 `\n` 拆行后渲染，书写规则见上一节。 |
| `applicationName` | 可选。应用名称，用于窗口标题和弹窗顶部标题；为空时使用“版本说明”。 |
| `parent` | 可选。父窗口指针。 |

构造后调用 `exec()`（模态）或 `show()`（非模态）即可。

同一命名空间还提供三个纯函数，方便你只要渲染结果、不要弹窗：

| 函数 | 说明 |
| --- | --- |
| `QString renderHistoryHtml(const QStringList& historyLines)` | 把改动历史行列表渲染成 HTML |
| `QString renderHistoryHtml(const QString& historyText)` | 把一段多行文本按 `\n` 拆行后渲染成 HTML |
| `QString stripCommentPrefix(const QString& line)` | 去掉行首的 `//` 注释符 |

版本号、改动历史可以来自 `QStringLiteral(...)`、你自己代码里的常量、配置文件加载后的 `QString`，甚至服务端返回的数据——**组件只接收 `QString` 参数，不关心来源**。

## 作为 CMake 依赖使用

组件导出的是 **INTERFACE（header-only）目标** `version_help::widget`：不编译库文件，也不需要 `AUTOMOC` / `AUTORCC`；链接它会自动带上 include 目录、C++17、Qt Widgets，以及 MSVC 下的 `/utf-8` 选项。

### 方式 A：`add_subdirectory` / `FetchContent`

把 `version_help_widget` 目录放到主工程里（例如 `third_party/version_help_widget`）：

```cmake
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_subdirectory(third_party/version_help_widget)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE version_help::widget)
```

如果父工程已经找到 `Qt6::Widgets` 或 `Qt5::Widgets`，组件会直接复用，不会混用 Qt 大版本。

作为子目录接入时，Demo 和测试默认不构建（`VERSION_HELP_BUILD_DEMO`、`VERSION_HELP_BUILD_TESTS` 默认 `OFF`；顶层构建时默认 `ON`，可显式传 `-DVERSION_HELP_BUILD_DEMO=ON` / `-DVERSION_HELP_BUILD_TESTS=ON`）。

也可以用 `FetchContent_MakeAvailable`（需要 CMake ≥ 3.14）：

```cmake
include(FetchContent)
FetchContent_Declare(version_help_widget
  GIT_REPOSITORY https://github.com/dryQAQ/version-help-widget.git
  GIT_TAG        v2.1.0)
FetchContent_MakeAvailable(version_help_widget)

target_link_libraries(my_app PRIVATE version_help::widget)
```

> 使用自己的 fork 时，请将 `GIT_REPOSITORY` 改为对应的仓库地址。

### 方式 B：安装后 `find_package`

在组件目录中用顶层方式构建并安装：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cmake --install build --config Release --prefix <install-prefix>
```

安装后目录大致为（没有库二进制文件，只有一个头文件）：

```text
<install-prefix>/
├── include/version_help_widget/
│   └── version_help_widget.h
└── lib/cmake/version_help_widget/
    ├── version_help_widgetConfig.cmake
    ├── version_help_widgetConfigVersion.cmake
    └── version_help_widgetTargets.cmake
```

使用方 CMakeLists：

```cmake
find_package(version_help_widget CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE version_help::widget)
```

`find_package` 需要能找到安装前缀：把它加入 `CMAKE_PREFIX_PATH`，或 configure 时传 `-DCMAKE_PREFIX_PATH=<install-prefix>`。安装的配置文件会自动 `find_dependency(Qt<major> COMPONENTS Widgets)`，并导入头文件路径、Qt Widgets 依赖和 C++17 要求。

源码中直接包含即可（导出的 include 目录已经指向 `include/version_help_widget/`）：

```cpp
#include "version_help_widget.h"
```

## 设计取舍：为什么是单头文件 + 参数？

| 方案 | 发布需带文件 | 修改后需重编译 | 接入成本 | 适合场景 |
| --- | --- | --- | --- | --- |
| 运行时读取 `version.h` | 是 | 否 | 中：路径、权限、编码 | 内部工具、需要热更新说明 |
| 用 `.qrc` 在编译期内嵌 | 否 | 是 | 中：`.qrc` + `rcc` | 已在用 Qt 资源系统的项目 |
| **参数传入（本组件）** | **否** | **是** | **最低：一个 `#include`** | 想少一个文件、行为可预测 |

参数传入还有一个被低估的好处：**可测试**。`renderHistoryHtml()` 是纯函数，弹窗的所有文字都由构造参数决定，没有隐式的文件系统状态，也没有“工作目录不同所以找不到文件”的玄学。

需要说清楚的是：版本信息被编译进可执行文件，运行时不需要文件；但字符串常量并不是秘密。用 `strings` 或逆向工具仍可能从二进制中找出来。如果内容真的需要保密，应该放到服务端鉴权后下发，而不是放在客户端。

## 仓库结构

```text
version_help_widget/
├── .github/workflows/ci.yml          Linux Qt5/Qt6 + Windows MSVC Qt6 CI
├── cmake/
│   └── version_help_widgetConfig.cmake.in
├── docs/
│   ├── article.md                    设计思路与完整实现拆解（推荐阅读）
│   ├── preview.png                   效果预览
│   ├── publishing.md                 发布到 GitHub 的维护者清单
│   └── social-preview.png            GitHub 社交预览图
├── tests/
│   ├── CMakeLists.txt
│   ├── tst_version_help_widget.cpp   Qt Test 单元测试
│   └── consumer/                     安装后用 find_package 的冒烟测试
├── version_help_widget.h             全部组件代码
├── main.cpp                          Demo
├── CMakeLists.txt
├── CONTRIBUTING.md
├── CHANGELOG.md
├── LICENSE
├── README.md                         简体中文文档
└── README.en.md                      English documentation
```

## 本地构建与测试

环境要求：CMake ≥ 3.10、支持 C++17 的编译器、Qt 5 或 Qt 6 的 Widgets 与 Test 开发包。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/version_help_demo
```

Windows 多配置生成器（Visual Studio）请加 `--config Release`，ctest 加 `-C Release`。

测试覆盖：注释前缀、标题与四种无序列表、四种有序编号、HTML 转义、空内容占位、CRLF 换行、对话框的版本/标题/空版本回退。CI 还会安装导出的包，并用一个独立的消费方工程验证 `find_package` 能正确工作。

还可以只构建/运行测试：

```bash
cmake -S . -B build -DVERSION_HELP_BUILD_DEMO=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## 适合用来学习什么

这个仓库不仅是一个小组件，也是一个小而完整的 Qt / CMake 开源工程参考：

- **单头文件库怎么写**：`inline` 函数、类内实现、去掉不必要的 `Q_OBJECT` 与 moc 依赖。
- **Qt Widgets 小控件的组织**：`QDialog` + `QVBoxLayout` + `QTextBrowser` + `QDialogButtonBox`。
- **安全的富文本渲染**：用 HTML 和内联样式做浅排版，同时对所有动态文本做转义。
- **现代 CMake 分发**：`INTERFACE` 目标、别名、`install(EXPORT)`、`find_package` 配置文件、版本文件。
- **工程品质**：Qt Test、CTest、GitHub Actions 双平台 CI、MSVC `/utf-8` 与源码编码。
- **开源文档写作**：中英文 README、示例预览图、设计文章、变更日志与贡献指南。

想深入看决策过程和实现细节，推荐继续读：[《把 150 行代码做成一个值得学习的 Qt 开源项目》](docs/article.md)。

## FAQ

**发布后用户会看到版本说明的内容吗？**

会——点击“版本帮助”时当然会显示。他们看不到的是一个单独的 `version.h` 文件；发布目录不需要带它。原文是编译进二进制的字符串常量，可能被逆向提取，不是加密方案。

**修改版本信息需要重新编译吗？**

需要。`version` 和 `historyText` 是参数值，随代码编译。如果你希望运行时可变，也可以在调用前自行从配置/网络加载 `QString`，组件不限制来源。

**为什么不用 `Q_OBJECT`？**

这个组件没有自定义信号和槽，成员函数也不需要 `metaObject`。`QDialog` 子类不带 `Q_OBJECT` 完全可以工作，于是省掉了 moc，也让“复制一个头文件就能用”成真。

**能只要 HTML、不要弹窗吗？**

可以，直接调用 `version_help::renderHistoryHtml(historyText)`，返回的 HTML 可以交给任意 `QTextBrowser`。

**可以改颜色 / 字体 / 间距吗？**

可以。全部样式都在 `version_help_widget.h` 的 `setStyleSheet(...)` 和 `renderHistoryHtml()` 里；`README` 的“设计取舍”一节也讲了为什么没有做成主题系统。

**支持 Qt 6 吗？可以用于闭源商业项目吗？**

支持，CMake 会自动选择 Qt 6（找不到则回退 Qt 5）。许可证是 MIT，可以用于闭源商业项目，保留版权与许可声明即可。

## 参与贡献

欢迎 Issue 和 PR！无论是修一个错别字、补一个测试、提出一种主题，还是改进文档，都很有帮助。开始之前请读一下 [CONTRIBUTING.md](CONTRIBUTING.md)；变更记录见 [CHANGELOG.md](CHANGELOG.md)。

如果这个小组件刚好帮到了你，欢迎点一个 **⭐ Star**，也欢迎把它分享给正在写 Qt 工具的朋友。你的 Star 是继续打磨它的理由。

> 维护者请参考 [发布到 GitHub 的维护者清单](docs/publishing.md)：仓库地址核对、About / Topics、社交预览图与 v2.1.0 Release 模板。

## License

[MIT](LICENSE) © 2026 Version Help Widget contributors
