// SPDX-License-Identifier: MIT
//
// Version Help Widget — a single-header Qt Widgets dialog for version notes.
// Drop this file into your project, pass the version strings as arguments,
// and show a nicely rendered changelog. No file I/O, no moc, no qrc.

#pragma once

#include <QDialog>
#include <QDialogButtonBox>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <QWidget>

namespace version_help {

/** 去掉行首的“//”注释符号（可连续多个），保留其余文本。 */
inline QString stripCommentPrefix(const QString& line) {
    QString text = line.trimmed();
    if (text.startsWith(QLatin1Char('/'))) {
        int index = 0;
        while (index < text.size() && text.at(index) == QLatin1Char('/')) ++index;
        text = text.mid(index).trimmed();
    }
    return text;
}

/**
 * 把改动历史行列表渲染为 QTextBrowser 可显示的 HTML。
 *
 * 支持的写法：
 *   ## 标题
 *   - 无序条目（*、+、• 亦可）
 *   1. 有序条目
 *   普通文字
 */
inline QString renderHistoryHtml(const QStringList& historyLines) {
    static const QRegularExpression orderedPattern(
        QStringLiteral("^(\\d+[.、)）])\\s*(.*)$"));

    QString html = QStringLiteral(
        "<div style=\"color:#e8e8e8; font-size:13px; line-height:1.55;\">");
    bool hasContent = false;
    for (const QString& rawLine : historyLines) {
        const QString text = stripCommentPrefix(rawLine);
        if (text.isEmpty()) continue;
        hasContent = true;

        if (text.startsWith(QStringLiteral("##"))) {
            QString title = text;
            while (title.startsWith(QLatin1Char('#'))) title.remove(0, 1);
            html += QStringLiteral(
                        "<div style=\"margin-top:12px; margin-bottom:4px; font-size:15px; "
                        "font-weight:700; color:#9fd3a8;\">%1</div>")
                        .arg(title.trimmed().toHtmlEscaped());
            continue;
        }
        if (text.startsWith(QStringLiteral("- ")) || text.startsWith(QStringLiteral("* ")) ||
            text.startsWith(QStringLiteral("+ ")) || text.startsWith(QStringLiteral("• "))) {
            html += QStringLiteral("<div style=\"margin:2px 0 2px 14px;\">• %1</div>")
                        .arg(text.mid(2).trimmed().toHtmlEscaped());
            continue;
        }
        const QRegularExpressionMatch ordered = orderedPattern.match(text);
        if (ordered.hasMatch()) {
            const QString marker = ordered.captured(1);
            const QString body = ordered.captured(2).trimmed();
            // "1." / "1)" 后面留一个空格；中文的 "1、" / "1）" 直接接正文。
            const bool addSpace = marker.endsWith(QLatin1Char('.')) ||
                                  marker.endsWith(QLatin1Char(')'));
            html += QStringLiteral("<div style=\"margin:2px 0 2px 14px;\">%1%2%3</div>")
                        .arg(marker.toHtmlEscaped(),
                             addSpace ? QStringLiteral(" ") : QString(),
                             body.toHtmlEscaped());
            continue;
        }
        html += QStringLiteral("<div style=\"margin:2px 0;\">%1</div>")
                    .arg(text.toHtmlEscaped());
    }
    if (!hasContent) {
        html += QStringLiteral(
            "<div style=\"color:#a0a0a0;\">暂无改动历史内容。</div>");
    }
    html += QStringLiteral("</div>");
    return html;
}

/** 把一段多行文本按行拆分后渲染。 */
inline QString renderHistoryHtml(const QString& historyText) {
    return renderHistoryHtml(historyText.split(QLatin1Char('\n')));
}

/**
 * 版本帮助弹窗（header-only，不需要 Q_OBJECT / moc）。
 *
 * 版本号和改动历史完全由调用方以参数传入；组件不读取任何文件，
 * 也不使用 Qt 资源。传入的字符串常量会随代码一起编进可执行文件。
 *
 * 用法：
 *   version_help::VersionHelpDialog dialog(
 *       QStringLiteral("1.2.0"),
 *       QStringLiteral("## 1.2.0 2026-12-24\n- 首次发布\n"),
 *       QStringLiteral("我的工具"), this);
 *   dialog.exec();
 */
class VersionHelpDialog : public QDialog {
public:
    VersionHelpDialog(const QString& version,
                      const QString& historyText,
                      const QString& applicationName = QString(),
                      QWidget* parent = nullptr)
        : QDialog(parent) {
        buildUi(version, historyText.split(QLatin1Char('\n')), applicationName);
    }

private:
    void buildUi(const QString& version,
                 const QStringList& historyLines,
                 const QString& applicationName) {
        const QString shownVersion = version.trimmed().isEmpty()
            ? QStringLiteral("未标注")
            : version.trimmed();
        const QString prefix = applicationName.trimmed().isEmpty()
            ? QStringLiteral("版本说明")
            : applicationName.trimmed();

        setWindowTitle(QStringLiteral("%1 V%2").arg(prefix, shownVersion));
        resize(620, 460);
        setStyleSheet(QStringLiteral(
            "QDialog { background: #2b2e30; }"
            "QLabel#versionHelpTitle { color: #ffffff; font-size: 15px; font-weight: 700; }"
            "QTextBrowser { background: #242628; color: #e8e8e8; "
            "border: 1px solid #4b5054; border-radius: 3px; }"
            "QPushButton { color: #eeeeee; background: #486b7d; border: 1px solid #7193a5; "
            "border-radius: 3px; padding: 5px 18px; min-height: 24px; }"
            "QPushButton:hover { background: #557d91; }"));

        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(14, 12, 14, 12);
        layout->setSpacing(8);

        const QString heading = applicationName.trimmed().isEmpty()
            ? QStringLiteral("当前版本 V%1").arg(shownVersion)
            : QStringLiteral("%1 V%2").arg(applicationName.trimmed(), shownVersion);
        auto* title = new QLabel(heading, this);
        title->setObjectName(QStringLiteral("versionHelpTitle"));
        layout->addWidget(title);

        auto* browser = new QTextBrowser(this);
        browser->setOpenExternalLinks(false);
        browser->setHtml(renderHistoryHtml(historyLines));
        layout->addWidget(browser, 1);

        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
        buttons->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        layout->addWidget(buttons);
    }
};

}  // namespace version_help
