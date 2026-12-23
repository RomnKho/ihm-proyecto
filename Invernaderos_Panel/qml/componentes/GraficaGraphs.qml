import QtQuick
import QtQuick.Layouts
import QtCharts
import "../estilo"

// Grafica especifica (1 serie + umbrales max/min). Usa QtCharts para un renderizado estable y nitido.
Tarjeta {
    id: g
    property var datos: []
    property real minY: 0
    property real maxY: 100
    property real umbral: -1
    property real umbralMin: -1
    property color trazo: Estilo.serie[0]
    property var etiquetas: ["Ayer", "Mediodía", "Ahora"]
    property bool autoEscala: true
    property bool listo: false

    relleno: Estilo.sz(12)
    separacion: Estilo.sz(4)

    function pintar() {
        if (!listo)
            return

        linea.clear()
        var n = (datos && datos.length) ? datos.length : 0
        var maxX = Math.max(1, n - 1)
        var lo = Number.POSITIVE_INFINITY
        var hi = Number.NEGATIVE_INFINITY

        for (var x = 0; x < n; ++x) {
            var y = datos[x]
            linea.append(x, y)
            if (y < lo) lo = y
            if (y > hi) hi = y
        }

        if (umbral >= 0) {
            if (umbral < lo) lo = umbral
            if (umbral > hi) hi = umbral
        }
        if (umbralMin >= 0) {
            if (umbralMin < lo) lo = umbralMin
            if (umbralMin > hi) hi = umbralMin
        }

        ejeX.min = 0
        ejeX.max = maxX

        if (autoEscala && isFinite(lo) && isFinite(hi)) {
            var pad = Math.max(2, (hi - lo) * 0.16)
            ejeY.min = Math.max(minY, Math.floor(lo - pad))
            ejeY.max = Math.min(maxY, Math.ceil(hi + pad))
            if (ejeY.max <= ejeY.min) {
                ejeY.min = minY
                ejeY.max = maxY
            }
        } else {
            ejeY.min = minY
            ejeY.max = maxY
        }

        lineaUmbralMax.clear()
        if (umbral >= 0) {
            lineaUmbralMax.append(0, umbral)
            lineaUmbralMax.append(maxX, umbral)
        }
        lineaUmbralMin.clear()
        if (umbralMin >= 0) {
            lineaUmbralMin.append(0, umbralMin)
            lineaUmbralMin.append(maxX, umbralMin)
        }
    }

    onDatosChanged: pintar()
    onUmbralChanged: pintar()
    onUmbralMinChanged: pintar()
    Component.onCompleted: {
        listo = true
        pintar()
    }

    ChartView {
        id: cv
        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.minimumWidth: 0
        Layout.minimumHeight: 70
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
            labelsFont.pixelSize: Estilo.fs(12)
            labelsColor: Estilo.textoSuave
            gridLineColor: Qt.rgba(0, 0, 0, 0.12)
        }

        LineSeries {
            id: linea
            axisX: ejeX
            axisY: ejeY
            color: g.trazo
            width: Math.max(2, Estilo.sz(3))
        }
        LineSeries {
            id: lineaUmbralMax
            axisX: ejeX
            axisY: ejeY
            visible: g.umbral >= 0
            color: Estilo.rojo
            width: 2
            style: Qt.DashLine
        }
        LineSeries {
            id: lineaUmbralMin
            axisX: ejeX
            axisY: ejeY
            visible: g.umbralMin >= 0
            color: Estilo.azul
            width: 2
            style: Qt.DashLine
        }
    }

    RowLayout {
        Layout.fillWidth: true
        Layout.leftMargin: Estilo.sz(32)
        Layout.rightMargin: Estilo.sz(8)
        Text {
            text: g.etiquetas.length > 0 ? g.etiquetas[0] : ""
            font.pixelSize: Estilo.fs(12)
            color: Estilo.textoSuave
        }
        Item { Layout.fillWidth: true }
        Text {
            text: g.etiquetas.length > 1 ? g.etiquetas[1] : ""
            font.pixelSize: Estilo.fs(12)
            color: Estilo.textoSuave
        }
        Item { Layout.fillWidth: true }
        Text {
            text: g.etiquetas.length > 2 ? g.etiquetas[2] : ""
            font.pixelSize: Estilo.fs(12)
            color: Estilo.textoSuave
        }
    }
}
