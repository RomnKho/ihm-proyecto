import QtQuick
import QtQuick.Layouts

Rectangle {
    id: f
    property string nombre
    property string valor
    property int nivel: 0
    property bool clicable: false

    Layout.fillWidth: true
    Layout.minimumWidth: 0
    implicitHeight: Math.max(34, Estilo.sz(48))
    radius: Estilo.sz(8)
    color: ["transparent", Estilo.naranja, Estilo.rojo, Estilo.amarillo][Math.min(Math.max(nivel, 0), 3)]

    HoverHandler {
        id: hh
        enabled: f.clicable
    }

    Rectangle {
        anchors.fill: parent
        radius: parent.radius
        visible: f.clicable && hh.hovered
        color: f.nivel === 2 ? Qt.rgba(1, 1, 1, 0.14) : Qt.rgba(0, 0, 0, 0.08)
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: Estilo.sz(10)
        anchors.rightMargin: Estilo.sz(10)
        spacing: Estilo.sz(8)

        Text {
            text: f.nombre
            Layout.fillWidth: true
            Layout.minimumWidth: 0
            elide: Text.ElideRight
            font.pixelSize: Estilo.fs(21)
            color: f.nivel === 2 ? "white" : Estilo.texto
        }
        Text {
            text: f.valor
            Layout.maximumWidth: parent.width * 0.55
            elide: Text.ElideRight
            font { pixelSize: Estilo.fs(21); bold: true }
            color: f.nivel === 2 ? "white" : Estilo.texto
        }
    }
}
