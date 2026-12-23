// Copyright (c) 2026 Enes Alp
// SPDX-License-Identifier: MIT
pragma ComponentBehavior: Bound
import QtQuick
import Qavsi.Icons
import Qavsi.Icons.Phosphor

IconGlyph {
    id: root
    // Phosphor has no filled bold icon, so the filled state wins over the weight.
    readonly property bool bold: !filled && typeof appearance?.weight === "number" && appearance.weight >= 600
    readonly property bool fallbackWeight: bold && !PhosphorIcons.boldFamily.length
    readonly property int requestedRenderType: appearance?.renderType === Text.QtRendering
        || appearance?.renderType === Text.NativeRendering || appearance?.renderType === Text.CurveRendering
        ? appearance.renderType : Text.CurveRendering
    status: !name.length ? Image.Null : PhosphorIcons.contains(name) ? Image.Ready : Image.Error
    function warnFallback(): void {
        if (status === Image.Ready && fallbackWeight)
            IconRegistry.warnOnce("phosphor:" + name, qsTr("bold font unavailable; using the regular font"))
    }
    onFallbackWeightChanged: Qt.callLater(warnFallback)
    onNameChanged: Qt.callLater(warnFallback)
    onStatusChanged: Qt.callLater(warnFallback)
    Component.onCompleted: Qt.callLater(warnFallback)
    Text {
        objectName: "qavsi.phosphor.glyph"
        anchors.fill: parent
        visible: Number.isFinite(root.size) && root.size > 0
        text: root.status === Image.Ready ? PhosphorIcons.glyph(root.name) : ""
        color: root.color
        font.family: root.filled ? PhosphorIcons.filledFamily
            : root.bold && !root.fallbackWeight ? PhosphorIcons.boldFamily : PhosphorIcons.regularFamily
        font.pixelSize: Number.isFinite(root.size) ? Math.max(1, Math.min(4096, root.size)) : 1
        renderType: root.GraphicsInfo.api === GraphicsInfo.Software && root.requestedRenderType === Text.CurveRendering
            ? Text.QtRendering : root.requestedRenderType
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        antialiasing: true
        Accessible.ignored: true
    }
}
