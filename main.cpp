// SPDX-License-Identifier: MIT

#include <QApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSizePolicy>
#include <QVBoxLayout>
#include <QWidget>

#include "version_help_widget.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("VersionHelpWidgetDemo"));

    QWidget window;
    window.setWindowTitle(QStringLiteral("版本帮助按钮 Demo"));
    window.resize(520, 220);
    window.setStyleSheet(QStringLiteral(
        "QWidget { background: #25282a; color: #eeeeee; }"
        "QPushButton { color: white; background: #4a7a4f; border: 1px solid #6e9c73; "
        "border-radius: 3px; padding: 5px 14px; min-height: 26px; font-weight: 600; }"
        "QPushButton:hover { background: #578a5c; }"
        "#versionHelp { color: #d6e6ff; background: #3f5560; border-color: #6f8a99; "
        "padding: 5px 12px; font-weight: 600; }"
        "#versionHelp:hover { background: #4c6775; border-color: #8fb0c1; }"));

    auto* layout = new QVBoxLayout(&window);
    auto* header = new QHBoxLayout;
    auto* saveButton = new QPushButton(QStringLiteral("保存"), &window);
    auto* helpButton = new QPushButton(QStringLiteral("版本帮助"), &window);
    helpButton->setObjectName(QStringLiteral("versionHelp"));
    helpButton->setToolTip(QStringLiteral("版本帮助：查看通过参数传入的改动历史"));
    helpButton->setCursor(Qt::PointingHandCursor);
    // 宽度随按钮文字自适应，不写死固定宽度。
    helpButton->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    header->addWidget(saveButton);
    header->addSpacing(6);
    header->addWidget(helpButton);
    header->addStretch();
    layout->addLayout(header);
    layout->addWidget(new QLabel(
        QStringLiteral("点击“版本帮助”按钮即可显示通过参数传入的版本号和改动历史。"),
        &window));
    layout->addStretch();

    QObject::connect(saveButton, &QPushButton::clicked, &window, [&window]() {
        QMessageBox::information(&window, QStringLiteral("提示"),
                                 QStringLiteral("这里只是演示，没有实际保存操作。"));
    });

    QObject::connect(helpButton, &QPushButton::clicked, &window, [&window]() {
        // 版本信息就是普通的参数值：不读文件、不解析磁盘内容。
        // 这些字符串常量会随代码一起编进可执行文件。
        const QString version = QStringLiteral("2.2.14-v1.2");
        const QString history = QStringLiteral(
            "## 2.2.14-v1.2 2026-12-24\n"
            "- 编辑器顶部“保存”按钮旁新增“?”版本帮助按钮，点击查看改动历史。\n"
            "- 版本信息改为通过调用参数传入，不再读取任何文件。\n"
            "- 单头文件接入：零 .cpp、零 moc、零 qrc。\n"
            "\n"
            "## 2.2.14-v1.1\n"
            "- 部署工具基础版本。\n");

        version_help::VersionHelpDialog dialog(
            version, history, QStringLiteral("Demo 工具"), &window);
        dialog.exec();
    });

    window.show();
    return app.exec();
}
