#ifndef INVERNADERO_H
#define INVERNADERO_H

#include "tipos.h"
#include <QVector>
#include <QString>

class Invernadero
{
public:
    Invernadero() = default;
    Invernadero(int id, const QString &nombre, const QString &cultivo,
                double tempBase, double humBase, double sueloBase);

    int id() const { return m_id; }
    QString nombre() const { return m_nombre; }
    QString cultivo() const { return m_cultivo; }
    QString tituloCompleto() const { return QString("%1 · %2").arg(m_nombre, m_cultivo); }
    QString nombreConCultivo() const { return QString("%1 (%2)").arg(m_nombre, m_cultivo.toLower()); }

    // Variables climaticas interiores
    double tempInterior = 24.0;
    double humAire = 64.0;
    double tempBase = 24.0;
    double humBase = 64.0;
    double sueloBase = 42.0;

    // Estado de actuadores principales
    bool ventanasAbiertas = false;
    bool ventanasManual = false;
    int ventanasAperturaPct = 100;

    bool mallaExtendida = false;
    bool mallaManual = false;
    int mallaExtensionPct = 100;

    bool calefaccionEncendida = false;
    bool calefaccionManual = false;
    int calefaccionTempObj = 22;

    bool riegoActivo = false;
    bool riegoManual = false;
    int riegoDuracionMin = 20;

    bool bombaEnMarcha = false;
    bool bombaAveriada = false;
    bool bombaManual = false;
    int bombaPotenciaPct = 100;

    // Control de retorno automatico (2 h simuladas = 7200 s)
    int segundosManualRestantes = 0;

    // 6 sectores / valvulas
    QVector<Tipos::ValvulaSector> sectores;

    // Umbrales y franjas de riego
    Tipos::ConfigUmbrales config;
    QVector<Tipos::FranjaRiego> franjas;

    // Metodos auxiliares
    double humedadSueloMedia() const;
    int cantidadEnManual() const;
    bool estaEnAuto() const { return cantidadEnManual() == 0; }
    void ponerTodoAuto();
    void ponerTodoManual();
    void reiniciarManualTimer();
    void avanzarSimulacion(double tempExt, double humExt, double radiacion,
                           bool hayAlarmaTempAlta, bool hayAlarmaTempBaja,
                           bool hayAlarmaRadiacion);

private:
    int m_id = 1;
    QString m_nombre;
    QString m_cultivo;
};

#endif // INVERNADERO_H
