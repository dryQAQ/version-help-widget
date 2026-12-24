#include <QApplication>

#include "version_help_widget.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    version_help::VersionHelpDialog dialog(
        QStringLiteral("1.0.0"),
        QStringLiteral("## 1.0.0\n- Installed package smoke test\n"),
        QStringLiteral("Consumer"));

    return dialog.windowTitle().isEmpty() ? 1 : 0;
}
