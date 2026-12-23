import QtQuick
import QtQuick.Controls

Button {
    id: b
    property color fondo: Estilo.boton
    property color texto: Estilo.texto
    property color colorBorde: "transparent"

    implicitHeight: Math.max(44, Estilo.sz(56))
    leftPadding: Estilo.sz(12)
    rightPadding: Estilo.sz(12)
    topPadding: Estilo.sz(4)
    bottomPadding: Estilo.sz(4)
    font { pixelSize: Estilo.fs(21); bold: true }

    HoverHandler { id: hh }

    contentItem: Text {
        text: b.text
        font: b.font
        color: b.enabled ? b.texto : Qt.rgba(0.12, 0.12, 0.12, 0.45)
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.WordWrap
        maximumLineCount: 2
        elide: Text.ElideRight
    }
    background: Rectangle {
        radius: Estilo.sz(8)
        color: b.enabled ? b.fondo : Qt.rgba(0.8, 0.8, 0.8, 0.65)
        border.color: b.colorBorde
        border.width: b.colorBorde === "transparent" ? 0 : 2
        opacity: b.down ? 0.70 : (hh.hovered && b.enabled ? 0.90 : 1.0)
    }
}
