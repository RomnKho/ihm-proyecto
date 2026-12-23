import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"

Item {
    id: root

    readonly property var al: {
        var _ = alarmasModel.revision
        var a = alarmasModel.obtenerAlarma(Navegacion.alarmaActivaId)
        if (!a || a.alarmaId === undefined)
            return alarmasModel.alarmaPrioritaria()
        return a
    }
    readonly property int prio: al.prioridadOriginal !== undefined ? al.prioridadOriginal : 2
    readonly property bool estaReconocida: al.reconocida === true
    readonly property bool estaActiva: al.activa === true

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Estilo.margen
        spacing: Estilo.espacio

        Tarjeta {
            Layout.fillWidth: true
            Layout.fillHeight: true
            nivel: root.estaActiva ? (root.prio === 2 ? 2 : (root.prio === 1 ? 1 : 3)) : 0
            relleno: Estilo.sz(24)

            Flickable {
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                contentHeight: colDet.implicitHeight
                boundsBehavior: Flickable.StopAtBounds

                ColumnLayout {
                    id: colDet
                    width: parent.width
                    spacing: Estilo.sz(14)

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: Estilo.sz(12)
                        Text {
                            text: "⚠ " + (root.al.titulo || "Sin alarma seleccionada")
                            Layout.fillWidth: true
                            wrapMode: Text.WordWrap
                            font { pixelSize: Estilo.fs(34); bold: true }
                            color: root.prio === 2 ? Estilo.rojo : Estilo.texto
                        }
                        Rectangle {
                            visible: root.estaReconocida && root.estaActiva
                            implicitWidth: recTxt.implicitWidth + Estilo.sz(22)
                            implicitHeight: Math.max(30, Estilo.sz(38))
                            radius: height / 2
                            color: Estilo.oscuro
                            Text {
                                id: recTxt
                                anchors.centerIn: parent
                                text: "✓ Reconocida"
                                font { pixelSize: Estilo.fs(17); bold: true }
                                color: "white"
                            }
                        }
                    }

                    Text {
                        visible: root.al.alarmaId !== undefined
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        lineHeight: 1.35
                        font.pixelSize: Estilo.fs(24)
                        color: Estilo.texto
                        text: "Dónde: " + (root.al.invernNombre || "") + " · desde las " + (root.al.hora || "")
                            + "\nCausa: " + (root.al.causa || "")
                            + "\nConsecuencia: " + (root.al.consecuencia || "")
                    }

                    Text {
                        visible: root.al.pasos !== undefined && root.al.pasos.length > 0
                        text: "Qué hacer"
                        Layout.topMargin: Estilo.sz(10)
                        font { pixelSize: Estilo.fs(25); bold: true }
                        color: Estilo.texto
                    }

                    Repeater {
                        model: root.al.pasos || []
                        Text {
                            text: (index + 1) + ". " + modelData
                            Layout.fillWidth: true
                            wrapMode: Text.WordWrap
                            font { pixelSize: Estilo.fs(23); bold: true }
                            color: Estilo.texto
                        }
                    }

                    Text {
                        visible: root.estaReconocida && root.estaActiva
                        Layout.topMargin: Estilo.sz(8)
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        font.pixelSize: Estilo.fs(18)
                        color: Estilo.textoSuave
                        text: "Nota: esta alarma ha sido reconocida (silenciada) por "
                              + (root.al.reconocidaPor || "") + ", pero sigue activa hasta que ejecutes la acción."
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Item { Layout.fillWidth: true }
                Boton {
                    text: "← Volver a alarmas"
                    fondo: "transparent"
                    colorBorde: Estilo.texto
                    implicitHeight: Math.max(36, Estilo.sz(46))
                    font.pixelSize: Estilo.fs(18)
                    onClicked: Navegacion.ir(3)
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Estilo.espacio

            Boton {
                text: root.estaReconocida
                      ? ("Reconocida (" + (root.al.reconocidaPor || "") + ")")
                      : "Reconocer (silenciar)"
                enabled: root.estaActiva && !root.estaReconocida
                fondo: Estilo.tarjeta
                colorBorde: Estilo.texto
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                implicitHeight: Math.max(54, Estilo.sz(88))
                font.pixelSize: Estilo.fs(22)
                onClicked: controlador.reconocerAlarma(root.al.alarmaId)
            }
            Boton {
                text: root.al.accionTexto || "Ejecutar acción"
                enabled: root.estaActiva
                fondo: Estilo.azul
                texto: "white"
                Layout.fillWidth: true
                Layout.preferredWidth: 1
                implicitHeight: Math.max(54, Estilo.sz(88))
                font.pixelSize: Estilo.fs(22)
                onClicked: Navegacion.confirmarAlarma(root.al.alarmaId)
            }
        }
    }
}
