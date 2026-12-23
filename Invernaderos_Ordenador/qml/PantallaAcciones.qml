import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"
import "componentes"

Item {
    id: root
    readonly property int inv: Math.max(1, Navegacion.inv)
    readonly property var est: {
        var _d = controlador.versionDatos
        var _a = alarmasModel.revision
        return controlador.estadoActuadores(inv)
    }

    Item {
        anchors.fill: parent

        Item {
            width: root.width
            height: root.height

            GridLayout {
                id: gridAcc
                anchors.fill: parent
                anchors.margins: Estilo.compacto ? 8 : Estilo.margen
                columns: root.width < 980 ? 2 : 3
                columnSpacing: Estilo.compacto ? 8 : Estilo.espacio
                rowSpacing: Estilo.compacto ? 8 : Estilo.espacio

                Tarjeta {
                    relleno: Estilo.compacto ? 8 : Estilo.sz(18)
                    titulo: "Cambiar modo"
                    Layout.minimumHeight: Estilo.compacto ? 0 : Estilo.sz(220)
                    separacion: Estilo.sz(10)

                    RowLayout {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        spacing: Estilo.sz(10)
                        Boton {
                            text: "Todo a automático"
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            onClicked: controlador.ponerTodoAuto(root.inv)
                        }
                        Boton {
                            text: "Config."
                            fondo: Estilo.oscuro
                            texto: "white"
                            Layout.preferredWidth: Math.max(82, Estilo.sz(120))
                            Layout.fillHeight: true
                            onClicked: Navegacion.ir(6, root.inv)
                        }
                    }
                    Boton {
                        text: "Todo a manual"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: controlador.ponerTodoManual(root.inv)
                    }
                }

                ControlActuador {
                    titulo: "Ventanas cenitales"
                    estado: root.est.ventanasEstado
                    accion: root.est.ventanasAccion
                    manual: root.est.ventanasManual
                    enAlerta: root.est.ventanasAlerta
                    paramLabel: "Apertura objetivo"
                    paramUnidad: "%"
                    paramValor: root.est.ventanasParam || 100
                    paramMin: 10; paramMax: 100; paramPaso: 10
                    Layout.minimumHeight: Estilo.compacto ? 0 : Estilo.sz(220)
                    invRef: root.inv
                    onCambiarModo: (esMan) => controlador.cambiarModoActuador(root.inv, "ventanas", esMan)
                    onAccionar: (val) => Navegacion.confirmarActuador(root.inv, "ventanas", val)
                    onGuardar: (val) => Navegacion.confirmarActuador(root.inv, "guardar:ventanas", val)
                }

                ControlActuador {
                    titulo: "Malla de sombreo"
                    estado: root.est.mallaEstado
                    accion: root.est.mallaAccion
                    manual: root.est.mallaManual
                    enAlerta: root.est.mallaAlerta
                    paramLabel: "Extensión objetivo"
                    paramUnidad: "%"
                    paramValor: root.est.mallaParam || 100
                    paramMin: 10; paramMax: 100; paramPaso: 10
                    Layout.minimumHeight: Estilo.compacto ? 0 : Estilo.sz(220)
                    invRef: root.inv
                    onCambiarModo: (esMan) => controlador.cambiarModoActuador(root.inv, "malla", esMan)
                    onAccionar: (val) => Navegacion.confirmarActuador(root.inv, "malla", val)
                    onGuardar: (val) => Navegacion.confirmarActuador(root.inv, "guardar:malla", val)
                }

                ControlActuador {
                    titulo: "Calefacción"
                    estado: root.est.calefEstado
                    accion: root.est.calefAccion
                    manual: root.est.calefManual
                    enAlerta: root.est.calefAlerta
                    paramLabel: "Temperatura objetivo"
                    paramUnidad: "°C"
                    paramValor: root.est.calefParam || 22
                    paramMin: 10; paramMax: 35; paramPaso: 1
                    Layout.minimumHeight: Estilo.compacto ? 0 : Estilo.sz(220)
                    invRef: root.inv
                    onCambiarModo: (esMan) => controlador.cambiarModoActuador(root.inv, "calefaccion", esMan)
                    onAccionar: (val) => Navegacion.confirmarActuador(root.inv, "calefaccion", val)
                    onGuardar: (val) => Navegacion.confirmarActuador(root.inv, "guardar:calefaccion", val)
                }

                ControlActuador {
                    titulo: "Riego sectores 1–6"
                    estado: root.est.riegoEstado
                    accion: root.est.riegoAccion
                    manual: root.est.riegoManual
                    enAlerta: root.est.riegoAlerta
                    paramLabel: "Duración del riego"
                    paramUnidad: "min"
                    paramValor: root.est.riegoParam || 20
                    paramMin: 5; paramMax: 120; paramPaso: 5
                    Layout.minimumHeight: Estilo.compacto ? 0 : Estilo.sz(220)
                    invRef: root.inv
                    onCambiarModo: (esMan) => controlador.cambiarModoActuador(root.inv, "riego", esMan)
                    onAccionar: (val) => Navegacion.confirmarActuador(root.inv, "riego", val)
                    onGuardar: (val) => Navegacion.confirmarActuador(root.inv, "guardar:riego", val)
                }

                Tarjeta {
                    relleno: Estilo.compacto ? 8 : Estilo.sz(18)
                    titulo: "Estado bombas y válvulas"
                    nivel: root.est.bombaAlerta ? 1 : 0
                    Layout.minimumHeight: Estilo.compacto ? 0 : Estilo.sz(220)
                    separacion: Estilo.sz(10)

                    Text {
                        readonly property var e: { var _d = controlador.versionDatos; return controlador.estadoEsquema(root.inv) }
                        id: resumen
                        text: e.bombaAveriada ? "⚠ Bomba averiada" : e.bombaEnMarcha ? "Bomba en marcha · " + e.bombaPotenciaPct + " %" : "Bomba parada"
                        font { pixelSize: Estilo.fs(20); bold: true }
                        color: e.bombaAveriada ? Estilo.rojo : Estilo.texto
                    }
                    GridLayout {
                        columns: 3
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Repeater {
                            model: resumen.e.valvulas || []
                            Rectangle {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                Layout.minimumHeight: Estilo.sz(40)
                                radius: 6
                                color: modelData.nivel === 1 ? Estilo.rojo : modelData.nivel === 3 ? Estilo.amarillo : modelData.abierta ? Estilo.verdeOk : Estilo.gris
                                Text {
                                    anchors.centerIn: parent
                                    text: "V" + modelData.numero + (modelData.nivel > 0 ? " ⚠" : modelData.abierta ? " 💧" : "")
                                    font { pixelSize: Estilo.fs(17); bold: true }
                                    color: modelData.nivel === 3 ? Estilo.texto : "white"
                                }
                            }
                        }
                    }
                    Boton {
                        text: "Abrir esquema"
                        Layout.fillWidth: true
                        implicitHeight: Math.max(44, Estilo.sz(58))
                        fondo: Estilo.azul
                        texto: "white"
                        onClicked: Navegacion.ir(7, root.inv)
                    }
                }
            }
        }
    }
}
