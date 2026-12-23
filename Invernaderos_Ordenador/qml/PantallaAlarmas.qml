import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"

Item {
    id: root
    readonly property int invFiltro: Navegacion.inv

    Tarjeta {
        anchors.fill: parent
        anchors.margins: Estilo.margen
        titulo: "Alarmas y eventos"
                + (root.invFiltro > 0 ? " · Invernadero " + root.invFiltro : " · Vista general")
                + " · " + (alarmasModel.totalActivas === 0
                    ? "Sin alarmas activas"
                    : (alarmasModel.totalActivas + " activa(s)"))
        separacion: Estilo.sz(10)

        Text {
            visible: alarmasModel.totalActivas === 0
            text: "No hay alarmas activas en este momento. Usa la ventana «Simulador de Alarmas» para lanzar una."
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            font.pixelSize: Estilo.fs(18)
            color: Estilo.verdeOk
        }

        ListView {
            id: listaAlarmas
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: Estilo.sz(8)
            model: alarmasModel
            ScrollBar.vertical: ScrollBar { }

            delegate: Item {
                readonly property bool coincide: root.invFiltro === 0 || model.invernId === root.invFiltro
                width: ListView.view.width
                height: coincide ? Math.max(44, Estilo.sz(58)) : 0
                visible: coincide
                clip: true

                Fila {
                    anchors.fill: parent
                    nombre: model.resumenFila
                    valor: model.estadoTexto
                    nivel: model.prioridad
                    clicable: model.activa

                    TapHandler {
                        enabled: model.activa
                        onTapped: Navegacion.abrirAlarma(model.alarmaId, model.invernId)
                    }
                }
            }
        }
    }
}
