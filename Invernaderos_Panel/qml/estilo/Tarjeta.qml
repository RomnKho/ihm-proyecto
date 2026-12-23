import QtQuick
import QtQuick.Layouts

Rectangle {
    id: t
    property string titulo: ""
    property int nivel: 0
    property int relleno: Estilo.sz(18)
    property int separacion: Math.max(4, Estilo.sz(6))
    default property alias contenido: col.data

    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.preferredWidth: 1
    Layout.minimumWidth: 0
    Layout.minimumHeight: 0

    implicitHeight: col.implicitHeight + 2 * relleno
    clip: true

    color: Estilo.tarjeta
    radius: Estilo.sz(10)
    border.width: nivel > 0 ? Math.max(3, Estilo.sz(5)) : 2
    border.color: [Estilo.texto, Estilo.naranja, Estilo.rojo, Estilo.amarillo][Math.min(Math.max(nivel, 0), 3)]

    ColumnLayout {
        id: col
        anchors.fill: parent
        anchors.margins: t.relleno
        spacing: t.separacion
        Text {
            visible: t.titulo !== ""
            text: t.titulo
            Layout.fillWidth: true
            elide: Text.ElideRight
            font { pixelSize: Estilo.fs(24); bold: true }
            color: Estilo.texto
        }
    }
}
