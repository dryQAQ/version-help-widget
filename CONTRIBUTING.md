# Contributing to Version Help Widget

感谢你愿意改进这个小组件！无论是修一个错别字、补一个测试、提出一种主题，还是改进文档，都很有帮助。

## 参与方式

- **报告 Bug**：请通过 Issue 模板提供系统、Qt 版本、编译器、CMake 版本、复现步骤和预期/实际行为。
- **提出功能建议**：先描述你遇到的问题和场景，再谈方案。这个项目偏好“小而清晰”。
- **改进文档**：包括中文、英文两个 README、设计文章、示例和注释。
- **提交代码**：修复问题、增加测试、完善 CI 或 CMake 配置。

对于较大的改动，请先开一个 Issue 讨论方向，避免做了很多之后才发现不合适。

## 本地开发

环境要求：CMake ≥ 3.10、支持 C++17 的编译器、Qt 5 或 Qt 6 的 Widgets 和 Test 开发包。

```bash
git clone https://github.com/dryQAQ/version-help-widget.git
cd version-help-widget

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/version_help_demo
```

Windows 的 Visual Studio 多配置生成器请使用 `--config Release` 构建，`ctest -C Release`。

如果只改头文件、想快速跑测试，可以跳过 Demo：

```bash
cmake -S . -B build -DVERSION_HELP_BUILD_DEMO=OFF
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## 编码与设计约定

- **保持单头文件**：所有实现放在 `version_help_widget.h`，自由函数必须是 `inline`，不要新增 `.cpp`、moc 或 `.qrc`。
- **不增加不必要的依赖**：除 Qt Widgets 外，不引入第三方库。
- **避免 `Q_OBJECT`**：除非确实需要自定义信号/槽，否则请保持“无需 moc”。如果必须加入，请先在 Issue 里讨论，并同步更新 README 和构建说明。
- **公开 API 要有注释**：用简洁的 Doxygen 风格说明参数与行为。
- **行为变更必须带测试**：在 `tests/tst_version_help_widget.cpp` 里补上覆盖，并确认 `ctest` 通过。
- **更新文档**：用户可见的变更要同时更新 `README.md` 和 `README.en.md`；在 `CHANGELOG.md` 的 `[Unreleased]` 下记一笔。
- **编码**：所有文本文件统一使用 **UTF-8（无 BOM）**。不要改成 GBK 或带 BOM。
- **C++ 风格**：沿用现有格式（4 空格缩进、大括号同一行）。提交前尽量阅读 Diff，避免无关的格式化改动。

## 提交 Pull Request

1. Fork 并新建分支（例如 `fix/empty-history`）。
2. 保持改动聚焦；一个 PR 尽量只解决一件事。
3. 写清楚动机、做法和验证方式；涉及界面的改动请附截图。
4. 确保 CI 通过。
5. 在 PR 描述里引用相关的 Issue（如 `Fixes #123`）。

## 行为准则

请保持友善和尊重：对事不对人，欢迎不同背景和水平的贡献者。骚扰、人身攻击和不友善的行为不会被接受。

## License

提交贡献即表示你同意以本项目的 [MIT License](LICENSE) 发布你的贡献。
