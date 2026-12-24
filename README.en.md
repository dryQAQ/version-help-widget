<div align="center">

# Version Help Widget

**A single-header, parameter-only Qt changelog dialog**

![Header-only](https://img.shields.io/badge/header--only-1%20file-2f81f7?style=flat-square)
![Qt](https://img.shields.io/badge/Qt-5%20%7C%206-41CD52?style=flat-square)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square)
[![License](https://img.shields.io/badge/license-MIT-2ea44f?style=flat-square)](LICENSE)

[简体中文](README.md) · English

[Preview](#preview) · [Quick start](#quick-start) · [CMake integration](#use-as-a-cmake-dependency) · [Design article (Chinese)](docs/article.md) · [FAQ](#faq)

</div>

![Version Help Widget preview: a "Version help" button and the changelog dialog it opens](docs/preview.png)

> **About 150 lines, one header, zero `.cpp` files, zero moc, zero `.qrc`, zero file I/O.**
> Pass the version number and changelog as ordinary `QString` arguments. Click "Version help" and get a clean, well-structured release-notes dialog.

## Why this exists

Release notes are small, but easy to get wrong.

Nobody reads a changelog buried in a README. Dumping it into `QMessageBox::information()` gives an unstructured wall of text. Reading `version.h` at runtime means handling paths, permissions, encodings — and the occasional "we forgot to ship the file" surprise.

Version Help Widget makes a deliberately restrained choice: **no files, no runtime discovery, version info is just argument values.** The caller supplies two strings; the widget takes care of the hierarchy and the layout.

It fits: desktop tool "About / What's new" dialogs, internal tools with a small help button, and any Qt project that wants to show a changelog nicely.

## Features

- 🧩 **Single header**: everything lives in `version_help_widget.h` and is `inline`. No `.cpp`, moc or `.qrc`.
- 🧼 **Zero file I/O**: `version` and `historyText` are `QString` parameters. No paths, no permission issues, no data file to ship.
- 🖍 **Readable markup**: `##` headings, unordered and ordered lists, plain paragraphs; leading `//` comment markers are stripped automatically.
- 🛡 **Safe rendering**: every dynamic string is passed through `toHtmlEscaped()`.
- 🪶 **Lightweight**: plain Qt Widgets; no third-party dependencies beyond Qt Widgets.
- 📦 **Modern CMake**: a header-only `INTERFACE` target named `version_help::widget`, usable via `add_subdirectory`, `FetchContent`, or `find_package` after installation.
- 🔁 **Qt 5 / Qt 6 auto-detection**, C++17.
- ✅ **Quality built in**: Qt Test unit tests and GitHub Actions CI (Linux Qt5/Qt6, Windows MSVC Qt6).

## Preview

On the left is the demo window. On the right is the dialog opened by the "Version help" button: the app name and version at the top, and a structured changelog below.

The screenshot is rendered by Qt using the same widget styles as the header. All colors and spacing live in that single header, so you can restyle it to match your app.

## Quick start

Copy the header, prepare two strings, show the dialog.

```cpp
#include "version_help_widget.h"

// 1) Version and changelog are just QString arguments
const QString version = QStringLiteral("2.2.14-v1.2");
const QString history = QStringLiteral(
    "## 2.2.14-v1.2 2026-12-24\n"
    "- Added a small Version Help button next to Save.\n"
    "- Version info is now passed as arguments; no files are read.\n"
    "\n"
    "## 2.2.14-v1.1\n"
    "- Initial deployment tool.\n");

// 2) Show it from your button's clicked handler
connect(helpButton, &QPushButton::clicked, this, [this]() {
    version_help::VersionHelpDialog dialog(
        version, history, QStringLiteral("My Tool"), this);
    dialog.exec();
});
```

No `Q_OBJECT`, no `AUTOMOC`, no `.qrc`, and no `version.h` in your deployment folder.

### Build requirements (when copying the header)

```cmake
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

target_link_libraries(my_app PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_compile_features(my_app PRIVATE cxx_std_17)

# Sources are UTF-8 without BOM; MSVC needs /utf-8 to decode Chinese text correctly.
if(MSVC)
  target_compile_options(my_app PRIVATE /utf-8)
endif()
```

> Using the `version_help::widget` CMake target carries Qt Widgets, C++17 and MSVC `/utf-8` automatically.

## Changelog syntax

`historyText` is an ordinary multi-line string:

| Syntax | Result |
| --- | --- |
| `## version date` | Green bold heading |
| `- text`, `* text`, `+ text`, `• text` | Indented bullet |
| `1. text`, `2. text`, `1、text`, `1) text` | Indented ordered item |
| Other non-empty lines | Shown as a normal paragraph |
| Blank line | Ignored (useful as a separator) |

- Leading `//` comment markers (one or more) are stripped, so you can paste an old `version.h` comment block directly.
- No `BEGIN` / `END` markers and no `#define` version macro are required.
- All dynamic text is HTML-escaped, so `<`, `&` and friends are safe to display.

## API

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

| Parameter | Meaning |
| --- | --- |
| `version` | Version string shown in the window title and dialog heading; empty means "未标注". |
| `historyText` | Multi-line changelog body, split on `\n` and rendered with the syntax above. |
| `applicationName` | Optional app name used in titles; defaults to "版本说明". |
| `parent` | Optional parent widget. |

Call `exec()` for a modal dialog or `show()` for a non-modal one.

Three free functions are available if you only want HTML:

| Function | Purpose |
| --- | --- |
| `QString renderHistoryHtml(const QStringList& historyLines)` | Render a list of changelog lines to HTML |
| `QString renderHistoryHtml(const QString& historyText)` | Split a multi-line string on `\n` and render it |
| `QString stripCommentPrefix(const QString& line)` | Remove leading `//` comment markers |

The version and changelog can come from `QStringLiteral(...)`, your own constants, a config file loaded elsewhere, or a server response — **the widget only receives `QString` arguments and does not care where they came from**.

## Use as a CMake dependency

The exported target is a **header-only `INTERFACE` target**, `version_help::widget`. There is no library binary to build, and no `AUTOMOC` / `AUTORCC` requirement. Linking it brings the include directory, C++17, Qt Widgets, and MSVC `/utf-8` with it.

### Option A: `add_subdirectory` / `FetchContent`

Put the `version_help_widget` folder into your project (for example at `third_party/version_help_widget`):

```cmake
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_subdirectory(third_party/version_help_widget)

add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE version_help::widget)
```

If your project already found `Qt6::Widgets` or `Qt5::Widgets`, the widget target reuses that Qt major version.

When included as a subdirectory, the demo and tests are off by default (`VERSION_HELP_BUILD_DEMO` and `VERSION_HELP_BUILD_TESTS` default to `OFF`; both default to `ON` for a top-level build). You can switch them on explicitly with `-DVERSION_HELP_BUILD_DEMO=ON` or `-DVERSION_HELP_BUILD_TESTS=ON`.

With `FetchContent_MakeAvailable` (CMake ≥ 3.14):

```cmake
include(FetchContent)
FetchContent_Declare(version_help_widget
  GIT_REPOSITORY https://github.com/dryQAQ/version-help-widget.git
  GIT_TAG        v2.1.0)
FetchContent_MakeAvailable(version_help_widget)

target_link_libraries(my_app PRIVATE version_help::widget)
```

> To use your own fork, set `GIT_REPOSITORY` to its URL.

### Option B: install, then `find_package`

From the widget repository:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cmake --install build --config Release --prefix <install-prefix>
```

Installed layout (there is no library binary — just a header and CMake metadata):

```text
<install-prefix>/
├── include/version_help_widget/
│   └── version_help_widget.h
└── lib/cmake/version_help_widget/
    ├── version_help_widgetConfig.cmake
    ├── version_help_widgetConfigVersion.cmake
    └── version_help_widgetTargets.cmake
```

Consumer `CMakeLists.txt`:

```cmake
find_package(version_help_widget CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE version_help::widget)
```

Make the install prefix discoverable via `CMAKE_PREFIX_PATH` (or `-DCMAKE_PREFIX_PATH=<install-prefix>`). The package config calls `find_dependency(Qt<major> COMPONENTS Widgets)` and exports the include directory, Qt Widgets dependency and C++17 requirement. Then include the header:

```cpp
#include "version_help_widget.h"
```

## Design trade-offs: why one header and plain arguments?

| Approach | Ship a data file? | Rebuild after editing? | Integration cost | Good for |
| --- | --- | --- | --- | --- |
| Read `version.h` at runtime | Yes | No | Medium: paths, permissions, encoding | Internal tools, hot-reloadable notes |
| Embed via `.qrc` | No | Yes | Medium: `.qrc` + `rcc` | Projects already using Qt resources |
| **Plain arguments (this widget)** | **No** | **Yes** | **Lowest: one `#include`** | **Predictable behavior with no extra files** |

There is a second, often-underrated benefit: **testability**. `renderHistoryHtml()` is a pure function, and every piece of text in the dialog is determined by constructor arguments. There is no hidden filesystem state and no "different working directory, file not found" mystery.

To be clear: the version text is compiled into the executable as string constants, so no runtime file is needed — but it is not a secret. `strings` and reverse-engineering tools may still find it. If the content truly must remain confidential, serve it from an authenticated backend instead of shipping it in a client.

## Repository layout

```text
version_help_widget/
├── .github/workflows/ci.yml          Linux Qt5/Qt6 + Windows MSVC Qt6 CI
├── cmake/version_help_widgetConfig.cmake.in
├── docs/
│   ├── article.md                    Deep dive: design and implementation (Chinese)
│   ├── preview.png                   Preview image
│   ├── publishing.md                 Maintainer checklist for publishing to GitHub (Chinese)
│   └── social-preview.png            GitHub social preview
├── tests/
│   ├── CMakeLists.txt
│   ├── tst_version_help_widget.cpp   Qt Test unit tests
│   └── consumer/                     Installed-package find_package smoke test
├── version_help_widget.h             The whole widget
├── main.cpp                          Demo
├── CMakeLists.txt
├── CONTRIBUTING.md
├── CHANGELOG.md
├── LICENSE
├── README.md                         Chinese documentation
└── README.en.md                      You are here
```

## Build and test locally

Requirements: CMake ≥ 3.10, a C++17 compiler, Qt 5 or Qt 6 with the Widgets and Test development packages.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/version_help_demo
```

For Visual Studio generators add `--config Release` to the build command and `-C Release` to ctest.

Tests cover comment prefixes, headings and all four unordered list markers, four ordered-number styles, HTML escaping, the empty-history placeholder, CRLF input, and the dialog's title/version behavior. CI additionally installs the package and builds a separate consumer project to verify `find_package`.

## What you can learn from this repository

It is a deliberately small but complete reference for Qt / CMake open-source engineering:

- **Writing a header-only library** with `inline` functions and no unnecessary `Q_OBJECT` / moc dependency.
- **Organizing a small Qt Widgets component**: `QDialog` + `QVBoxLayout` + `QTextBrowser` + `QDialogButtonBox`.
- **Safe rich-text rendering**: a tiny HTML dialect plus escaping for every dynamic string.
- **Modern CMake distribution**: an `INTERFACE` target, alias, `install(EXPORT)`, a `find_package` config file and a version file.
- **Quality infrastructure**: Qt Test, CTest, two-platform GitHub Actions CI, MSVC `/utf-8` and source encoding.
- **Open-source writing**: bilingual READMEs, a preview image, a design article, a changelog and a contributing guide.

For the reasoning and a full walkthrough, read the Chinese design article: [把 150 行代码做成一个值得学习的 Qt 开源项目](docs/article.md).

## FAQ

**Will users see the version text after release?**

Yes — that is the point of the dialog. What they will not see is a separate `version.h` file; the deployment folder does not need one. The text is compiled into the binary as string constants and can be extracted by reverse engineering. It is not encryption.

**Do I need to rebuild after changing the version text?**

Yes. `version` and `historyText` are argument values compiled with your code. If you want them to change at runtime, load the strings from config or a network response yourself before calling the dialog.

**Why no `Q_OBJECT`?**

The widget declares no custom signals or slots, and its member functions do not need `metaObject`. A `QDialog` subclass works fine without `Q_OBJECT`, so we avoid moc — which makes "copy one header and go" possible.

**Can I get only the HTML, without the dialog?**

Yes. Call `version_help::renderHistoryHtml(historyText)` and put the returned HTML into any `QTextBrowser`.

**Does it support Qt 6? Can I use it in a closed-source commercial project?**

Yes to both. CMake picks Qt 6 when available and falls back to Qt 5. The license is MIT: commercial and closed-source use is allowed; keep the copyright and license notice.

## Contributing

Issues and pull requests are welcome — a typo fix, an extra test, a theme idea or a documentation improvement all help. Please read [CONTRIBUTING.md](CONTRIBUTING.md) first. See [CHANGELOG.md](CHANGELOG.md) for the history.

If this little widget saves you time, please consider giving the repository a **⭐ Star** and sharing it with someone who builds Qt tools.

> Maintainers: see the [publishing checklist](docs/publishing.md) (Chinese) for repository URLs, About / Topics, the social preview image and a ready-to-paste v2.1.0 release note.

## License

[MIT](LICENSE) © 2026 Version Help Widget contributors
