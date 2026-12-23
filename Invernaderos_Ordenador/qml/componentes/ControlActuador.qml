import QtQuick
import QtQuick.Layouts
import "../estilo"

// Tarjeta de un actuador: estado, Auto/Manual, parametro (siempre visible, deshabilitado en auto) y boton de accion
Tarjeta {
    id: c
    property string estado: ""
    property string accion: ""
    property bool manual: false
    property bool enAlerta: false

    // Configuracion del parametro (temperatura, tiempo, %)
    property string paramLabel: ""
    property string paramUnidad: ""
    property int paramValor: 0
    property int paramMin: 0
    property int paramMax: 100
    property int paramPaso: 1

    property int invRef: 1
    property int borrador: -1
    readonly property int mostrado: borrador >= 0 ? borrador : paramValor
    onInvRefChanged: borrador = -1
    onManualChanged: if (!manual) borrador = -1
    readonly property bool pendiente: manual && borrador >= 0 && borrador !== paramValor
    signal guardar(int valorParam)

    signal cambiarModo(bool esManual)
    signal accionar(int valorParam)

    nivel: enAlerta ? 1 : 0
    separacion: Estilo.compacto ? 4 : Estilo.sz(10)
    relleno: Estilo.compacto ? 8 : Estilo.sz(18)

    RowLayout {
        Layout.fillWidth: true
        spacing: Estilo.sz(8)
        Text {
            text: "Estado"
            Layout.fillWidth: true
            font.pixelSize: Estilo.fs(19)
            color: Estilo.textoSuave
        }
        Text {
            text: c.estado
            elide: Text.ElideRight
            font { pixelSize: Estilo.fs(20); bold: true }
            color: c.enAlerta ? Estilo.rojo : Estilo.texto
        }
    }
    RowLayout {
        Layout.fillWidth: true
        spacing: Estilo.sz(10)
        Boton {
            text: c.manual ? "Auto" : "✓ Auto"
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            implicitHeight: Math.max(38, Estilo.sz(48))
            fondo: c.manual ? Estilo.boton : Estilo.verde
            texto: c.manual ? Estilo.texto : "white"
            onClicked: c.cambiarModo(false)
        }
        Boton {
            text: c.manual ? "✓ Manual" : "Manual"
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            implicitHeight: Math.max(38, Estilo.sz(48))
            fondo: c.manual ? Estilo.verde : Estilo.boton
            texto: c.manual ? "white" : Estilo.texto
            onClicked: c.cambiarModo(true)
        }
    }

    // Siempre visible; en modo automatico se muestra en gris y deshabilitado (igual que el boton de accion)
    Binding { target: ajuste; property: "valor"; value: c.mostrado }
    Ajuste {
        id: ajuste
        aplicado: c.paramValor
        visible: c.paramLabel !== ""
        enabled: c.manual
        texto: Estilo.compacto ? "" : c.paramLabel
        unidad: c.paramUnidad
        valor: c.mostrado
        min: c.paramMin
        max: c.paramMax
        paso: c.paramPaso
        onModificado: (v) => c.borrador = v
    }

    Boton {
        text: c.pendiente ? "Guardar cambios" : c.accion
        enabled: c.manual
        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.minimumHeight: Math.max(42, Estilo.sz(54))
        fondo: enabled ? Estilo.azul : Estilo.boton
        texto: enabled ? "white" : Estilo.texto
        onClicked: c.pendiente ? c.guardar(c.mostrado) : c.accionar(c.mostrado)
    }
}
