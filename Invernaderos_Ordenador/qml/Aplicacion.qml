import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"

Item {
    id: appRoot
    readonly property int s: Navegacion.seccion
    readonly property bool simple: s === 4 || s === 5
    readonly property bool porInv: s === 2 || s >= 6

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Cabecera {
            id: cab
            Layout.fillWidth: true
            titulo: ["Datos", "Históricos", "Acciones", "Registro de alarmas", "Alarma activa", "Confirmar acción", "Configuración", "Esquema hidráulico"][appRoot.s]
            modelo: (appRoot.s === 4 || appRoot.s === 5) ? []
                  : appRoot.porInv ? ["Inv. 1", "Inv. 2", "Inv. 3"]
                                   : ["Vista general", "Inv. 1", "Inv. 2", "Inv. 3"]
            base: appRoot.porInv ? 1 : 0
            alarma: !appRoot.simple
        }

        StackLayout {
            currentIndex: appRoot.s
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 0

            PantallaDatos { }
            PantallaHistoricos { }
            PantallaAcciones { }
            PantallaAlarmas { }
            PantallaAlarmaActiva { }
            PantallaConfirmar { }
            PantallaConfig { }
            PantallaEsquema { }
        }
    }

    Binding { target: Navegacion; property: "puedeActuar"; value: controlador.usuarioRol !== "Agricultor" }
    Connections { target: Navegacion; function onAccesoDenegado() { avisoPermiso.open() } }
    Popup {
        id: avisoPermiso
        anchors.centerIn: Overlay.overlay
        width: Math.min(appRoot.width * 0.85, Estilo.sz(620))
        modal: true
        padding: Estilo.sz(24)
        background: Rectangle { color: Estilo.tarjeta; radius: 10; border.width: 3; border.color: Estilo.texto }
        contentItem: ColumnLayout {
            spacing: Estilo.sz(16)
            Text {
                text: "🔒 Acceso restringido"
                font {
                    pixelSize: Estilo.fs(28)
                    bold: true
                }
                color: Estilo.texto }
            Text {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                font.pixelSize: Estilo.fs(21)
                color: Estilo.texto
                text: "Para este apartado se necesita una persona de Mantenimiento, un usuario con nivel suficiente para acceder. Avísele para que inicie sesión."
            }
            Boton { text: "Entendido"; Layout.fillWidth: true; implicitHeight: Math.max(48, Estilo.sz(60)); fondo: Estilo.oscuro; texto: "white"; onClicked: avisoPermiso.close() }
        }
    }

    // Menu lateral desplegable (hamburguesa)
    Drawer {
        id: drawerNav
        width: Math.min(appRoot.width * 0.7, Estilo.sz(320))
        height: appRoot.height
        edge: Qt.LeftEdge
        modal: true
        background: Rectangle {
            color: Estilo.barra
            border.width: 1
            border.color: Qt.rgba(0, 0, 0, 0.2)
        }

        Connections {
            target: Navegacion
            function onMenuAbiertoChanged() {
                if (Navegacion.menuAbierto) drawerNav.open()
                else drawerNav.close()
            }
        }
        onClosed: Navegacion.menuAbierto = false

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: Estilo.margen
            spacing: Estilo.sz(12)

            RowLayout {
                Layout.fillWidth: true
                Text {
                    text: "Menú"
                    Layout.fillWidth: true
                    font { pixelSize: Estilo.fs(28); bold: true }
                    color: Estilo.texto
                }
                Boton {
                    text: "✕"
                    implicitWidth: Estilo.sz(44)
                    implicitHeight: Estilo.sz(44)
                    fondo: "transparent"
                    onClicked: drawerNav.close()
                }
            }

            Rectangle { Layout.fillWidth: true; height: 2; color: Qt.rgba(0, 0, 0, 0.15) }

            Repeater {
                model: ["Datos", "Históricos", "Acciones", "Alarmas"]
                Boton {
                    readonly property bool activa: index === (Navegacion.seccion >= 6 ? 2 : Navegacion.seccion)
                    readonly property bool esAlarmas: index === 3
                    readonly property int nAct: alarmasModel.totalActivas
                    text: index === 2 && !Navegacion.puedeActuar ? "🔒 Acciones" : esAlarmas && nAct > 0 ? (modelData + " (" + nAct + ")") : modelData
                    Layout.fillWidth: true
                    implicitHeight: Math.max(48, Estilo.sz(62))
                    fondo: activa ? Estilo.oscuro
                         : (esAlarmas && alarmasModel.totalSinReconocer > 0 ? Qt.rgba(0.70, 0.15, 0.12, 0.22) : Estilo.tarjeta)
                    texto: activa ? "white" : Estilo.texto
                    font.pixelSize: Estilo.fs(22)
                    onClicked: {
                        Navegacion.ir(index, index === 2 ? Math.max(Navegacion.inv, 1) : undefined)
                        drawerNav.close()
                    }
                }
            }

            Item { Layout.fillHeight: true }

            Rectangle {
                Layout.fillWidth: true
                implicitHeight: Math.max(44, Estilo.sz(54))
                radius: Estilo.sz(8)
                color: "transparent"
                border.width: 1
                border.color: Qt.rgba(0, 0, 0, 0.28)

                Text {
                    anchors.centerIn: parent
                    width: parent.width - Estilo.sz(16)
                    horizontalAlignment: Text.AlignHCenter
                    elide: Text.ElideRight
                    text: "Usuario: " + controlador.usuarioRol
                    font { pixelSize: Estilo.fs(19); bold: true }
                    color: Estilo.textoSuave
                }
            }

            Boton {
                text: "Cerrar sesión"
                Layout.fillWidth: true
                implicitHeight: Math.max(44, Estilo.sz(54))
                fondo: Estilo.tarjeta
                texto: Estilo.texto
                font.pixelSize: Estilo.fs(19)
                onClicked: {
                    drawerNav.close()
                    controlador.cerrarSesion()
                    Navegacion.reiniciar()
                }
            }
        }
    }

    Rectangle {
        id: toast
        visible: opacity > 0
        opacity: 0
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: Estilo.sz(28)
        width: Math.min(parent.width - 2 * Estilo.margen, toastTxt.implicitWidth + Estilo.sz(48))
        height: toastTxt.implicitHeight + Estilo.sz(22)
        radius: Estilo.sz(10)
        color: Navegacion.toastError ? Estilo.rojo : Estilo.oscuro
        z: 50

        Behavior on opacity { NumberAnimation { duration: 180 } }

        Text {
            id: toastTxt
            anchors.centerIn: parent
            width: Math.min(implicitWidth, appRoot.width - 4 * Estilo.margen)
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: Navegacion.toastTexto
            font { pixelSize: Estilo.fs(19); bold: true }
            color: "white"
        }

        Timer {
            id: toastTimer
            interval: 3200
            onTriggered: toast.opacity = 0
        }

        Connections {
            target: Navegacion
            function onToastVersionChanged() {
                if (Navegacion.toastTexto !== "") {
                    toast.opacity = 1
                    toastTimer.restart()
                }
            }
        }
    }
}
