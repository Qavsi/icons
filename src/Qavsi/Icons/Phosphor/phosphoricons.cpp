// Copyright (c) 2026 Enes Alp
// SPDX-License-Identifier: MIT
#include "phosphoricons.h"
#include <QDebug>
#include <QFile>
#include <QFontDatabase>
#include <QRawFont>
namespace Qavsi::Icons::Phosphor {
PhosphorIcons::PhosphorIcons(QObject *parent) : QObject(parent)
{
    const auto registerFont = [](const QString &file) {
        const QString path = QStringLiteral(QAVSI_ICONS_PHOSPHOR_FONT_QRC_PATH) + file;
        if (!QFile::exists(path)) return QString{};
        const int id = QFontDatabase::addApplicationFont(path);
        const auto families = QFontDatabase::applicationFontFamilies(id);
        if (id < 0 || families.isEmpty())
            qWarning() << "Qavsi.Icons.Phosphor: bundled font could not be registered:" << file;
        return families.value(0);
    };
    // Qt owns immutable font registrations; no QObject crosses engine boundaries.
    static const QString regular = registerFont(QStringLiteral("Phosphor.ttf"));
    static const QString filled = registerFont(QStringLiteral("Phosphor-Fill.ttf"));
    static const QString bold = registerFont(QStringLiteral("Phosphor-Bold.ttf"));
    m_regularFamily = regular;
    m_filledFamily = filled;
    m_boldFamily = bold;
    if (m_regularFamily.isEmpty() || m_filledFamily.isEmpty()) return;
    const QRawFont raw(QStringLiteral(QAVSI_ICONS_PHOSPHOR_FONT_QRC_PATH "Phosphor.ttf"), 24);
    QFile catalog(QStringLiteral(QAVSI_ICONS_PHOSPHOR_FONT_QRC_PATH "Phosphor.codepoints"));
    if (!catalog.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning("Qavsi.Icons.Phosphor: bundled catalog could not be read");
        return;
    }
    while (!catalog.atEnd()) {
        const auto fields = catalog.readLine().trimmed().split(' ');
        if (fields.size() != 2) continue;
        bool ok = false;
        const char32_t codepoint = fields.at(1).toUInt(&ok, 16);
        // A subset font holds only the icons that the application asked for.
        if (!ok || !raw.supportsCharacter(codepoint)) continue;
        m_glyphs.insert(QString::fromUtf8(fields.first()), QString::fromUcs4(&codepoint, 1));
    }
    m_names = m_glyphs.keys();
    m_names.sort();
}
}
