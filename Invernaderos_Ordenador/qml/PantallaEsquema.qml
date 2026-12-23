import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Shapes
import "estilo"
import "componentes"

Item {
    id: root
    readonly property int inv: Math.max(1, Navegacion.inv)
    property int sectorSel: 0
    property bool mostrarPanelBomba: false

    // Valores de ajuste en el panel lateral
    property int draftAperturaValv: 100
    property int draftPotenciaBomba: 100
    property string tipoConfirmacion: "" // "abrirValv" | "cerrarValv" | "encenderBomba" | "pararBomba" | "rearmarBomba"

    readonly property var esq: {
        var _d = controlador.versionDatos
        var _a = alarmasModel.revision
        return controlador.estadoEsquema(inv)
    }
    readonly property var valvSel: (esq.valvulas && sectorSel < esq.valvulas.length)
                                   ? esq.valvulas[sectorSel] : ({})

    onSectorSelChanged: {
        if (valvSel && valvSel.aperturaPct !== undefined)
            draftAperturaValv = valvSel.aperturaPct
    }
    onInvChanged: {
        Qt.callLater(function() {
            draftAperturaValv = valvSel.aperturaPct || 100
            draftPotenciaBomba = esq.bombaPotenciaPct || 100
        })
        mostrarPanelBomba = false
        sectorSel = esq.sectorSugerido !== undefined ? esq.sectorSugerido : 0
        if (esq.bombaPotenciaPct !== undefined)
            draftPotenciaBomba = esq.bombaPotenciaPct
    }
    Connections {
        target: alarmasModel
        function onAlarmasCambiadas() {
            if (esq.sectorSugerido !== undefined)
                root.sectorSel = esq.sectorSugerido
        }
    }

    function colorValvula(v) {
        if (v.nivel === 1) return Estilo.rojo
        if (v.nivel === 3) return Estilo.amarillo
        return v.abierta ? Estilo.verdeOk : Estilo.gris
    }
    function textoColor(v) {
        return v.nivel === 3 ? Estilo.texto : "white"
    }

    readonly property bool pendValv: !!valvSel.manual && !valvSel.atascada && draftAperturaValv !== valvSel.aperturaPct
    readonly property bool pendBomba: !!esq.bombaManual && !esq.bombaAveriada && draftPotenciaBomba !== esq.bombaPotenciaPct

    readonly property bool hayCaudal: !!esq.bombaEnMarcha && !esq.bombaAveriada
    readonly property color colTubo: hayCaudal ? Estilo.tuberia : Estilo.gris
    readonly property bool modoHorizontal: width >= 1060

    GridLayout {
        anchors.fill: parent
        anchors.margins: Estilo.margen
        columns: root.modoHorizontal ? 2 : 1
        columnSpacing: Estilo.espacio
        rowSpacing: Estilo.espacio

        Item {
            id: zonaEsq
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: root.modoHorizontal ? 3 : 1
            Layout.preferredHeight: root.modoHorizontal ? 1 : 2
            Layout.minimumWidth: 400
            Layout.minimumHeight: 300

            Rectangle {
                id: bomba
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(parent.width, Estilo.sz(440))
                height: parent.height * 0.17
                radius: 10
                color: "white"
                border.width: root.mostrarPanelBomba ? 6 : 3
                border.color: root.esq.bombaAveriada ? Estilo.rojo : root.esq.bombaEnMarcha ? Estilo.verdeOk : Estilo.gris
                Text {
                    anchors.centerIn: parent
                    text: "Bomba principal\n" + (root.esq.bombaAveriada ? "⚠ AVERÍA" : root.pendBomba ? root.draftPotenciaBomba + " % (sin guardar)" : root.esq.bombaEnMarcha ? "En marcha · " + (root.esq.bombaPotenciaPct || 100) + " %" : "Parada")
                    horizontalAlignment: Text.AlignHCenter
                    font { pixelSize: Estilo.fs(21); bold: true }
                    color: Estilo.texto
                }
                TapHandler { onTapped: { root.mostrarPanelBomba = true; root.draftPotenciaBomba = root.esq.bombaPotenciaPct || 100 } }
            }
            Rectangle { x: parent.width / 2 - 5; y: bomba.height; width: 10; height: parent.height * 0.09; color: root.colTubo }
            Rectangle { id: tubo; x: parent.width / 12 - 5; y: parent.height * 0.26; width: parent.width * 5 / 6 + 10; height: 10; color: root.colTubo }
            Row {
                anchors { left: parent.left; right: parent.right; top: tubo.bottom; bottom: parent.bottom }
                Repeater {
                    model: root.esq.valvulas || []
                    Item {
                        width: parent.width / 6
                        height: parent.height
                        readonly property color colEst: root.colorValvula(modelData)
                        readonly property bool previa: root.sectorSel === index && root.pendValv
                        readonly property int pct: previa ? root.draftAperturaValv : (modelData.abierta ? modelData.aperturaPct : 0)
                        Rectangle { anchors.horizontalCenter: parent.horizontalCenter; width: 10; height: tarjetaV.y; color: root.hayCaudal ? colEst : Estilo.gris }
                        Rectangle {
                            id: tarjetaV
                            x: 4; y: parent.height * 0.08
                            width: parent.width - 8
                            height: parent.height - y
                            radius: 10
                            color: "white"
                            border.width: !root.mostrarPanelBomba && root.sectorSel === index ? 7 : 3
                            border.color: colEst
                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 10
                                Text { text: "V" + modelData.numero + " · S" + modelData.numero; font { pixelSize: Estilo.fs(18); bold: true } }
                                Rectangle {
                                    Layout.fillWidth: true
                                    implicitHeight: estadoTxt.implicitHeight + 8
                                    radius: 5
                                    color: colEst
                                    Text { id: estadoTxt; anchors.centerIn: parent; width: parent.width - 4; wrapMode: Text.WordWrap; horizontalAlignment: Text.AlignHCenter; text: modelData.estadoValvula; color: root.textoColor(modelData); font { pixelSize: Estilo.fs(14); bold: true } }
                                }
                                Item { Layout.fillHeight: true }
                                Text { text: "Apertura " + pct + " %" + (previa ? "\n(sin guardar)" : ""); font { pixelSize: Estilo.fs(15); bold: true } }
                                Rectangle {
                                    Layout.fillWidth: true
                                    implicitHeight: 14
                                    radius: 7
                                    color: "#D0D0D0"
                                    Rectangle { height: parent.height; radius: 7; width: parent.width * pct / 100; color: colEst }
                                }
                                Text { text: "Suelo " + String(modelData.suelo).replace("Humedad suelo ", ""); Layout.fillWidth: true; wrapMode: Text.WordWrap; font.pixelSize: Estilo.fs(14) }
                            }
                            TapHandler { onTapped: { root.mostrarPanelBomba = false; root.sectorSel = index } }
                        }
                    }
                }
            }
        }

        Tarjeta {
            Layout.fillWidth: true
            Layout.fillHeight: root.modoHorizontal
            Layout.preferredWidth: root.modoHorizontal ? 1 : 1
            Layout.minimumWidth: root.modoHorizontal ? Estilo.sz(300) : 0
            Layout.maximumWidth: root.modoHorizontal ? Estilo.sz(410) : 9999
            titulo: root.mostrarPanelBomba
                    ? ("Bomba principal · Inv. " + root.inv)
                    : ("Válvula sector " + (root.sectorSel + 1))
            nivel: root.mostrarPanelBomba
                   ? (root.esq.bombaAveriada ? 1 : 0)
                   : (root.valvSel.nivel || 0)
            separacion: Estilo.sz(10)

            // PANEL BOMBA PRINCIPAL
            ColumnLayout {
                visible: root.mostrarPanelBomba
                Layout.fillWidth: true
                spacing: Estilo.sz(10)
                Fila {
                    nombre: "Estado"
                    valor: root.esq.bombaAveriada ? "Avería térmica"
                         : (root.esq.bombaEnMarcha ? ("En marcha (" + (root.esq.bombaPotenciaPct || 100) + " %)") : "Parada")
                }
                Fila {
                    nombre: "Presión"
                    valor: root.esq.bombaAveriada ? "0,0 bar"
                         : (root.esq.bombaEnMarcha ? "3,2 bar" : "0,4 bar")
                }
                Fila {
                    nombre: "Modo"
                    valor: root.esq.bombaManual ? "Manual" : "Automático"
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: Estilo.sz(8)
                    Boton {
                        text: "Auto"
                        implicitHeight: Math.max(38, Estilo.sz(48))
                        font.pixelSize: Estilo.fs(18)
                        Layout.fillWidth: true
                        fondo: root.esq.bombaManual ? Estilo.boton : Estilo.verde
                        texto: root.esq.bombaManual ? Estilo.texto : "white"
                        onClicked: controlador.cambiarModoBomba(root.inv, false)
                    }
                    Boton {
                        text: "Manual"
                        implicitHeight: Math.max(38, Estilo.sz(48))
                        font.pixelSize: Estilo.fs(18)
                        Layout.fillWidth: true
                        fondo: root.esq.bombaManual ? Estilo.verde : Estilo.boton
                        texto: root.esq.bombaManual ? "white" : Estilo.texto
                        onClicked: controlador.cambiarModoBomba(root.inv, true)
                    }
                }

                // Siempre visible; gris y deshabilitado en modo auto
                Binding { target: ajBomba; property: "valor"; value: root.draftPotenciaBomba }
                Ajuste {
                    id: ajBomba
                    aplicado: root.esq.bombaPotenciaPct || 100
                    enabled: !!root.esq.bombaManual && !root.esq.bombaAveriada
                    texto: "Funcionamiento (%)"
                    unidad: "%"
                    valor: root.draftPotenciaBomba
                    min: 10; max: 100; paso: 10
                    onModificado: (v) => root.draftPotenciaBomba = v
                }

                Boton {
                    visible: root.esq.bombaAveriada
                    text: "Rearmar bomba"
                    Layout.fillWidth: true
                    implicitHeight: Math.max(42, Estilo.sz(54))
                    font.pixelSize: Estilo.fs(19)
                    fondo: Estilo.oscuro
                    texto: "white"
                    onClicked: {
                        root.tipoConfirmacion = "rearmarBomba"
                        dialogoConfirmar.open()
                    }
                }

                Boton {
                    visible: !root.esq.bombaAveriada
                    enabled: !!root.esq.bombaManual
                    text: root.pendBomba ? "Guardar cambios" : root.esq.bombaEnMarcha ? "Parar bomba" : "Encender bomba"
                    Layout.fillWidth: true
                    implicitHeight: Math.max(42, Estilo.sz(54))
                    font.pixelSize: Estilo.fs(19)
                    fondo: enabled ? Estilo.azul : Estilo.boton
                    texto: enabled ? "white" : Estilo.texto
                    onClicked: {
                        root.tipoConfirmacion = root.pendBomba ? "encenderBomba" : root.esq.bombaEnMarcha ? "pararBomba" : "encenderBomba"
                        dialogoConfirmar.open()
                    }
                }

                Text {
                    text: "Pulsa cualquier válvula V1–V6 para inspeccionar su sector."
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    font.pixelSize: Estilo.fs(16)
                    color: Estilo.textoSuave
                }
            }

            // PANEL VALVULA
            ColumnLayout {
                visible: !root.mostrarPanelBomba
                Layout.fillWidth: true
                spacing: Estilo.sz(10)
                Fila { nombre: "Estado"; valor: root.valvSel.estadoSector || "Parado" }
                Fila { nombre: "Posición"; valor: root.valvSel.posicion || "Cerrada" }
                Fila { nombre: "Modo"; valor: root.valvSel.manual ? "Manual" : "Automático" }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: Estilo.sz(8)
                    Boton {
                        text: "Auto"
                        implicitHeight: Math.max(38, Estilo.sz(48))
                        font.pixelSize: Estilo.fs(18)
                        Layout.fillWidth: true
                        fondo: root.valvSel.manual ? Estilo.boton : Estilo.verde
                        texto: root.valvSel.manual ? Estilo.texto : "white"
                        onClicked: controlador.cambiarModoValvula(root.inv, root.sectorSel, false)
                    }
                    Boton {
                        text: "Manual"
                        implicitHeight: Math.max(38, Estilo.sz(48))
                        font.pixelSize: Estilo.fs(18)
                        Layout.fillWidth: true
                        fondo: root.valvSel.manual ? Estilo.verde : Estilo.boton
                        texto: root.valvSel.manual ? "white" : Estilo.texto
                        onClicked: controlador.cambiarModoValvula(root.inv, root.sectorSel, true)
                    }
                }

                // Siempre visible; gris y deshabilitado en modo auto
                Binding { target: ajValv; property: "valor"; value: root.draftAperturaValv }
                Ajuste {
                    id: ajValv
                    aplicado: root.valvSel.aperturaPct || 100
                    enabled: !!root.valvSel.manual
                    texto: "Apertura objetivo (%)"
                    unidad: "%"
                    valor: root.draftAperturaValv
                    min: 10; max: 100; paso: 10
                    onModificado: (v) => root.draftAperturaValv = v
                }

                Boton {
                    enabled: !!root.valvSel.manual
                    text: root.pendValv ? "Guardar cambios" : (root.valvSel.atascada || root.valvSel.abierta) ? "Cerrar válvula" : "Abrir válvula"
                    Layout.fillWidth: true
                    implicitHeight: Math.max(42, Estilo.sz(54))
                    font.pixelSize: Estilo.fs(19)
                    fondo: enabled ? Estilo.azul : Estilo.boton
                    texto: enabled ? "white" : Estilo.texto
                    onClicked: {
                        if (!root.pendValv && (root.valvSel.atascada || root.valvSel.abierta))
                            root.tipoConfirmacion = "cerrarValv"
                        else
                            root.tipoConfirmacion = "abrirValv"
                        dialogoConfirmar.open()
                    }
                }
            }

            Item { Layout.fillHeight: true }
        }
    }

    Popup {
        id: dialogoConfirmar
        anchors.centerIn: Overlay.overlay
        width: Math.min(root.width - 2 * Estilo.margen, Estilo.sz(900))
        height: Math.min(root.height - 2 * Estilo.margen, Estilo.sz(480))
        modal: true
        padding: 0
        closePolicy: Popup.NoAutoClose
        background: null

        PanelConfirmar {
            anchors.fill: parent
            pregunta: {
                if (root.tipoConfirmacion === "abrirValv")
                    return (root.pendValv ? "¿Guardar y abrir la válvula del sector " : "¿Abrir la válvula del sector ") + (root.sectorSel + 1) + " al " + root.draftAperturaValv + " % (Invernadero " + root.inv + ")?"
                if (root.tipoConfirmacion === "cerrarValv")
                    return "¿Cerrar la válvula del sector " + (root.sectorSel + 1) + " (Invernadero " + root.inv + ")?"
                if (root.tipoConfirmacion === "encenderBomba")
                    return (root.pendBomba ? "¿Guardar y poner la bomba principal al " : "¿Encender la bomba principal al ") + root.draftPotenciaBomba + " % (Invernadero " + root.inv + ")?"
                if (root.tipoConfirmacion === "pararBomba")
                    return "¿Parar la bomba principal (Invernadero " + root.inv + ")?"
                return "¿Rearmar la bomba principal (Invernadero " + root.inv + ")?"
            }
            consecuencias: {
                if (root.tipoConfirmacion === "abrirValv")
                    return [ "Se abrirá la válvula S" + (root.sectorSel + 1) + " al " + root.draftAperturaValv + " %",
                             "El sector pasará a manual (vuelve a automático a las 2 h)" ]
                if (root.tipoConfirmacion === "cerrarValv")
                    return root.valvSel.atascada
                        ? [ "Se cortará el agua del sector " + (root.sectorSel + 1),
                            "El sector no se regará hasta que se repare la válvula",
                            "La alarma quedará registrada como resuelta" ]
                        : [ "Se cortará el agua del sector " + (root.sectorSel + 1),
                            "La válvula pasará a manual (vuelve a automático a las 2 h)" ]
                if (root.tipoConfirmacion === "encenderBomba")
                    return [ "La bomba funcionará al " + root.draftPotenciaBomba + " % de potencia",
                             "Pasará a modo manual (vuelve a automático a las 2 h)" ]
                if (root.tipoConfirmacion === "pararBomba")
                    return [ "Se detendrá el bombeo de agua del invernadero",
                             "Pasará a modo manual (vuelve a automático a las 2 h)" ]
                return [ "Se restablecerá el circuito de bombeo",
                         "La alarma de avería quedará registrada como resuelta" ]
            }
            textoSi: {
                if (root.tipoConfirmacion === "abrirValv") return root.pendValv ? "Sí, guardar cambios" : "Sí, abrir válvula"
                if (root.tipoConfirmacion === "cerrarValv") return "Sí, cerrar"
                if (root.tipoConfirmacion === "encenderBomba") return root.pendBomba ? "Sí, guardar cambios" : "Sí, encender bomba"
                if (root.tipoConfirmacion === "pararBomba") return "Sí, parar bomba"
                return "Sí, rearmar bomba"
            }
            onCancelar: dialogoConfirmar.close()
            onAceptar: {
                if (root.tipoConfirmacion === "abrirValv")
                    controlador.abrirValvula(root.inv, root.sectorSel, root.draftAperturaValv)
                else if (root.tipoConfirmacion === "cerrarValv")
                    controlador.cerrarValvula(root.inv, root.sectorSel)
                else if (root.tipoConfirmacion === "encenderBomba")
                    controlador.accionarBomba(root.inv, true, root.draftPotenciaBomba)
                else if (root.tipoConfirmacion === "pararBomba")
                    controlador.accionarBomba(root.inv, false, root.draftPotenciaBomba)
                else if (root.tipoConfirmacion === "rearmarBomba")
                    controlador.resetearBomba(root.inv)
                dialogoConfirmar.close()
            }
        }
    }
}
