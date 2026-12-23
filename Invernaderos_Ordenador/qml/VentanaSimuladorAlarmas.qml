import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import "estilo"

Window {
    id: simWin
    width: 480
    height: 700
    minimumWidth: 380
    minimumHeight: 540
    title: "Simulador de Alarmas (Pruebas IHM)"
    color: "#E4E4E4"

    onClosing: (close) => {
        close.accepted = false
        Navegacion.mostrarSimulador = false
    }

    readonly property var activasLista: {
        var _ = alarmasModel.revision
        return alarmasModel.listaActivasResumen()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2
                Text {
                    text: "Simulador de Alarmas"
                    font { pixelSize: 22; bold: true }
                    color: Estilo.texto
                }
                Text {
                    text: "Lanza alarmas hacia el panel principal en tiempo real"
                    font.pixelSize: 13
                    color: Estilo.textoSuave
                }
            }
            Switch {
                id: swSim
                text: "Ruido vivo"
                checked: controlador.simulacionActiva
                onToggled: controlador.simulacionActiva = checked
            }
        }

        Rectangle {
            Layout.fillWidth: true
            implicitHeight: destRow.implicitHeight + 20
            radius: 8
            color: Estilo.tarjeta
            border { width: 1; color: Qt.rgba(0, 0, 0, 0.2) }

            RowLayout {
                id: destRow
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Text { text: "Invernadero"; font { pixelSize: 13; bold: true } color: Estilo.textoSuave }
                    ComboBox {
                        id: cbInv
                        Layout.fillWidth: true
                        model: ["Invernadero 1 (Tomate)", "Invernadero 2 (Pimiento)", "Invernadero 3 (Tomate)"]
                        currentIndex: 1
                    }
                }
                ColumnLayout {
                    Layout.preferredWidth: 110
                    spacing: 4
                    Text { text: "Sector (si aplica)"; font { pixelSize: 13; bold: true } color: Estilo.textoSuave }
                    ComboBox {
                        id: cbSector
                        Layout.fillWidth: true
                        model: ["Sector 1", "Sector 2", "Sector 3", "Sector 4", "Sector 5", "Sector 6"]
                        currentIndex: 2
                    }
                }
            }
        }

        TabBar {
            id: tabsSim
            Layout.fillWidth: true
            TabButton { text: "Escenarios (1 clic)" }
            TabButton { text: "Personalizada" }
        }

        StackLayout {
            currentIndex: tabsSim.currentIndex
            Layout.fillWidth: true
            Layout.preferredHeight: 270

            GridLayout {
                columns: 2
                columnSpacing: 8
                rowSpacing: 8

                Button {
                    text: "🔥 Temp. muy alta\n(Crítica · 38,4 °C)"
                    Layout.fillWidth: true; Layout.fillHeight: true
                    onClicked: controlador.lanzarAlarmaEscenario(cbInv.currentIndex + 1, 0, cbSector.currentIndex + 1)
                    background: Rectangle { radius: 8; color: Estilo.rojo; opacity: parent.down ? 0.7 : 1 }
                    contentItem: Text { text: parent.text; color: "white"; font.bold: true; font.pixelSize: 13; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; wrapMode: Text.WordWrap }
                }
                Button {
                    text: "❄ Temp. muy baja\n(Crítica · 2,1 °C)"
                    Layout.fillWidth: true; Layout.fillHeight: true
                    onClicked: controlador.lanzarAlarmaEscenario(cbInv.currentIndex + 1, 1, cbSector.currentIndex + 1)
                    background: Rectangle { radius: 8; color: Estilo.rojo; opacity: parent.down ? 0.7 : 1 }
                    contentItem: Text { text: parent.text; color: "white"; font.bold: true; font.pixelSize: 13; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; wrapMode: Text.WordWrap }
                }
                Button {
                    text: "💧 Válvula atascada\n(Alta · Suelo 91 %)"
                    Layout.fillWidth: true; Layout.fillHeight: true
                    onClicked: controlador.lanzarAlarmaEscenario(cbInv.currentIndex + 1, 2, cbSector.currentIndex + 1)
                    background: Rectangle { radius: 8; color: Estilo.naranja; opacity: parent.down ? 0.7 : 1 }
                    contentItem: Text { text: parent.text; color: Estilo.texto; font.bold: true; font.pixelSize: 13; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; wrapMode: Text.WordWrap }
                }
                Button {
                    text: "☀ Radiación extrema\n(Alta · 960 W/m²)"
                    Layout.fillWidth: true; Layout.fillHeight: true
                    onClicked: controlador.lanzarAlarmaEscenario(cbInv.currentIndex + 1, 3, cbSector.currentIndex + 1)
                    background: Rectangle { radius: 8; color: Estilo.naranja; opacity: parent.down ? 0.7 : 1 }
                    contentItem: Text { text: parent.text; color: Estilo.texto; font.bold: true; font.pixelSize: 13; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; wrapMode: Text.WordWrap }
                }
                Button {
                    text: "🏜 Suelo muy seco\n(Alta · 18 %)"
                    Layout.fillWidth: true; Layout.fillHeight: true
                    onClicked: controlador.lanzarAlarmaEscenario(cbInv.currentIndex + 1, 4, cbSector.currentIndex + 1)
                    background: Rectangle { radius: 8; color: Estilo.naranja; opacity: parent.down ? 0.7 : 1 }
                    contentItem: Text { text: parent.text; color: Estilo.texto; font.bold: true; font.pixelSize: 13; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; wrapMode: Text.WordWrap }
                }
                Button {
                    text: "⚙ Avería de bomba\n(Alta · Sin presión)"
                    Layout.fillWidth: true; Layout.fillHeight: true
                    onClicked: controlador.lanzarAlarmaEscenario(cbInv.currentIndex + 1, 5, cbSector.currentIndex + 1)
                    background: Rectangle { radius: 8; color: Estilo.naranja; opacity: parent.down ? 0.7 : 1 }
                    contentItem: Text { text: parent.text; color: Estilo.texto; font.bold: true; font.pixelSize: 13; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; wrapMode: Text.WordWrap }
                }
                Button {
                    text: "📡 Sensor sin datos\n(Media · Sector sel.)"
                    Layout.columnSpan: 2
                    Layout.fillWidth: true; Layout.preferredHeight: 50
                    onClicked: controlador.lanzarAlarmaEscenario(cbInv.currentIndex + 1, 6, cbSector.currentIndex + 1)
                    background: Rectangle { radius: 8; color: Estilo.amarillo; opacity: parent.down ? 0.7 : 1 }
                    contentItem: Text { text: parent.text; color: Estilo.texto; font.bold: true; font.pixelSize: 13; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                }
            }

            Rectangle {
                radius: 8
                color: Estilo.tarjeta
                border { width: 1; color: Qt.rgba(0, 0, 0, 0.2) }

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 10
                    spacing: 8

                    RowLayout {
                        Layout.fillWidth: true
                        Text { text: "Prioridad:"; font.pixelSize: 13; Layout.preferredWidth: 80 }
                        ComboBox {
                            id: cbPrio
                            Layout.fillWidth: true
                            model: ["Crítica (rojo)", "Alta (naranja)", "Media (amarillo)"]
                        }
                    }
                    TextField { id: tfTitulo; Layout.fillWidth: true; placeholderText: "Título (ej. Humedad crítica en aire)" }
                    TextField { id: tfCausa; Layout.fillWidth: true; placeholderText: "Causa (ej. 95 % HR durante 30 min)" }
                    TextField { id: tfCons; Layout.fillWidth: true; placeholderText: "Consecuencia (ej. Riesgo de hongos)" }
                    TextField { id: tfAcc; Layout.fillWidth: true; placeholderText: "Texto del botón (ej. Ventilar ahora)" }
                    Button {
                        text: "Lanzar alarma personalizada"
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        onClicked: {
                            var prioVal = cbPrio.currentIndex === 0 ? 2 : (cbPrio.currentIndex === 1 ? 1 : 3)
                            controlador.lanzarAlarmaPersonalizada(cbInv.currentIndex + 1, prioVal,
                                tfTitulo.text, tfCausa.text, tfCons.text, tfAcc.text)
                            tfTitulo.clear(); tfCausa.clear(); tfCons.clear(); tfAcc.clear()
                        }
                        background: Rectangle { radius: 8; color: Estilo.oscuro }
                        contentItem: Text { text: parent.text; color: "white"; font.bold: true; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                    }
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 8
            color: Estilo.tarjeta
            border { width: 1; color: Qt.rgba(0, 0, 0, 0.2) }

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 6

                RowLayout {
                    Layout.fillWidth: true
                    Text {
                        text: "Alarmas activas ahora (" + simWin.activasLista.length + ")"
                        Layout.fillWidth: true
                        font { pixelSize: 15; bold: true }
                        color: Estilo.texto
                    }
                    Button {
                        text: "Resetear demo"
                        enabled: simWin.activasLista.length > 0
                        onClicked: controlador.limpiarAlarmasDemo()
                    }
                }

                Text {
                    visible: simWin.activasLista.length === 0
                    text: "Ninguna alarma activa. La app principal arranca en estado normal."
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    font.pixelSize: 13
                    color: Estilo.verdeOk
                }

                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 6
                    model: simWin.activasLista
                    ScrollBar.vertical: ScrollBar { }

                    delegate: Rectangle {
                        width: ListView.view.width
                        height: 44
                        radius: 6
                        color: modelData.prioridadOriginal === 2 ? Estilo.rojo
                             : (modelData.prioridadOriginal === 1 ? Estilo.naranja : Estilo.amarillo)

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 10
                            anchors.rightMargin: 10
                            Text {
                                text: modelData.resumenCorto + (modelData.reconocida ? " · Reconocida" : " · Activa")
                                Layout.fillWidth: true
                                elide: Text.ElideRight
                                font { pixelSize: 13; bold: true }
                                color: modelData.prioridadOriginal === 2 ? "white" : Estilo.texto
                            }
                        }
                    }
                }
            }
        }
    }
}
