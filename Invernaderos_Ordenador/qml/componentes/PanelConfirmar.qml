import QtQuick
import QtQuick.Layouts
import "../estilo"

Tarjeta {
    id: p
    property string pregunta
    property var consecuencias: []
    property string textoSi
    signal aceptar()
    signal cancelar()

    relleno: Estilo.sz(28)
    separacion: Estilo.sz(14)

    Text {
        text: p.pregunta
        Layout.fillWidth: true
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        font { pixelSize: Estilo.fs(32); bold: true }
        color: Estilo.texto
    }
    Text {
        text: "Consecuencias:"
        Layout.topMargin: Estilo.sz(12)
        Layout.leftMargin: Estilo.sz(16)
        font { pixelSize: Estilo.fs(24); bold: true }
        color: Estilo.texto
    }
    Flickable {
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        contentHeight: listaCons.implicitHeight
        boundsBehavior: Flickable.StopAtBounds

        ColumnLayout {
            id: listaCons
            width: parent.width
            spacing: Estilo.sz(10)
            Repeater {
                model: p.consecuencias
                Text {
                    text: "• " + modelData
                    Layout.fillWidth: true
                    Layout.leftMargin: Estilo.sz(16)
                    Layout.rightMargin: Estilo.sz(16)
                    wrapMode: Text.WordWrap
                    font.pixelSize: Estilo.fs(23)
                    color: Estilo.texto
                }
            }
        }
    }
    RowLayout {
        Layout.fillWidth: true
        spacing: Estilo.espacio
        Boton {
            text: "Cancelar"
            fondo: Estilo.rojo
            texto: "white"
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            implicitHeight: Math.max(48, Estilo.sz(78))
            font.pixelSize: Estilo.fs(24)
            onClicked: p.cancelar()
        }
        Boton {
            text: p.textoSi
            fondo: Estilo.oscuro
            texto: "white"
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            implicitHeight: Math.max(48, Estilo.sz(78))
            font.pixelSize: Estilo.fs(24)
            onClicked: p.aceptar()
        }
    }
}
