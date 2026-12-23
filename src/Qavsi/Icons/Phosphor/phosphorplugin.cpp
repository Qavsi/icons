// Copyright (c) 2026 Enes Alp
// SPDX-License-Identifier: MIT
#include <QQmlEngineExtensionPlugin>
#include <QQmlEngine>
#include "iconregistry.h"

void qml_register_types_Qavsi_Icons_Phosphor();
class PhosphorPlugin : public QQmlEngineExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlEngineExtensionInterface_iid)
public:
    PhosphorPlugin(QObject *parent = nullptr) : QQmlEngineExtensionPlugin(parent)
    {
        volatile auto registration = &qml_register_types_Qavsi_Icons_Phosphor;
        Q_UNUSED(registration)
    }
    void initializeEngine(QQmlEngine *engine, const char *) override
    {
        Qavsi::Icons::IconRegistry::forEngine(engine)->registerPackage(QStringLiteral("phosphor"),
            QUrl(QStringLiteral("qrc:/qt/qml/Qavsi/Icons/Phosphor/PhosphorGlyph.qml")));
    }
};
#include "phosphorplugin.moc"
