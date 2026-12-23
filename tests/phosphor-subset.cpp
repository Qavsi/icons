// Copyright (c) 2026 Enes Alp
// SPDX-License-Identifier: MIT
#include <QDebug>
#include <QFont>
#include <QGuiApplication>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QTest>
#include <memory>

static int boldWarnings = 0;
static void handler(QtMsgType, const QMessageLogContext &, const QString &message)
{
    boldWarnings += message.contains(QStringLiteral("bold font unavailable"));
    fprintf(stderr, "%s\n", qPrintable(message));
}
// The application asked for the icons plus and arrow-up, without the bold font.
int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    qInstallMessageHandler(handler);
    QQmlEngine engine;
    engine.addImportPath(QStringLiteral(QAVSI_ICONS_TEST_IMPORT_PATH));
    QQmlComponent component(&engine);
    component.setData(R"(
import QtQuick
import Qavsi.Icons
import Qavsi.Icons.Phosphor
Window {
    width: 64; height: 64; visible: true
    AppIcon { objectName: "packaged"; name: "phosphor:plus"; size: 48; color: "black" }
    AppIcon { objectName: "bold"; name: "phosphor:arrow-up"; size: 48; color: "black"; appearance: ({ weight: 700 }) }
    AppIcon { objectName: "absent"; name: "phosphor:trash"; size: 48; color: "black" }
})", QUrl());
    std::unique_ptr<QObject> window(component.create());
    if (!window) { qWarning().noquote() << component.errorString(); return 1; }
    const auto status = [&](const char *name) {
        return window->findChild<QObject *>(QLatin1String(name))->property("status").toInt();
    };
    if (!QTest::qWaitFor([&] { return status("packaged") == 1 && status("bold") == 1 && status("absent") == 3; }, 2000)) return 2;
    if (!QTest::qWaitFor([&] { return boldWarnings == 1; }, 2000)) return 3;
    const auto family = [&](const char *name) {
        return window->findChild<QObject *>(QLatin1String(name))
            ->findChild<QObject *>(QStringLiteral("qavsi.phosphor.glyph"))->property("font").value<QFont>().family();
    };
    if (family("bold").isEmpty() || family("bold") != family("packaged")) return 4;
    return 0;
}
