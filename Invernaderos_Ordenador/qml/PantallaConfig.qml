import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"

Item {
    id: cfg
    readonly property int inv: Math.max(1, Navegacion.inv)

    property int draftTempMax: 30
    property int draftRadMax: 800
    property int draftTempMin: 15
    property int draftSueloMin: 35
    property string mensajeError: ""

    readonly property var franjas: {
        var _ = controlador.versionDatos
        return controlador.obtenerFranjas(inv)
    }

    function cargar() {
        var c = controlador.obtenerConfig(inv)
        draftTempMax = c.tempMax
        draftRadMax = c.radMax
        draftTempMin = c.tempMin
        draftSueloMin = c.sueloMin
        mensajeError = ""
    }

    onInvChanged: cargar()
    Component.onCompleted: cargar()

    ScrollView {
        anchors.fill: parent
        contentWidth: availableWidth
        clip: true

        ColumnLayout {
            width: cfg.width
            height: Math.max(implicitHeight, cfg.height)
            spacing: 0

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: Estilo.margen
                spacing: Estilo.espacio

                GridLayout {
                    Layout.fillWidth: true
                    columns: cfg.width < 1050 ? 1 : 3
                    columnSpacing: Estilo.espacio
                    rowSpacing: Estilo.espacio

                    Tarjeta {
                        titulo: "Ventanas"
                        Layout.fillHeight: false
                        Ajuste {
                            texto: "Abrir por encima de"
                            valor: cfg.draftTempMax
                            unidad: "°C"
                            min: 15; max: 45
                            onModificado: (v) => { cfg.draftTempMax = v; cfg.mensajeError = "" }
                        }
                    }
                    Tarjeta {
                        titulo: "Malla de sombreo"
                        Layout.fillHeight: false
                        Ajuste {
                            texto: "Extender con radiación mayor de"
                            valor: cfg.draftRadMax
                            unidad: "W/m²"
                            min: 300; max: 1000; paso: 50
                            onModificado: (v) => { cfg.draftRadMax = v; cfg.mensajeError = "" }
                        }
                    }
                    Tarjeta {
                        titulo: "Calefacción"
                        Layout.fillHeight: false
                        Ajuste {
                            texto: "Mantener por encima de"
                            valor: cfg.draftTempMin
                            unidad: "°C"
                            min: 0; max: 30
                            onModificado: (v) => { cfg.draftTempMin = v; cfg.mensajeError = "" }
                        }
                    }
                }

                Tarjeta {
                    titulo: "Riego y franjas horarias (Invernadero " + cfg.inv + ")"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: Estilo.sz(220)
                    separacion: Estilo.sz(10)

                    Ajuste {
                        texto: "Regar con humedad del suelo por debajo de"
                        valor: cfg.draftSueloMin
                        unidad: "%"
                        min: 0; max: 100; paso: 5
                        onModificado: (v) => { cfg.draftSueloMin = v; cfg.mensajeError = "" }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 70
                        clip: true
                        spacing: Estilo.sz(6)
                        model: cfg.franjas
                        ScrollBar.vertical: ScrollBar { }

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: Math.max(36, Estilo.sz(48))
                            radius: Estilo.sz(6)
                            color: "white"
                            border { width: 1; color: Qt.rgba(0, 0, 0, 0.2) }

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: Estilo.sz(12)
                                anchors.rightMargin: Estilo.sz(8)
                                Text {
                                    text: "🕒 Franja " + (index + 1) + ": " + modelData.texto
                                    Layout.fillWidth: true
                                    font.pixelSize: Estilo.fs(19)
                                    color: Estilo.texto
                                }
                                Boton {
                                    text: "Eliminar"
                                    fondo: Estilo.rojo
                                    texto: "white"
                                    implicitHeight: Math.max(28, Estilo.sz(36))
                                    font.pixelSize: Estilo.fs(15)
                                    onClicked: controlador.eliminarFranja(cfg.inv, modelData.indice)
                                }
                            }
                        }
                    }

                    Boton {
                        text: "+ Añadir franja horaria"
                        Layout.fillWidth: true
                        implicitHeight: Math.max(38, Estilo.sz(50))
                        onClicked: popupFranja.open()
                    }
                }

                Text {
                    visible: cfg.mensajeError !== ""
                    text: "⚠ " + cfg.mensajeError
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    font { pixelSize: Estilo.fs(19); bold: true }
                    color: Estilo.rojo
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: Estilo.espacio
                    Boton {
                        text: "Cancelar"
                        fondo: Estilo.rojo
                        texto: "white"
                        Layout.preferredWidth: Math.max(120, Estilo.sz(190))
                        implicitHeight: Math.max(44, Estilo.sz(64))
                        onClicked: {
                            cfg.cargar()
                            Navegacion.ir(2, cfg.inv)
                        }
                    }
                    Boton {
                        text: "Guardar y aplicar"
                        fondo: Estilo.oscuro
                        texto: "white"
                        Layout.preferredWidth: Math.max(170, Estilo.sz(260))
                        implicitHeight: Math.max(44, Estilo.sz(64))
                        onClicked: {
                            var r = controlador.guardarConfig(cfg.inv, cfg.draftTempMax,
                                cfg.draftRadMax, cfg.draftTempMin, cfg.draftSueloMin)
                            if (r.ok) {
                                cfg.mensajeError = ""
                                Navegacion.ir(2, cfg.inv)
                            } else {
                                cfg.mensajeError = r.error
                            }
                        }
                    }
                    Text {
                        text: "El control manual vuelve a automático a las 2 h."
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        font.pixelSize: Estilo.fs(18)
                        color: Estilo.textoSuave
                    }
                }
            }
        }
    }

    Popup {
        id: popupFranja
        anchors.centerIn: Overlay.overlay
        width: Math.min(cfg.width - 40, Estilo.sz(520))
        modal: true
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        padding: 0
        background: null

        Tarjeta {
            titulo: "Nueva franja horaria de riego"
            relleno: Estilo.sz(22)
            separacion: Estilo.sz(12)

            RowLayout {
                Layout.fillWidth: true
                spacing: Estilo.sz(12)
                Text { text: "Hora:"; font.pixelSize: Estilo.fs(20); Layout.preferredWidth: Estilo.sz(110) }
                SpinBox { id: spHora; from: 0; to: 23; value: 13; editable: true; Layout.fillWidth: true }
            }
            RowLayout {
                Layout.fillWidth: true
                spacing: Estilo.sz(12)
                Text { text: "Minuto:"; font.pixelSize: Estilo.fs(20); Layout.preferredWidth: Estilo.sz(110) }
                SpinBox { id: spMin; from: 0; to: 55; stepSize: 5; value: 0; editable: true; Layout.fillWidth: true }
            }
            RowLayout {
                Layout.fillWidth: true
                spacing: Estilo.sz(12)
                Text { text: "Duración:"; font.pixelSize: Estilo.fs(20); Layout.preferredWidth: Estilo.sz(110) }
                SpinBox { id: spDur; from: 5; to: 120; stepSize: 5; value: 20; editable: true; Layout.fillWidth: true }
                Text { text: "min"; font.pixelSize: Estilo.fs(19) }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: Estilo.sz(12)
                Boton {
                    text: "Cancelar"
                    fondo: Estilo.rojo
                    texto: "white"
                    Layout.fillWidth: true
                    onClicked: popupFranja.close()
                }
                Boton {
                    text: "Añadir"
                    fondo: Estilo.oscuro
                    texto: "white"
                    Layout.fillWidth: true
                    onClicked: {
                        controlador.anadirFranja(cfg.inv, spHora.value, spMin.value, spDur.value)
                        popupFranja.close()
                    }
                }
            }
        }
    }
}
