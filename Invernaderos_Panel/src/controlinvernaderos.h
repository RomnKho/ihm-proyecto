#ifndef CONTROLINVERNADEROS_H
#define CONTROLINVERNADEROS_H

#include "invernadero.h"
#include "alarmasmodel.h"
#include "historicosmodel.h"
#include <QObject>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>

class ControlInvernaderos : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString usuarioRol READ usuarioRol NOTIFY sesionCambiada)
    Q_PROPERTY(QString horaActual READ horaActual NOTIFY datosCambiados)
    Q_PROPERTY(double tempExterior READ tempExterior NOTIFY datosCambiados)
    Q_PROPERTY(double humExterior READ humExterior NOTIFY datosCambiados)
    Q_PROPERTY(double radiacionExterior READ radiacionExterior NOTIFY datosCambiados)
    Q_PROPERTY(bool simulacionActiva READ simulacionActiva WRITE setSimulacionActiva NOTIFY simulacionCambiada)
    Q_PROPERTY(int versionDatos READ versionDatos NOTIFY datosCambiados)

public:
    explicit ControlInvernaderos(QObject *parent = nullptr);

    AlarmasModel *alarmasModel() { return &m_alarmas; }
    HistoricosModel *historicosModel() { return &m_historicos; }

    QString usuarioRol() const { return m_rol; }
    QString horaActual() const { return ahoraTexto(); }
    double tempExterior() const { return m_tempExt; }
    double humExterior() const { return m_humExt; }
    double radiacionExterior() const { return m_radExt; }
    bool simulacionActiva() const { return m_simulacionActiva; }
    int versionDatos() const { return m_version; }

    void setSimulacionActiva(bool activa);

    Q_INVOKABLE bool iniciarSesion(const QString &pin);
    Q_INVOKABLE void cerrarSesion();

    Q_INVOKABLE QVariantList resumenGeneral() const;
    Q_INVOKABLE QVariantList detalleInvernadero(int invId) const;
    Q_INVOKABLE QVariantMap estadoActuadores(int invId) const;
    Q_INVOKABLE QVariantMap estadoEsquema(int invId) const;
    Q_INVOKABLE QString textoEstadoCabecera(int invId) const;
    Q_INVOKABLE QVariantMap obtenerConfig(int invId) const;
    Q_INVOKABLE QVariantList obtenerFranjas(int invId) const;
    Q_INVOKABLE QString fmtDecimal(double valor, int decimales = 1) const;

    Q_INVOKABLE void ponerTodoAuto(int invId);
    Q_INVOKABLE void ponerTodoManual(int invId);
    Q_INVOKABLE void cambiarModoActuador(int invId, const QString &actuador, bool manual);
    Q_INVOKABLE bool accionarActuador(int invId, const QString &actuador, int valorParam = -1);

    Q_INVOKABLE void cambiarModoValvula(int invId, int sectorIdx, bool manual);
    Q_INVOKABLE bool cerrarValvula(int invId, int sectorIdx);
    Q_INVOKABLE bool abrirValvula(int invId, int sectorIdx, int aperturaPct = 100);
    Q_INVOKABLE void cambiarModoBomba(int invId, bool manual);
    Q_INVOKABLE bool accionarBomba(int invId, bool encender, int potenciaPct = 100);
    Q_INVOKABLE bool resetearBomba(int invId);

    Q_INVOKABLE QVariantMap guardarConfig(int invId, int tempMax, int radMax,
                                          int tempMin, int sueloMin);
    Q_INVOKABLE void anadirFranja(int invId, int hora, int minuto, int duracionMin);
    Q_INVOKABLE void eliminarFranja(int invId, int idx);

    Q_INVOKABLE bool reconocerAlarma(int alarmaId);
    Q_INVOKABLE QVariantMap ejecutarAccionAlarma(int alarmaId);
    Q_INVOKABLE QVariantMap obtenerConfirmacionActuador(int invId, const QString &actuador, int valorParam = -1) const;

    Q_INVOKABLE int lanzarAlarmaEscenario(int invId, int tipo, int sector = 3);
    Q_INVOKABLE int lanzarAlarmaPersonalizada(int invId, int prioridad,
                                              const QString &titulo,
                                              const QString &causa,
                                              const QString &consecuencia,
                                              const QString &accionTexto);
    Q_INVOKABLE void limpiarAlarmasDemo();

signals:
    void sesionCambiada();
    void datosCambiados();
    void simulacionCambiada();
    void mensajeUsuario(const QString &texto, bool esError);
    void nuevaAlarmaLanzada(int alarmaId, int prioridad);

private slots:
    void tickSimulacion();

private:
    Invernadero &invRef(int invId);
    const Invernadero &invCRef(int invId) const;
    void emitirActualizacionHistoricos();
    QString ahoraTexto() const;

    QVector<Invernadero> m_invs;
    AlarmasModel m_alarmas;
    HistoricosModel m_historicos;
    QTimer m_timer;

    QString m_rol;
    QString m_horaTexto = "07:42";
    int m_minutosSim = 7 * 60 + 42;
    int m_tickCount = 0;
    double m_tempExt = 28.4;
    double m_humExt = 42.0;
    double m_radExt = 685.0;
    bool m_simulacionActiva = true;
    int m_version = 0;
};

#endif // CONTROLINVERNADEROS_H
