import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"

Item {
    id: root
    readonly property int inv: Navegacion.inv

    readonly property var tarjetas: {
        var _d = controlador.versionDatos
        var _a = alarmasModel.revision
        return inv === 0 ? controlador.resumenGeneral()
                         : controlador.detalleInvernadero(inv)
    }

    ScrollView {
        anchors.fill: parent
        contentWidth: availableWidth
        clip: true

        ColumnLayout {
            width: root.width
            height: Math.max(implicitHeight, root.height)
            spacing: Estilo.espacio

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: Estilo.margen
                spacing: Estilo.espacio

                GridLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    columns: root.width < 980 ? 1 : 3
                    columnSpacing: Estilo.espacio
                    rowSpacing: Estilo.espacio

                    Repeater {
                        model: root.tarjetas
                        Tarjeta {
                            id: card
                            titulo: modelData.titulo
                            nivel: modelData.nivel
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            Layout.preferredWidth: 1
                            Layout.minimumHeight: Estilo.sz(260)

                            Repeater {
                                model: modelData.filas
                                Fila {
                                    nombre: modelData.nombre
                                    valor: modelData.valor
                                    nivel: modelData.nivel
                                    clicable: modelData.alarmaId !== undefined && modelData.alarmaId >= 0
                                    TapHandler {
                                        enabled: modelData.alarmaId !== undefined && modelData.alarmaId >= 0
                                        onTapped: Navegacion.abrirAlarma(modelData.alarmaId,
                                            root.inv === 0 ? card.invernRef : root.inv)
                                    }
                                }
                            }

                            property int invernRef: modelData.invernId !== undefined ? modelData.invernId : root.inv

                            Item { Layout.fillHeight: true }
                        }
                    }
                }

                // Tarjeta de datos exterior ampliada para rellenar el espacio
                Tarjeta {
                    visible: root.inv === 0
                    titulo: "Exterior"
                    Layout.fillHeight: false
                    Layout.fillWidth: true
                    implicitHeight: Math.max(135, Estilo.sz(185))
                    relleno: Estilo.sz(22)

                    RowLayout {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        spacing: Estilo.espacio * 2

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: Estilo.sz(4)
                            Text {
                                text: "Temperatura exterior"
                                font.pixelSize: Estilo.fs(17)
                                color: Estilo.textoSuave
                            }
                            Text {
                                text: controlador.fmtDecimal(controlador.tempExterior) + " °C"
                                font { pixelSize: Estilo.fs(32); bold: true }
                                color: Estilo.texto
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: Estilo.sz(4)
                            Text {
                                text: "Humedad relativa"
                                font.pixelSize: Estilo.fs(17)
                                color: Estilo.textoSuave
                            }
                            Text {
                                text: controlador.fmtDecimal(controlador.humExterior, 0) + " % HR"
                                font { pixelSize: Estilo.fs(32); bold: true }
                                color: Estilo.texto
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: Estilo.sz(4)
                            Text {
                                text: "Radiación solar"
                                font.pixelSize: Estilo.fs(17)
                                color: Estilo.textoSuave
                            }
                            Text {
                                text: controlador.fmtDecimal(controlador.radiacionExterior, 0) + " W/m²"
                                font { pixelSize: Estilo.fs(32); bold: true }
                                color: Estilo.texto
                            }
                        }
                    }
                }
            }
        }
    }
}
