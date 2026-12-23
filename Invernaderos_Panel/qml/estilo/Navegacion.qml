pragma Singleton
import QtQuick

QtObject {
    property int seccion: 0
    property int seccionAnterior: 0
    property int inv: 0

    property int alarmaActivaId: -1
    property int confirmAlarmaId: -1
    property int confirmInvId: 1
    property string confirmActuador: ""
    property int confirmParam: -1
    property int confirmSector: -1

    property bool menuAbierto: false
    property bool mostrarSimulador: false

    property string toastTexto: ""
    property bool toastError: false
    property int toastVersion: 0

    property bool puedeActuar: true
    signal accesoDenegado()

    function ir(s, i) {
        if (!puedeActuar && (s === 2 || s === 6 || s === 7)) {
            menuAbierto = false
            accesoDenegado()
            return
        }
        if (s !== seccion)
            seccionAnterior = seccion
        seccion = s
        if (i !== undefined)
            inv = i
        menuAbierto = false
    }

    function abrirAlarma(alarmaId, invId) {
        if (seccion !== 4)
            seccionAnterior = seccion
        alarmaActivaId = alarmaId
        if (invId !== undefined && invId >= 1 && invId <= 3)
            inv = invId
        seccion = 4
        menuAbierto = false
    }

    function confirmarAlarma(alarmaId) {
        if (!puedeActuar) { accesoDenegado(); return }
        seccionAnterior = seccion
        confirmAlarmaId = alarmaId
        confirmActuador = ""
        confirmParam = -1
        confirmSector = -1
        seccion = 5
    }

    function confirmarActuador(invId, actuador, valorParam) {
        seccionAnterior = seccion
        confirmAlarmaId = -1
        confirmInvId = invId
        confirmActuador = actuador
        confirmParam = (valorParam !== undefined) ? valorParam : -1
        confirmSector = -1
        seccion = 5
    }

    function volver() {
        seccion = (seccionAnterior === 5 ? 0 : seccionAnterior)
    }

    function reiniciar() {
        seccion = 0
        seccionAnterior = 0
        inv = 0
        alarmaActivaId = -1
        confirmAlarmaId = -1
        confirmActuador = ""
        confirmParam = -1
        confirmSector = -1
        menuAbierto = false
    }

    function mostrarToast(texto, esError) {
        toastTexto = texto
        toastError = !!esError
        toastVersion++
    }
}
