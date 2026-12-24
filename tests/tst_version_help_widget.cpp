// SPDX-License-Identifier: MIT

#include <QtTest/QtTest>
#include <QApplication>
#include <QDialogButtonBox>
#include <QLabel>
#include <QTextBrowser>

#include "version_help_widget.h"

class VersionHelpWidgetTests : public QObject {
    Q_OBJECT

private slots:
    void stripCommentPrefix_data();
    void stripCommentPrefix();
    void rendersHeadingsAndLists();
    void rendersOrderedItems();
    void escapesHtml();
    void handlesEmptyHistory();
    void acceptsWindowsLineEndings();
    void dialogUsesPassedValues();
    void dialogHandlesEmptyVersion();
};

void VersionHelpWidgetTests::stripCommentPrefix_data() {
    QTest::addColumn<QString>("input");
    QTest::addColumn<QString>("expected");

    QTest::newRow("plain text") << QStringLiteral("hello") << QStringLiteral("hello");
    QTest::newRow("single comment slash")
        << QStringLiteral("// ## 1.0") << QStringLiteral("## 1.0");
    QTest::newRow("multiple slashes and spaces")
        << QStringLiteral("  /// - item  ") << QStringLiteral("- item");
    QTest::newRow("empty") << QString() << QString();
}

void VersionHelpWidgetTests::stripCommentPrefix() {
    QFETCH(QString, input);
    QFETCH(QString, expected);
    QCOMPARE(version_help::stripCommentPrefix(input), expected);
}

void VersionHelpWidgetTests::rendersHeadingsAndLists() {
    const QString html = version_help::renderHistoryHtml(QStringList{
        QStringLiteral("## 2.1.0 2026-12-24"),
        QStringLiteral("- 第一条"),
        QStringLiteral("* 第二条"),
        QStringLiteral("+ 第三条"),
        QStringLiteral("• 第四条"),
        QStringLiteral("普通文字")});

    QVERIFY(html.contains(QStringLiteral(">2.1.0 2026-12-24</div>")));
    QVERIFY(html.contains(QStringLiteral("• 第一条</div>")));
    QVERIFY(html.contains(QStringLiteral("• 第二条</div>")));
    QVERIFY(html.contains(QStringLiteral("• 第三条</div>")));
    QVERIFY(html.contains(QStringLiteral("• 第四条</div>")));
    QVERIFY(html.contains(QStringLiteral(">普通文字</div>")));
}

void VersionHelpWidgetTests::rendersOrderedItems() {
    const QString html = version_help::renderHistoryHtml(QStringLiteral(
        "1. 第一项\n"
        "2、第二项\n"
        "3) 第三项\n"
        "4）第四项"));

    QVERIFY(html.contains(QStringLiteral(">1. 第一项</div>")));
    QVERIFY(html.contains(QStringLiteral(">2、第二项</div>")));
    QVERIFY(html.contains(QStringLiteral(">3) 第三项</div>")));
    QVERIFY(html.contains(QStringLiteral(">4）第四项</div>")));
}

void VersionHelpWidgetTests::escapesHtml() {
    const QString html = version_help::renderHistoryHtml(QStringLiteral(
        "<img src=x onerror=alert(1)> & \"quoted\""));
    QVERIFY(!html.contains(QStringLiteral("<img")));
    QVERIFY(html.contains(QStringLiteral("&lt;img")));
    QVERIFY(html.contains(QStringLiteral("&amp;")));

    const QString headingHtml =
        version_help::renderHistoryHtml(QStringLiteral("## <b>title</b>"));
    QVERIFY(!headingHtml.contains(QStringLiteral("<b>")));
    QVERIFY(headingHtml.contains(QStringLiteral("&lt;b&gt;title&lt;/b&gt;")));
}

void VersionHelpWidgetTests::handlesEmptyHistory() {
    QVERIFY(version_help::renderHistoryHtml(QStringList())
                .contains(QStringLiteral("暂无改动历史内容")));
    QVERIFY(version_help::renderHistoryHtml(QString())
                .contains(QStringLiteral("暂无改动历史内容")));
}

void VersionHelpWidgetTests::acceptsWindowsLineEndings() {
    const QString html = version_help::renderHistoryHtml(QStringLiteral(
        "## 1.0\r\n"
        "- one\r\n"
        "\r\n"
        "plain\r\n"));

    QVERIFY(html.contains(QStringLiteral(">1.0</div>")));
    QVERIFY(html.contains(QStringLiteral("• one</div>")));
    QVERIFY(html.contains(QStringLiteral(">plain</div>")));
}

void VersionHelpWidgetTests::dialogUsesPassedValues() {
    version_help::VersionHelpDialog dialog(
        QStringLiteral("9.9.9"),
        QStringLiteral("## 9.9.9 2026-01-01\n- 新功能\n"),
        QStringLiteral("TestApp"));

    QCOMPARE(dialog.windowTitle(), QStringLiteral("TestApp V9.9.9"));

    auto* title = dialog.findChild<QLabel*>(QStringLiteral("versionHelpTitle"));
    QVERIFY(title != nullptr);
    QCOMPARE(title->text(), QStringLiteral("TestApp V9.9.9"));

    auto* browser = dialog.findChild<QTextBrowser*>();
    QVERIFY(browser != nullptr);
    const QString plainText = browser->toPlainText();
    QVERIFY(plainText.contains(QStringLiteral("9.9.9 2026-01-01")));
    QVERIFY(plainText.contains(QStringLiteral("新功能")));

    QVERIFY(dialog.findChild<QDialogButtonBox*>() != nullptr);
}

void VersionHelpWidgetTests::dialogHandlesEmptyVersion() {
    version_help::VersionHelpDialog dialog{QString(), QString(), QString()};

    QCOMPARE(dialog.windowTitle(), QStringLiteral("版本说明 V未标注"));

    auto* title = dialog.findChild<QLabel*>(QStringLiteral("versionHelpTitle"));
    QVERIFY(title != nullptr);
    QCOMPARE(title->text(), QStringLiteral("当前版本 V未标注"));
}

QTEST_MAIN(VersionHelpWidgetTests)
#include "tst_version_help_widget.moc"
