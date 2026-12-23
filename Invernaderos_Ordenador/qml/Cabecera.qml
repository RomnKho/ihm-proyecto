import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "estilo"

Item {
    id: c
    property string titulo: ""
    property var modelo: []
    property int base: 0
    property bool alarma: true
    property string reloj: Qt.formatTime(new Date(), "HH:mm")
    Timer { interval: 1000; running: true; repeat: true; onTriggered: c.reloj = Qt.formatTime(new Date(), "HH:mm") }
    property string estado: "Modo automático"

    readonly property var alPrio: {
        var _ = alarmasModel.revision
        return alarmasModel.alarmaPrioritaria()
    }
    readonly property int nActivas: alarmasModel.totalActivas
    readonly property int prioNivel: alPrio.prioridad !== undefined ? alPrio.prioridad : 0
    readonly property bool alReconocida: alPrio.reconocida === true
    readonly property bool hayBannerAlarma: c.alarma && c.nActivas > 0

    implicitHeight: Math.max(Estilo.sz(118), layoutCab.implicitHeight + Estilo.sz(28))

    Rectangle {
        anchors.fill: parent
        color: Estilo.fondo
        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: 1
            color: Qt.rgba(0, 0, 0, 0.10)
        }
    }

    RowLayout {
        id: layoutCab
        anchors {
            left: parent.left
            right: parent.right
            verticalCenter: parent.verticalCenter
            leftMargin: Estilo.margen
            rightMargin: Estilo.margen
        }
        spacing: Estilo.espacio

        // Boton de menu desplegable (3 rayas) centrado verticalmente entre titulo y botones
        Boton {
            text: "☰"
            visible: c.alarma
            Layout.alignment: Qt.AlignVCenter
            implicitWidth: Math.max(52, Estilo.sz(66))
            implicitHeight: Math.max(52, Estilo.sz(66))
            fondo: Estilo.oscuro
            texto: "white"
            font.pixelSize: Estilo.fs(28)
            onClicked: Navegacion.menuAbierto = true
        }

        // Bloque central: Titulo centrado arriba + botones de invernadero centrados abajo
        ColumnLayout {
            Layout.fillWidth: true
            Layout.minimumWidth: Estilo.sz(260)
            Layout.alignment: Qt.AlignVCenter
            spacing: c.hayBannerAlarma ? Estilo.sz(8) : Estilo.sz(10)

            Text {
                text: c.titulo
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                elide: Text.ElideRight
                font { pixelSize: c.hayBannerAlarma ? Estilo.fs(28) : Estilo.fs(34); bold: true }
                color: Estilo.texto
            }

            RowLayout {
                visible: c.modelo.length > 0
                Layout.alignment: Qt.AlignHCenter
                Layout.fillWidth: c.hayBannerAlarma
                spacing: c.hayBannerAlarma ? Estilo.sz(8) : Estilo.sz(14)

                Repeater {
                    model: c.modelo
                    Boton {
                        readonly property int targetInv: index + c.base
                        readonly property bool activo: Navegacion.inv === targetInv
                        text: modelData
                        Layout.fillWidth: c.hayBannerAlarma
                        Layout.preferredWidth: c.hayBannerAlarma ? 1 : Math.max(130, Estilo.sz(190))
                        Layout.minimumWidth: c.hayBannerAlarma ? 72 : 120
                        implicitHeight: c.hayBannerAlarma
                            ? Math.max(36, Estilo.sz(44))
                            : Math.max(46, Estilo.sz(54))
                        fondo: activo ? Estilo.oscuro : Estilo.tarjeta
                        texto: activo ? "white" : Estilo.texto
                        colorBorde: activo ? Estilo.oscuro : Estilo.texto
                        font.pixelSize: c.hayBannerAlarma ? Estilo.fs(16) : Estilo.fs(20)
                        onClicked: Navegacion.inv = targetInv
                    }
                }
            }
        }

        // Hora y acceso rapido al simulador cuando no hay alarma
        ColumnLayout {
            visible: c.alarma
            Layout.alignment: Qt.AlignVCenter
            spacing: Estilo.sz(6)

            Text {
                text: c.reloj
                Layout.alignment: Qt.AlignRight
                font { pixelSize: Estilo.fs(18); bold: true }
                color: Estilo.textoSuave
            }

            Rectangle {
                visible: !Navegacion.mostrarSimulador
                Layout.alignment: Qt.AlignRight
                implicitWidth: simTxt.implicitWidth + Estilo.sz(18)
                implicitHeight: Math.max(24, Estilo.sz(30))
                radius: height / 2
                color: Estilo.oscuro
                Text {
                    id: simTxt
                    anchors.centerIn: parent
                    text: "Abrir simulador"
                    font { pixelSize: Estilo.fs(13); bold: true }
                    color: "white"
                }
                TapHandler { onTapped: Navegacion.mostrarSimulador = true }
            }
        }

        // Banner de alarma activa
        Rectangle {
            id: bannerAlarma
            visible: c.hayBannerAlarma
            Layout.alignment: Qt.AlignVCenter
            Layout.fillWidth: true
            Layout.preferredWidth: Estilo.sz(440)
            Layout.minimumWidth: Estilo.sz(260)
            Layout.maximumWidth: Estilo.sz(580)
            implicitHeight: Math.max(58, Estilo.sz(78))
            radius: Estilo.sz(10)

            color: c.prioNivel === 2 ? Estilo.rojo
                 : (c.prioNivel === 1 ? Estilo.naranja : Estilo.amarillo)
            border.width: c.alReconocida ? 3 : 0
            border.color: Estilo.texto

            HoverHandler { id: bh }
            opacity: bh.hovered ? 0.90 : 1.0

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Estilo.sz(14)
                anchors.rightMargin: Estilo.sz(14)
                spacing: Estilo.sz(10)

                Text {
                    text: {
                        var pref = c.alReconocida ? "✓ Reconocida · " : "⚠ "
                        var tit = c.alPrio.resumenCorto ? c.alPrio.resumenCorto : (c.alPrio.titulo || "Alarma")
                        var extra = c.nActivas > 1 ? (" (+" + (c.nActivas - 1) + ")") : ""
                        return pref + (c.alPrio.prioridadTexto || "") + " · " + tit + extra
                    }
                    Layout.fillWidth: true
                    Layout.minimumWidth: 0
                    wrapMode: Text.WordWrap
                    maximumLineCount: 2
                    elide: Text.ElideRight
                    font { pixelSize: Estilo.fs(19); bold: true }
                    color: c.prioNivel === 2 ? "white" : Estilo.texto
                }

                Rectangle {
                    implicitWidth: verTxt.implicitWidth + Estilo.sz(20)
                    implicitHeight: Math.max(30, Estilo.sz(40))
                    radius: Estilo.sz(6)
                    color: c.prioNivel === 2 ? Qt.rgba(1, 1, 1, 0.22) : Qt.rgba(0, 0, 0, 0.14)
                    Text {
                        id: verTxt
                        anchors.centerIn: parent
                        text: "Ver"
                        font { pixelSize: Estilo.fs(18); bold: true }
                        color: c.prioNivel === 2 ? "white" : Estilo.texto
                    }
                }
            }

            TapHandler {
                onTapped: Navegacion.abrirAlarma(c.alPrio.alarmaId, c.alPrio.invernId)
            }
        }
    }
}
