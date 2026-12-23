// Copyright (c) 2026 Enes Alp
// SPDX-License-Identifier: MIT
#pragma once
#include <QObject>
#include <QHash>
#include <QStringList>
#include <QtQml/qqmlregistration.h>
namespace Qavsi::Icons::Phosphor {
class PhosphorIcons : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(QString regularFamily READ regularFamily CONSTANT FINAL)
    Q_PROPERTY(QString filledFamily READ filledFamily CONSTANT FINAL)
    Q_PROPERTY(QString boldFamily READ boldFamily CONSTANT FINAL)
    Q_PROPERTY(QStringList names READ names CONSTANT FINAL)
    Q_PROPERTY(bool ready READ ready CONSTANT FINAL)
    Q_PROPERTY(int glyphCount READ glyphCount CONSTANT FINAL)
public:
    explicit PhosphorIcons(QObject *parent = nullptr);
    QString regularFamily() const { return m_regularFamily; }
    QString filledFamily() const { return m_filledFamily; }
    QString boldFamily() const { return m_boldFamily; }
    QStringList names() const { return m_names; }
    bool ready() const { return !m_glyphs.isEmpty(); }
    int glyphCount() const { return m_glyphs.size(); }
    Q_INVOKABLE QString glyph(const QString &name) const { return m_glyphs.value(name); }
    Q_INVOKABLE bool contains(const QString &name) const { return m_glyphs.contains(name); }
private:
    QString m_regularFamily;
    QString m_filledFamily;
    QString m_boldFamily;
    QStringList m_names;
    QHash<QString, QString> m_glyphs;
};
}
