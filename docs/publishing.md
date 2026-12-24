# 发布到 GitHub 的维护者清单

这份清单给仓库维护者使用：从本地文件夹到第一个 green build、第一个 Release 的完整步骤。

## 1. 核对仓库地址

本项目发布到 [dryQAQ/version-help-widget](https://github.com/dryQAQ/version-help-widget)。如需发布到自己的 fork，请同步更新 `README.md`、`README.en.md` 和 `CONTRIBUTING.md` 中的仓库地址。

## 2. 首次推送

```bash
git init
git add .
git commit -m "feat: initial public release v2.1.0"
git branch -M main
git remote add origin https://github.com/dryQAQ/version-help-widget.git
git push -u origin main
```

> 仓库里已经配置了 GitHub Actions。首次推送后，在 Actions 页确认 `CI` 工作流变绿。

## 3. 仓库设置（About 区域）

在仓库首页点 **About → Edit**：

**Description**

```text
A single-header, parameter-only Qt version-help dialog. No file I/O, no moc, no qrc.
```

**Website**：可以先留空；有博客文章时填文章链接。

**Topics**（比 Star 更早被搜索到）：

```text
qt  qt5  qt6  cpp  cpp17  header-only  qt-widgets  changelog  cmake  desktop-app
```

其他建议：

- 在 **Settings → General → Social preview** 上传 [`social-preview.png`](social-preview.png)（1280 × 640）。
- 开启 **Issues**；愿意回答问题的话，可同时开启 **Discussions**。
- 为 `main` 添加简单的分支保护（要求 CI 通过才允许合并）。

## 4. 发布 v2.1.0 Release

```bash
git tag v2.1.0
git push origin v2.1.0
```

在 **Releases → Draft a new release** 选择 tag `v2.1.0`、标题 `v2.1.0`，下面是一份可直接使用的说明：

````markdown
## Version Help Widget v2.1.0

A single-header, parameter-only Qt changelog dialog — no file I/O, no moc, no qrc.

### Highlights

- One header: `version_help_widget.h` — about 150 lines
- Qt 5 / Qt 6 auto-detection, C++17
- Header-only CMake target `version_help::widget`
  (`add_subdirectory`, `FetchContent`, or install + `find_package`)
- Qt Test suite + GitHub Actions CI (Linux Qt5/Qt6, Windows MSVC Qt6)
- Bilingual README, preview images, design article

### Quick start

```cpp
#include "version_help_widget.h"

version_help::VersionHelpDialog dialog(
    QStringLiteral("2.2.14-v1.2"),
    QStringLiteral("## 2.2.14-v1.2 2026-12-24\n- 第一条改动\n"),
    QStringLiteral("我的工具"), this);
dialog.exec();
```

See the [README](README.md) · [English README](README.en.md) ·
[design article (Chinese)](docs/article.md).
````

## 5. 发布后检查

- [ ] Actions 的 Linux Qt5、Linux Qt6、Windows MSVC 三个 job 均通过。
- [ ] README 的 `docs/preview.png`、徽章和所有相对链接正常显示。
- [ ] Release 的 tag 与 `CMakeLists.txt` 里的 `project(... VERSION 2.1.0 ...)` 一致。
- [ ] 在干净的机器上按 README 的「30 秒上手」复制头文件能编译通过。
- [ ] 安装导出包后，`tests/consumer` 能通过 `find_package` 编译。

## 6. 比“发一个仓库”更重要的

- 去一个有真实需求的社区回答相关问题，并在合适的时候附上仓库链接（不要刷屏）。
- 把 [`article.md`](article.md) 发到自己的博客 / 掘金 / 知乎 / 微信公众号，标题可以沿用《把 150 行代码做成一个值得学习的 Qt 开源项目》。
- 有人开 Issue 时认真回复；第一个愿意提交 PR 的人值得被感谢并写进 Release notes。
- 维护一个 `good first issue` 标签：比如“补一个浅色主题示例”“补 macOS CI”“英文文章翻译”。
