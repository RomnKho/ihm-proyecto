import QtQuick
import "estilo"
import "componentes"

Item {
    id: root

    readonly property bool esAlarma: Navegacion.confirmActuador === "" && Navegacion.confirmAlarmaId >= 0
    readonly property var info: {
        var _a = alarmasModel.revision
        var _d = controlador.versionDatos
        if (esAlarma) {
            var a = alarmasModel.obtenerAlarma(Navegacion.confirmAlarmaId)
            return {
                pregunta: a.preguntaConfirm || "¿Confirmar la acción?",
                consecuencias: a.consecuenciasConfirm || [],
                textoSi: a.textoSiConfirm || "Sí, confirmar"
            }
        }
        return controlador.obtenerConfirmacionActuador(Navegacion.confirmInvId, Navegacion.confirmActuador, Navegacion.confirmParam)
    }

    PanelConfirmar {
        anchors.centerIn: parent
        width: Math.min(root.width - 2 * Estilo.margen, Estilo.sz(1180))
        height: Math.min(root.height - 2 * Estilo.margen, Estilo.sz(620))
        pregunta: root.info.pregunta || ""
        consecuencias: root.info.consecuencias || []
        textoSi: root.info.textoSi || "Sí, confirmar"

        onCancelar: Navegacion.volver()
        onAceptar: {
            if (root.esAlarma) {
                var r = controlador.ejecutarAccionAlarma(Navegacion.confirmAlarmaId)
                if (r.destino === "esquema") Navegacion.ir(7, r.invernId)
                else if (r.destino === "alarmas") Navegacion.ir(3)
                else if (r.destino === "datos") Navegacion.ir(0, r.invernId)
                else Navegacion.ir(2, r.invernId)
            } else {
                controlador.accionarActuador(Navegacion.confirmInvId, Navegacion.confirmActuador, Navegacion.confirmParam)
                Navegacion.ir(2, Navegacion.confirmInvId)
            }
        }
    }
}
