import QtQuick
import QtQuick.Layouts

ColumnLayout {
    id: a
    property string texto
    property string unidad
    property int valor: 0
    property int min: 0
    property int max: 100
    property int paso: 1
    property int aplicado: -1
    function elegir(v) {
        const nv = Math.max(min, Math.min(max, Math.round(v / paso) * paso))
        valor = nv
        modificado(nv)
    }
    signal modificado(int nuevoValor)

    Layout.fillWidth: true
    Layout.minimumWidth: 0
    spacing: Estilo.compacto ? 3 : Estilo.sz(8)

    Text {
        visible: a.texto !== ""
        text: a.texto
        Layout.fillWidth: true
        wrapMode: Text.WordWrap
        font.pixelSize: Estilo.fs(18)
        color: a.enabled ? Estilo.texto : Qt.rgba(0.12, 0.12, 0.12, 0.45)
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: Estilo.sz(8)

        Boton {
            text: "−"
            enabled: a.enabled
            Layout.preferredWidth: Estilo.sz(58)
            Layout.minimumWidth: 40
            implicitHeight: Math.max(36, Estilo.sz(48))
            font.pixelSize: Estilo.fs(22)
            onClicked: {
                const nv = Math.max(a.min, a.valor - a.paso)
                a.valor = nv
                a.modificado(nv)
            }
        }
        Rectangle {
            Layout.fillWidth: true
            Layout.minimumWidth: 54
            implicitHeight: Math.max(36, Estilo.sz(48))
            radius: Estilo.sz(8)
            color: a.enabled ? "white" : Qt.rgba(0.85, 0.85, 0.85, 0.7)
            border { width: 2; color: a.enabled ? Estilo.texto : Qt.rgba(0.12, 0.12, 0.12, 0.30) }
            Rectangle {
                x: 2; y: 2
                height: parent.height - 4
                width: (parent.width - 4) * Math.min(1, a.valor / Math.max(1, a.max))
                radius: parent.radius
                color: a.enabled ? "#9CC3F0" : "#BBBBBB"
                Behavior on width { NumberAnimation { duration: 200 } }
            }
            Rectangle {
                visible: a.aplicado >= 0 && a.aplicado !== a.valor
                x: parent.width * a.aplicado / Math.max(1, a.max) - 2
                width: 4; height: parent.height
                color: Estilo.texto
            }
            MouseArea {
                anchors.fill: parent
                enabled: a.enabled
                onPressed: (m) => a.elegir(m.x / width * a.max)
                onPositionChanged: (m) => a.elegir(m.x / width * a.max)
                preventStealing: true
            }
            Text {
                anchors.centerIn: parent
                text: a.valor + " " + a.unidad
                font { pixelSize: Estilo.fs(20); bold: true }
                color: a.enabled ? Estilo.texto : Qt.rgba(0.12, 0.12, 0.12, 0.45)
            }
        }
        Boton {
            text: "+"
            enabled: a.enabled
            Layout.preferredWidth: Estilo.sz(58)
            Layout.minimumWidth: 40
            implicitHeight: Math.max(36, Estilo.sz(48))
            font.pixelSize: Estilo.fs(22)
            onClicked: {
                const nv = Math.min(a.max, a.valor + a.paso)
                a.valor = nv
                a.modificado(nv)
            }
        }
    }
    Text {
        visible: !Estilo.compacto || (a.aplicado >= 0 && a.aplicado !== a.valor)
        text: (a.aplicado >= 0 && a.aplicado !== a.valor ? "Actual " + a.aplicado + " → nuevo " + a.valor + " · " : "") + "Rango: " + a.min + " – " + a.max + " " + a.unidad
        font.pixelSize: Estilo.fs(13)
        color: a.enabled ? Estilo.textoSuave : Qt.rgba(0.33, 0.33, 0.33, 0.45)
    }
}
