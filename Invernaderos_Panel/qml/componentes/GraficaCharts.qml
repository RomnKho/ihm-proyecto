import QtQuick
import QtQuick.Layouts
import QtCharts
import "../estilo"

Tarjeta {
    id: g
    property var datos: []
    property real minY: 0
    property real maxY: 100
    property bool autoEscala: true
    property var etiquetas: ["Ayer", "Mediodía", "Ahora"]
    property var seriesRef: []
    property bool listo: false

    relleno: Estilo.sz(14)
    separacion: Estilo.sz(4)

    function pintar() {
        if (!listo || !datos || datos.length === 0)
            return

        if (seriesRef.length !== datos.length) {
            cv.removeAllSeries()
            var nuevas = []
            for (var i = 0; i < datos.length; ++i) {
                var s = cv.createSeries(ChartView.SeriesTypeLine, "Inv. " + (i + 1), ejeX, ejeY)
                s.color = Estilo.serie[i % Estilo.serie.length]
                s.width = Math.max(2, Estilo.sz(3))
                s.style = [Qt.SolidLine, Qt.DashLine, Qt.DotLine][i % 3]
                nuevas.push(s)
            }
            seriesRef = nuevas
        }

        var maxLen = 1
        var lo = Number.POSITIVE_INFINITY
        var hi = Number.NEGATIVE_INFINITY

        for (var k = 0; k < datos.length; ++k) {
            var arr = datos[k]
            var ser = seriesRef[k]
            ser.clear()
            if (!arr || arr.length === 0) continue
            if (arr.length - 1 > maxLen) maxLen = arr.length - 1
            for (var x = 0; x < arr.length; ++x) {
                var y = arr[x]
                ser.append(x, y)
                if (y < lo) lo = y
                if (y > hi) hi = y
            }
        }

        ejeX.min = 0
        ejeX.max = maxLen

        if (autoEscala && isFinite(lo) && isFinite(hi)) {
            var margen = Math.max(2, (hi - lo) * 0.16)
            ejeY.min = Math.max(minY, Math.floor(lo - margen))
            ejeY.max = Math.min(maxY, Math.ceil(hi + margen))
            if (ejeY.max <= ejeY.min) {
                ejeY.min = minY
                ejeY.max = maxY
            }
        } else {
            ejeY.min = minY
            ejeY.max = maxY
        }
    }

    onDatosChanged: pintar()
    Component.onCompleted: {
        listo = true
        pintar()
    }

    ChartView {
        id: cv
        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.minimumWidth: 0
        Layout.minimumHeight: 80
        clip: true
        legend.visible: false
        antialiasing: true
        backgroundColor: "transparent"
        margins { left: 4; right: 10; top: 4; bottom: 4 }

        ValueAxis {
            id: ejeX
            min: 0
            max: 10
            labelsVisible: false
            gridVisible: false
            lineVisible: true
        }
        ValueAxis {
            id: ejeY
            min: g.minY
            max: g.maxY
            tickCount: 5
            labelFormat: "%.0f"
            labelsFont.pixelSize: Estilo.fs(13)
            labelsColor: Estilo.textoSuave
            gridLineColor: Qt.rgba(0, 0, 0, 0.12)
        }
    }

    RowLayout {
        Layout.fillWidth: true
        Layout.leftMargin: Estilo.sz(34)
        Layout.rightMargin: Estilo.sz(8)
        Text {
            text: g.etiquetas.length > 0 ? g.etiquetas[0] : ""
            font.pixelSize: Estilo.fs(13)
            color: Estilo.textoSuave
        }
        Item { Layout.fillWidth: true }
        Text {
            text: g.etiquetas.length > 1 ? g.etiquetas[1] : ""
            font.pixelSize: Estilo.fs(13)
            color: Estilo.textoSuave
        }
        Item { Layout.fillWidth: true }
        Text {
            text: g.etiquetas.length > 2 ? g.etiquetas[2] : ""
            font.pixelSize: Estilo.fs(13)
            color: Estilo.textoSuave
        }
    }
}
