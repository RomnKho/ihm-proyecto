import QtQuick
import QtQuick.Layouts
import "estilo"

Item {
    id: p
    property string pin: ""
    property bool error: false

    focus: visible
    Keys.onPressed: (event) => {
        if (event.key >= Qt.Key_0 && event.key <= Qt.Key_9) {
            tecla(String(event.key - Qt.Key_0))
            event.accepted = true
        } else if (event.key === Qt.Key_Backspace) {
            tecla("Borrar")
            event.accepted = true
        } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            tecla("Entrar")
            event.accepted = true
        }
    }

    function tecla(t) {
        error = false
        if (t === "Borrar") {
            pin = pin.slice(0, -1)
        } else if (t !== "Entrar") {
            if (pin.length < 4) pin += t
        } else {
            if (controlador.iniciarSesion(pin)) {
                pin = ""
                Navegacion.reiniciar()
            } else {
                error = true
                pin = ""
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Estilo.margen
        spacing: Estilo.espacio

        RowLayout {
            Layout.fillWidth: true
            ColumnLayout {
                spacing: 2
                Text {
                    text: "Invernaderos"
                    font { pixelSize: Estilo.fs(38); bold: true }
                    color: Estilo.texto
                }
                Text {
                    text: "Sesión cerrada · " + controlador.horaActual
                    font.pixelSize: Estilo.fs(19)
                    color: Estilo.textoSuave
                }
            }
            Item { Layout.fillWidth: true }

            Rectangle {
                visible: alarmasModel.totalActivas > 0
                implicitWidth: warnTxt.implicitWidth + Estilo.sz(28)
                implicitHeight: Math.max(34, Estilo.sz(44))
                radius: Estilo.sz(8)
                color: Estilo.rojo
                Text {
                    id: warnTxt
                    anchors.centerIn: parent
                    text: "⚠ " + alarmasModel.totalActivas + " alarma(s) activa(s) — inicie sesión"
                    font { pixelSize: Estilo.fs(17); bold: true }
                    color: "white"
                }
            }

            Boton {
                visible: !Navegacion.mostrarSimulador
                text: "Simulador"
                implicitHeight: Math.max(34, Estilo.sz(44))
                fondo: Estilo.oscuro
                texto: "white"
                font.pixelSize: Estilo.fs(16)
                onClicked: Navegacion.mostrarSimulador = true
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            Tarjeta {
                anchors.centerIn: parent
                width: Math.min(parent.width, Math.max(320, Estilo.sz(560)))
                height: Math.min(parent.height, Math.max(410, Estilo.sz(640)))
                relleno: Estilo.sz(24)
                separacion: Estilo.sz(10)

                Text {
                    text: "Introduzca su PIN"
                    Layout.alignment: Qt.AlignHCenter
                    font { pixelSize: Estilo.fs(30); bold: true }
                    color: Estilo.texto
                }
                Row {
                    Layout.alignment: Qt.AlignHCenter
                    Layout.topMargin: Estilo.sz(8)
                    spacing: Estilo.sz(18)
                    Repeater {
                        model: 4
                        Rectangle {
                            width: Math.max(16, Estilo.sz(22))
                            height: width
                            radius: width / 2
                            border { width: 3; color: Estilo.texto }
                            color: index < p.pin.length ? Estilo.texto : "transparent"
                        }
                    }
                }
                Text {
                    text: p.error ? "PIN incorrecto" : "Agricultor · Administrador · Mantenimiento"
                    Layout.alignment: Qt.AlignHCenter
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: Estilo.fs(18)
                    color: p.error ? Estilo.rojo : Estilo.textoSuave
                }
                GridLayout {
                    columns: 3
                    columnSpacing: Estilo.sz(10)
                    rowSpacing: Estilo.sz(10)
                    uniformCellWidths: true
                    uniformCellHeights: true
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.topMargin: Estilo.sz(6)
                    Repeater {
                        model: ["1", "2", "3", "4", "5", "6", "7", "8", "9", "Borrar", "0", "Entrar"]
                        Boton {
                            text: modelData
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            font.pixelSize: modelData.length > 1 ? Estilo.fs(22) : Estilo.fs(30)
                            fondo: modelData === "Entrar" ? Estilo.oscuro : Estilo.boton
                            texto: modelData === "Entrar" ? "white" : Estilo.texto
                            onClicked: p.tecla(modelData)
                        }
                    }
                }
                Text {
                    text: "PIN demo: 1234 (Agricultor) · 2222 (Admin.) · 9999 (Mant.)"
                    Layout.alignment: Qt.AlignHCenter
                    font.pixelSize: Estilo.fs(14)
                    color: Estilo.textoSuave
                }
            }
        }
    }
}
