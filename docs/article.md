# 把 150 行代码做成一个值得学习的 Qt 开源项目

> 一个单头文件“版本帮助”弹窗的设计取舍、实现拆解与工程化清单。
>
> 配套源码：[version_help_widget.h](../version_help_widget.h) · [README](../README.md)

![Version Help Widget 预览](preview.png)

## 0. 先看结果

这个项目解决的问题很小：**在 Qt 桌面工具里，点击一个小按钮，弹出一个排版清楚的版本说明。**

它最终只有：

- 1 个头文件（约 150 行，含注释）
- 0 个 `.cpp`
- 0 个 moc
- 0 个 `.qrc`
- 0 次文件 I/O
- 2 个构造参数：`version` 和 `historyText`

```cpp
version_help::VersionHelpDialog dialog(
    version, history, QStringLiteral("我的工具"), this);
dialog.exec();
```

但一个能被别人拿走就用、放到 GitHub 上愿意让人读的项目，不止“能跑”这么简单。下面按 **需求 → 决策 → 实现 → 工程化 → 文档** 的顺序，复盘这个组件是怎么做的，以及为什么很多看似小题大做的地方，其实是“可复用”的必要条件。

## 1. 从一个真实需求说起

桌面工具通常有一个“保存”或“设置”的工具栏。某天你会想：能不能在这些按钮旁边放一个很小的“版本帮助”？点开之后，用户立刻知道：

- 现在是什么版本；
- 这个版本改了什么；
- 上一个版本大概是什么样。

最初的做法很自然：维护一个 `version.h`，里面写 `#define APP_VERSION "2.2.14"`，再把改动历史写成 `//` 注释；程序启动后读取这个文件，解析出文字，塞进弹窗。

它能用，但很快暴露出一串问题：

1. **发布目录必须带上 `version.h`**。忘带就只剩“未找到版本文件”。
2. 为了开发期“改完立即生效”，构建系统还得把源码的绝对路径编译进去。这个绝对路径在别人的机器上毫无意义，还泄露了构建机目录。
3. 查找文件需要兼容工作目录、安装目录、向上搜索——这些“聪明”的隐式行为让 Bug 更难复现。
4. 文件缺失、标记缺失、编码不对、权限不足……每一种都要写错误提示。为了展示两段文字，多出了半天状态处理。

于是有了一个更简单的念头：

> **版本号和改动历史本来就是两段文字，为什么不直接作为参数传进去？**

## 2. 决策一：把版本信息变成参数与纯函数

重构后的 API 非常直接：

```cpp
namespace version_help {

class VersionHelpDialog : public QDialog {
public:
    VersionHelpDialog(const QString& version,
                      const QString& historyText,
                      const QString& applicationName = QString(),
                      QWidget* parent = nullptr);
};

inline QString renderHistoryHtml(const QStringList& historyLines);
inline QString renderHistoryHtml(const QString& historyText);

}
```

调用方提供 `QString`，组件返回一个排好版的弹窗（或者只返回 HTML）：

```mermaid
flowchart LR
    A["version / historyText<br/>普通 QString 参数"] --> B["VersionHelpDialog"]
    A --> H["renderHistoryHtml()<br/>纯函数"]
    H --> I["QString HTML"]
    B --> C["QTextBrowser::setHtml()"]
    I --> C
    C --> D["可滚动、转义过的版本说明"]
```

这样做换来了几个具体的好处：

- **没有隐式状态**：看到构造函数调用就知道弹窗会显示什么。没有全局变量、没有路径搜索、没有单例。
- **可测试**：`renderHistoryHtml()` 是 `QStringList → QString` 的纯函数；不用启动窗口、不碰文件系统就能验证排版和转义。
- **来源自由**：字面量可以，编译期生成的常量可以，配置文件加载后的字符串可以，服务器返回的 JSON 字段也可以。组件不关心，也不限制。
- **打包没有额外附件**：发布目录不需要 `version.h`，不需要在安装器里写配置文件规则。程序运行时也不访问磁盘。

代价也很明确：**改版本说明要重新编译**。这适合“版本说明随版本发布”的场景，而不是需要热更新的内容管理系统。我们在 README 里把这一点写在明显的位置，而不是假装它没有取舍。

## 3. 决策二：单头文件，而且要尽量“无事发生”

“单个头文件”经常只是一个形式，但在这里它约束了很多设计。

### 3.1 全部 `inline`，不产生库二进制

头文件里的自由函数全部是 `inline`，类定义本身就在头文件中（成员函数在类内定义自动是 inline）。因此：

- 使用方只需要 `#include "version_help_widget.h"`；
- 不需要编译 `.cpp`、链接 `.lib` / `.a`；
- 不涉及 ABI、编译器版本、Debug/Release 库配对；
- 作为 CMake 依赖时，`INTERFACE` 目标就能表达全部要求，不会生成任何库产物。

代价是：修改实现后，所有包含它的编译单元都会重编译；如果将来它长到几千行、或者需要隐藏实现，就应该改回 `.h/.cpp` 或真正的库。**单头文件适合“小”的组件，不是所有组件的默认答案。**

### 3.2 去掉不必要的 `Q_OBJECT`

原始实现里 `VersionHelpDialog` 带着 `Q_OBJECT`，于是头文件必须交给 moc；使用方要确保把含 `Q_OBJECT` 的头文件放进 `AUTOMOC` 能扫到的目标里，否则就是一个链接错误。

但这个弹窗其实不需要：

- 没有自定义信号；
- 没有自定义槽；
- 没有用到 `tr()` / `metaObject()` / `qobject_cast<VersionHelpDialog*>()`；
- `connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject)` 连接的是基类信号与基类槽，完全不需要本类有元对象。

因此我们删掉了 `Q_OBJECT`。**结果是使用方无需 moc，`version_help_widget.h` 真正成为一个“复制即用”的头文件。** 如果日后要加自定义信号/槽，这个决定需要重新评估——这就是写文章时应该讲清楚的边界。

### 3.3 一个很小的“类 Markdown”语法，而不是完整 Markdown

我们不需要一个 Markdown 解析器，只需要让 Changelog 看起来有层次。实现的语法只有五种：

| 输入 | 输出 |
| --- | --- |
| `## 标题` | 绿色加粗标题 |
| `-` / `*` / `+` / `•` 开头 | 无序圆点 |
| `1.`、`2、`、`3)`、`4）` | 有序条目 |
| 其他非空行 | 普通段落 |
| 空行 | 忽略 |

核心的渲染循环非常直白（节选）：

```cpp
for (const QString& rawLine : historyLines) {
    const QString text = stripCommentPrefix(rawLine);
    if (text.isEmpty()) continue;

    if (text.startsWith(QStringLiteral("##"))) {
        // ... 绿色加粗标题
        continue;
    }
    if (text.startsWith(QStringLiteral("- ")) || /* ... */) {
        // ... 无序条目
        continue;
    }
    static const QRegularExpression orderedPattern(
        QStringLiteral("^(\\d+[.、)）])\\s*(.*)$"));
    const QRegularExpressionMatch ordered = orderedPattern.match(text);
    if (ordered.hasMatch()) {
        // ... 有序条目
        continue;
    }
    // ... 普通文字
}
```

这里有两个容易被忽略但很实用的细节：

- **`stripCommentPrefix` 让旧文本可复用**：每行开头的 `//` 会被自动去掉，所以可以直接把旧的 `version.h` 注释块粘贴成 `historyText`，不必手工清理。
- **`trimmed()` 处理 CRLF**：Windows 换行留下的 `\r` 会被各行的处理逻辑清掉；测试中专门有一项 `acceptsWindowsLineEndings` 覆盖这个情况。

## 4. 安全与细节：小控件也要经得起看

### 4.1 支持 HTML，但不是信任所有文本

排版通过 `QTextBrowser::setHtml()` 完成，内部 HTML 带有内联样式。但只要用户或版本说明里出现 `<`，直接拼接就可能被当作标签甚至脚本执行（Qt 富文本对脚本支持有限，但标签注入依然会让排版崩坏）。

因此所有动态内容都经过转义：

```cpp
html += QStringLiteral("<div style=\"margin:2px 0;\">%1</div>")
            .arg(text.toHtmlEscaped());
```

标题和有序列表的捕获组同样如此。测试里专门用 `<img src=x onerror=alert(1)>` 和 `## <b>title</b>` 验证：输出中不能出现原始标签。

安全不是“加一个函数”那么神秘，而是在每一个拼接点都保持一致。这里代码量小是优势：**没有遗漏的拼接路径**。

### 4.2 边界情况就是需求的一部分

几个小但重要的兜底：

- `version` 为空白 → 显示“未标注”，而不是难看的 `V`；
- `applicationName` 为空 → 使用“版本说明”；
- 历史为空或全是空行 → 显示“暂无改动历史内容。”，而不是一片空白；
- `historyText` 用 `\n` 拆行，但每行最终 `trimmed()`，CRLF 和两侧空格都能处理；
- 无序列表认四种符号，有序条目认 `1.`、`1、`、`1)`、`1）` 四种地区写法。

这些都不是“炫技”，而是用户真的会输入的边缘情况。将它们写进自动化测试，比在 README 里说“健壮”有说服力得多。

### 4.3 布局用 Qt 的布局系统，不写死坐标

弹窗只有一个垂直布局：

```
QVBoxLayout
├── QLabel（objectName = versionHelpTitle，顶部标题）
├── QTextBrowser（stretch = 1，占满剩余空间）
└── QDialogButtonBox（Close 按钮）
```

- 窗口 `resize(620, 460)` 只是一个初始大小；布局会让内容随缩放适应。
- `QTextBrowser` 而不是 `QLabel`：文本可以选中、可以滚动，长 Changelog 不会把弹窗撑爆。
- 深色样式通过 `setStyleSheet(...)` 写在组件内部；修改配色只需要改头文件里的 CSS 字符串。

## 5. 从“能用”到“别人愿意用”：工程化清单

如果只是贴一段代码，它只是一个代码片段；要成为“依赖项”，还需要把它包装成 CMake 能发现、安装、测试的东西。

### 5.1 使用 `INTERFACE` 目标，而不是假装有一个库

因为组件是 header-only 的，CMake 目标是一个 `INTERFACE` 库：

```cmake
add_library(version_help_widget INTERFACE)
add_library(version_help::widget ALIAS version_help_widget)

target_include_directories(version_help_widget INTERFACE
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/version_help_widget>"
)
target_compile_features(version_help_widget INTERFACE cxx_std_17)
target_link_libraries(version_help_widget INTERFACE Qt${QT_VERSION_MAJOR}::Widgets)

set_target_properties(version_help_widget PROPERTIES EXPORT_NAME widget)
```

这里每个细节都有原因：

- **`INTERFACE`**：没有源文件要编译，目标只“传播”使用要求。
- **`BUILD_INTERFACE` / `INSTALL_INTERFACE`**：构建树用源码目录作为 include 路径；安装后改为 `include/version_help_widget`。
- **`cxx_std_17` 是 PUBLIC 要求**：头文件本身使用了 C++17 特性（如类内联等），使用方也必须用 C++17 编译。
- **`Qt${QT_VERSION_MAJOR}::Widgets` 也是使用要求**：头文件包含 Qt Widgets 的类，不能说只是内部实现细节。
- **`EXPORT_NAME widget`**：安装导出后叫 `version_help::widget`，而不暴露内部的 `version_help_widget` 名字。
- **`ALIAS`**：构建树内（`add_subdirectory`）和安装后（`find_package`）可以用同一个链接名称。

### 5.2 `install(EXPORT)` + `find_package`：让依赖可被发现

只写 `target_include_directories` 只能让 `add_subdirectory` 的使用方受益。再往前一步：

1. `install(FILES version_help_widget.h DESTINATION include/version_help_widget)`
2. `install(EXPORT version_help_widgetTargets NAMESPACE version_help:: ...)`
3. 用 `configure_package_config_file()` 生成一个 `version_help_widgetConfig.cmake`，里面：

   ```cmake
   include(CMakeFindDependencyMacro)
   find_dependency(Qt@QT_VERSION_MAJOR@ COMPONENTS Widgets)
   include("${CMAKE_CURRENT_LIST_DIR}/version_help_widgetTargets.cmake")
   ```

   注意 `find_dependency`：导出的目标引用了 `Qt5::Widgets`（或 `Qt6::Widgets`），使用方的 `find_package(version_help_widget CONFIG REQUIRED)` 必须先经由配置文件找到 Qt 目标，否则会报“目标引用了一个不存在的 target”。

4. 再用 `write_basic_package_version_file()` 生成版本文件，支持 `SameMajorVersion` 兼容规则。

完成这些之后，使用方只需要：

```cmake
find_package(version_help_widget CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE version_help::widget)
```

### 5.3 不要重复造 Qt 的轮子，但也要尊重 Qt 的版本

CMake 的选择逻辑是：

```cmake
if(TARGET Qt6::Widgets)
  set(QT_VERSION_MAJOR 6)
elseif(TARGET Qt5::Widgets)
  set(QT_VERSION_MAJOR 5)
else()
  find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
endif()
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
```

- 如果父工程已经找到了 `Qt6::Widgets` 或 `Qt5::Widgets`，就**复用**它，而不是在子目录里再 `find_package(QT ...)` 一次，避免父工程用 Qt5、子目录却悄悄选了 Qt6（两者混用一定会出问题）。
- 如果没找到，就按 Qt6 → Qt5 的顺序自动探测。
- `version_help_widgetConfig.cmake.in` 里用 `@QT_VERSION_MAJOR@` 在配置阶段记录当前使用的 Qt 大版本，安装后的使用方会找到匹配的 Qt。

### 5.4 测试：针对的是函数，不是“截图”

`tests/tst_version_help_widget.cpp` 使用 Qt Test，覆盖 `renderHistoryHtml` / `stripCommentPrefix` 的纯函数行为，还构造了 `VersionHelpDialog` 验证窗口标题、标题标签文本、`QTextBrowser` 的纯文本内容与按钮存在性。

```
stripCommentPrefix
rendersHeadingsAndLists
rendersOrderedItems
escapesHtml
handlesEmptyHistory
acceptsWindowsLineEndings
dialogUsesPassedValues
dialogHandlesEmptyVersion
```

`tests/consumer/` 则是另一个独立 CMake 工程：CI 先 `cmake --install`，再从这个工程里 `find_package(version_help_widget CONFIG REQUIRED)` 并编译运行一个小程序。这一步专门用来抓“导出配置写错、安装路径漏文件”的问题——这类错误光靠单元测试是发现不了的。

### 5.5 编码与编译器：别让中文靠猜

这个项目的所有文本文件都是 **UTF-8（无 BOM）**。这在 Linux / Clang / GCC 上通常没有问题，但 Windows 上的 MSVC 在没有 BOM 时可能按系统代码页（中文系统下是 GBK）解释源文件，中文的 `QStringLiteral` 就可能乱码或报错。

因此：

- 给组件目标加上 MSVC 的 `/utf-8`，并通过 `INTERFACE` 传给使用者：

  ```cmake
  if(MSVC)
    target_compile_options(version_help_widget INTERFACE
      "$<$<COMPILE_LANGUAGE:CXX>:/utf-8>"
    )
  endif()
  ```

- 在 README 的“直接复制头文件”示例里也明确写了 `if(MSVC) target_compile_options(my_app PRIVATE /utf-8) endif()`。

这类细节不体现在界面截图里，但决定项目在另一个人的 Windows 电脑上能不能“一次成功”。

### 5.6 GitHub Actions：把承诺变成可验证的事实

`.github/workflows/ci.yml` 会在 push / PR 时：

- 在 Ubuntu 上分别用 Qt5、Qt6 配置、构建、跑 CTest；
- 安装导出的包，再用 `tests/consumer` 做 `find_package` 冒烟测试并运行；
- 在 Windows 上用 MSVC + Qt6 重复构建和测试，包括消费安装包。

> CI 的价值不是那个绿色的勾，而是它就是 README 的“确实能构建、确实能测试、确实能被 find_package”的持续证明。

## 6. README 也是产品的一部分

代码写完之后，别人第一眼看到的不是 `version_help_widget.h`，而是 README。要让人愿意读、愿意 Star、愿意转发，它需要替读者在 10 秒内回答四个问题：

1. **这是什么？** → 标题下的一句话 + 顶部大图。
2. **为什么我要在意？** → “为什么需要它”里的三个失败场景。
3. **怎么用？** → “30 秒上手”里拷贝即可运行的代码。
4. **值不值得信任？** → 特性列表、设计取舍表、测试 / CI、FAQ、许可证。

这个项目的 README 具体做了这些事：

- **顶部大图不是装饰**：左侧是“版本帮助”实际所在的主界面，右侧是点击后的弹窗，三秒就能看懂“按钮 → 弹窗”。
- **把限制写出来**：明确说“不是加密、修改要重编译”，比含糊其辞更容易建立信任。
- **中英双语**：给不同语言的读者同样的入口。
- **把取舍做成表格**：运行时读文件、`.qrc` 内嵌、参数传入三种方案放在一起比较，读者可以判断它是否适合自己的场景。
- **给学习路径**：专门列出“适合用来学习什么”，让这不是一个只能复制粘贴的代码片段，而是一份可读的参考实现。
- **提供深入文章**：README 负责让人快速决定“要不要用”，这篇文章负责让人理解“为什么这么做”。

高星不是求来的，而是当读者觉得“这正是我遇到的问题，而且作者把它讲清楚了”时自然给出的。**好文档的本质是替读者节省时间。**

## 7. 取舍、边界和下一步

没有完美的方案，只有清楚的取舍。这个项目的边界是：

- **不是加密方案**。字符串常量编译进二进制，`strings` 可以找到。敏感内容应放服务端。
- **不是 Markdown 解析器**。语法故意很小：标题、两种列表、段落。要完整 Markdown，使用专门的库。
- **不是主题系统**。样式全写在头文件里，改颜色直接改 CSS。保持“小”比增加配置项更重要。
- **不是运行时版本管理中心**。它只负责把传入的 `QString` 显示好；信息来源由调用方决定。
- **不承诺跨所有编译器 / Qt 版本的无限兼容**。目前 CI 覆盖 Linux Qt5/Qt6 与 Windows Qt6 MSVC；Issue 和 PR 可以帮助它变得更稳。

可以贡献的方向：

- 更多可选主题（可通过可选的样式参数或示例实现，不必破坏现有 API）；
- 更多 Qt 版本的 CI（如 macOS、Qt5 + MinGW）；
- 无障碍属性（`accessibleName` 等）；
- 更多列表语法或表格支持（要谨慎，别变成一个半吊子 Markdown）；
- 英文文档和文章翻译。

## 8. 结语：把“小”做完整

`version_help_widget.h` 一共只有大约 150 行，但它包含了一个可复用组件应该有的完整闭环：

| 层次 | 这个项目里的实现 |
| --- | --- |
| 问题 | 版本说明难维护、难排版、发布依赖文件 |
| 接口 | `VersionHelpDialog(version, historyText, appName, parent)` |
| 实现 | 纯渲染函数 + QDialog + QTextBrowser |
| 安全 | 所有文本 HTML 转义 |
| 分发 | 单头文件、`INTERFACE` target、install/export、`find_package` |
| 质量 | Qt Test 单测、消费方冒烟测试、双平台 CI |
| 文档 | 双语 README、预览图、设计文章、CHANGELOG、贡献指南 |

如果你正在学习 Qt 或 CMake，建议从 `version_help_widget.h` 读起，再读 `tests/tst_version_help_widget.cpp` 和 `CMakeLists.txt`，最后看 `.github/workflows/ci.yml`。它足够小，可以在一个下午读完；又足够完整，包含了一个真实开源组件需要考虑的大部分环节。

愿你也能把一个“小需求”，做成一件完整、清楚、别人愿意使用的作品。

---

- 项目入口：[README](../README.md) · [English README](../README.en.md)
- 单头文件源码：[version_help_widget.h](../version_help_widget.h)
- 构建脚本：[CMakeLists.txt](../CMakeLists.txt)
- 单元测试：[tests/tst_version_help_widget.cpp](../tests/tst_version_help_widget.cpp)
- CI：[.github/workflows/ci.yml](../.github/workflows/ci.yml)
