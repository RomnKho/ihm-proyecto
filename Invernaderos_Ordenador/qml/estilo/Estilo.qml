pragma Singleton
import QtQuick

QtObject {
    readonly property color fondo: "#D9D9D9"
    readonly property color tarjeta: "#EEEEEE"
    readonly property color texto: "#1E1E1E"
    readonly property color textoSuave: "#555555"
    readonly property color boton: "#D9D9D9"
    readonly property color oscuro: "#3A3A3A"
    readonly property color barra: "#BDBDBD"
    readonly property color rojo: "#B3261E"
    readonly property color naranja: "#F28C00"
    readonly property color amarillo: "#F5D000"
    readonly property color verde: "#1E4D1F"
    readonly property color verdeOk: "#2E7D32"
    readonly property color gris: "#6B6B6B"
    readonly property color azul: "#3D5A8A"
    readonly property color tuberia: "#1F5FA8"
    readonly property var serie: ["#1F3A8A", "#B3261E", "#5B7FCC"]

    property real anchoVentana: 1440
    property real altoVentana: 860
    readonly property bool compacto: altoVentana < 700

    readonly property real escala: Math.max(0.62, Math.min(1.12,
        Math.min(anchoVentana / 1600.0, altoVentana / 920.0)))

    function sz(px) { return Math.max(1, Math.round(px * escala)) }
    function fs(px) { return Math.max(11, Math.round(px * escala)) }

    readonly property int margen: Math.max(10, Math.round(22 * escala))
    readonly property int espacio: Math.max(8, Math.round(18 * escala))
}
