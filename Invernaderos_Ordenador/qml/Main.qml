import QtQuick
import QtQuick.Controls
import QtQuick.Window
import "estilo"

ApplicationWindow {
    id: mainWin
    visible: true
    width: Math.min(1440, Screen.desktopAvailableWidth - 80)
    height: Math.min(860, Screen.desktopAvailableHeight - 80)
    minimumWidth: 1024
    minimumHeight: 620
    title: "Invernaderos — Panel de Control"
    color: Estilo.fondo

    function sincronizarEscala() {
        Estilo.anchoVentana = width
        Estilo.altoVentana = height
    }
    onWidthChanged: sincronizarEscala()
    onHeightChanged: sincronizarEscala()
    Component.onCompleted: sincronizarEscala()

    onClosing: Qt.quit()

    Connections {
        target: controlador
        function onMensajeUsuario(texto, esError) {
            Navegacion.mostrarToast(texto, esError)
        }
    }

    PantallaPin {
        anchors.fill: parent
        visible: controlador.usuarioRol === ""
    }

    Loader {
        anchors.fill: parent
        active: controlador.usuarioRol !== ""
        source: "Aplicacion.qml"
    }

    VentanaSimuladorAlarmas {
        id: winSim
        visible: Navegacion.mostrarSimulador
        x: Math.max(0, Math.min(Screen.desktopAvailableWidth - width, mainWin.x + mainWin.width - width + 40))
        y: Math.max(40, mainWin.y + 40)
    }
}
