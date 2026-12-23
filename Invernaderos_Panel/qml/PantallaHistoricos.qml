import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"
import "componentes"

Item {
    id: h
    property int rango: 0
    readonly property int inv: Navegacion.inv
    readonly property int vDatos: historicosModel.versionDatos
    readonly property int vCtrl: controlador.versionDatos

    readonly property var etiquetas: historicosModel.etiquetasTiempo(rango)
    readonly property var cfgInv: {
        var _ = vCtrl
        return controlador.obtenerConfig(Math.max(1, inv))
    }

    readonly property var serieTempInv: {
        var _ = vDatos
        return inv > 0 ? historicosModel.serieTempInv(inv, rango) : []
    }
    readonly property real tempActual: serieTempInv.length > 0 ? serieTempInv[serieTempInv.length - 1] : 0

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Estilo.margen
        spacing: Estilo.sz(12)

        RowLayout {
            Layout.fillWidth: true
            spacing: Estilo.sz(10)

            Repeater {
                model: ["24 h", "7 días", "30 días"]
                Boton {
                    text: modelData
                    Layout.preferredWidth: Math.max(88, Estilo.sz(130))
                    implicitHeight: Math.max(44, Estilo.sz(50))
                    fondo: h.rango === index ? Estilo.oscuro : "transparent"
                    texto: h.rango === index ? "white" : Estilo.texto
                    colorBorde: h.rango === index ? Estilo.oscuro : Estilo.texto
                    font.pixelSize: Estilo.fs(19)
                    onClicked: h.rango = index
                }
            }

            Rectangle {
                visible: h.inv === 0
                implicitWidth: leyRow.implicitWidth + Estilo.sz(30)
                implicitHeight: Math.max(44, Estilo.sz(50))
                radius: Estilo.sz(8)
                color: Estilo.tarjeta
                border { width: 2; color: Estilo.texto }
                Row {
                    id: leyRow
                    anchors.centerIn: parent
                    spacing: Estilo.sz(22)
                    Repeater {
                        model: ["— Inv. 1", "- - Inv. 2", "··· Inv. 3"]
                        Text {
                            text: modelData
                            color: Estilo.serie[index]
                            font { pixelSize: Estilo.fs(18); bold: true }
                        }
                    }
                }
            }

            Rectangle {
                visible: h.inv > 0
                implicitWidth: leyDet.implicitWidth + Estilo.sz(24)
                implicitHeight: Math.max(44, Estilo.sz(50))
                radius: Estilo.sz(8)
                color: Estilo.tarjeta
                border { width: 2; color: Estilo.texto }
                Row {
                    id: leyDet
                    anchors.centerIn: parent
                    spacing: Estilo.sz(18)
                    Text {
                        text: "- - Máx: " + h.cfgInv.tempMax + " °C"
                        color: Estilo.rojo
                        font { pixelSize: Estilo.fs(16); bold: true }
                    }
                    Text {
                        text: "- - Mín: " + h.cfgInv.tempMin + " °C / Suelo " + h.cfgInv.sueloMin + " %"
                        color: Estilo.azul
                        font { pixelSize: Estilo.fs(16); bold: true }
                    }
                }
            }

            Item { Layout.fillWidth: true }
        }

        // Vista general: 4 graficas con los 3 invernaderos
        GridLayout {
            visible: h.inv === 0
            columns: 2
            columnSpacing: Estilo.espacio
            rowSpacing: Estilo.espacio
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 0

            GraficaCharts {
                titulo: "Temperatura interior (°C)"
                minY: 0; maxY: 48
                etiquetas: h.etiquetas
                datos: { var _ = h.vDatos; return historicosModel.serieTempGeneral(h.rango) }
            }
            GraficaCharts {
                titulo: "Humedad interior (%)"
                minY: 0; maxY: 100
                etiquetas: h.etiquetas
                datos: { var _ = h.vDatos; return historicosModel.serieHumGeneral(h.rango) }
            }
            GraficaCharts {
                titulo: "Humedad del suelo media (%)"
                minY: 0; maxY: 100
                etiquetas: h.etiquetas
                datos: { var _ = h.vDatos; return historicosModel.serieSueloGeneral(h.rango) }
            }
            GraficaCharts {
                titulo: "Radiación (W/m²)"
                minY: 0; maxY: 1050
                etiquetas: h.etiquetas
                datos: { var _ = h.vDatos; return historicosModel.serieRadGeneral(h.rango) }
            }
        }

        // Detalle de un invernadero: temperatura + 6 sectores (cuadricula 3x2)
        ScrollView {
            id: detalle
            visible: h.inv > 0
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 0
            contentWidth: availableWidth
            clip: true
        ColumnLayout {
            width: detalle.availableWidth
            height: Math.max(detalle.availableHeight, 580)
            spacing: Estilo.espacio

            GraficaGraphs {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredHeight: 2
                Layout.minimumHeight: 180
                titulo: "Temperatura interior · umbral " + h.cfgInv.tempMin + "–" + h.cfgInv.tempMax
                        + " °C · actual " + controlador.fmtDecimal(h.tempActual) + " °C"
                minY: -2; maxY: 48
                umbral: h.cfgInv.tempMax
                umbralMin: h.cfgInv.tempMin
                etiquetas: h.etiquetas
                datos: h.serieTempInv
                trazo: (h.tempActual > h.cfgInv.tempMax || h.tempActual < h.cfgInv.tempMin)
                       ? Estilo.rojo : Estilo.serie[0]
            }

            GridLayout {
                columns: 3
                columnSpacing: Estilo.espacio
                rowSpacing: Estilo.espacio
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredHeight: 3
                Layout.minimumHeight: 380

                Repeater {
                    model: 6
                    GraficaGraphs {
                        readonly property var sd: {
                            var _ = h.vDatos
                            return h.inv > 0 ? historicosModel.serieSueloSector(h.inv, index, h.rango) : []
                        }
                        readonly property real ult: sd.length > 0 ? sd[sd.length - 1] : 0
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 180
                        titulo: "Humedad suelo sector " + (index + 1) + " · " + controlador.fmtDecimal(ult, 0) + " %"
                        minY: 0; maxY: 100
                        umbralMin: h.cfgInv.sueloMin
                        etiquetas: h.etiquetas
                        datos: sd
                        trazo: (ult > 75 || ult < h.cfgInv.sueloMin) ? Estilo.naranja : Estilo.serie[0]
                    }
                }
            }
        }
        }
    }
}
