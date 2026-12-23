#ifndef TIPOS_H
#define TIPOS_H

#include <QString>
#include <QStringList>
#include <QVector>

namespace Tipos {

constexpr int NUM_SECTORES = 6;

// Prioridad visual compatible con Fila / Tarjeta:
// 0 = normal / resuelta · 1 = alta (naranja) · 2 = critica (roja) · 3 = media (amarilla)
enum NivelAlarma {
    NivelNormal  = 0,
    NivelAlta    = 1,
    NivelCritica = 2,
    NivelMedia   = 3
};

enum TipoAlarma {
    TempAlta          = 0,
    TempBaja          = 1,
    ValvulaAtascada   = 2,
    RadiacionExtrema  = 3,
    SueloSeco         = 4,
    AveriaBomba       = 5,
    SensorSinDatos    = 6,
    Personalizada     = 7
};

struct FranjaRiego {
    int hora = 7;
    int minuto = 0;
    int duracionMin = 20;

    QString texto() const {
        return QString("%1:%2 · %3 min")
            .arg(hora, 2, 10, QChar('0'))
            .arg(minuto, 2, 10, QChar('0'))
            .arg(duracionMin);
    }
};

struct ConfigUmbrales {
    int tempMax = 30;     // Abrir ventanas por encima de
    int radMax = 800;     // Extender malla por encima de
    int tempMin = 15;     // Mantener calefaccion por encima de
    int sueloMin = 35;    // Regar por debajo de
};

struct ValvulaSector {
    bool abierta = false;
    bool atascada = false;
    bool manual = false;
    bool alarmaSeco = false;
    bool sensorSinDatos = false;
    int aperturaPct = 100;      // Porcentaje objetivo de apertura (10..100)
    double humedadSuelo = 42.0; // %
};

struct RegistroAlarma {
    int id = 0;
    int invernId = 1;           // 1..3
    int sector = 0;             // 0 = general, 1..6 = sector concreto
    int tipo = TempAlta;
    int prioridad = NivelCritica;
    int prioridadOriginal = NivelCritica;
    QString hora;
    QString fechaCorta;
    QString titulo;
    QString resumenCorto;
    QString invernNombre;
    QString causa;
    QString consecuencia;
    QStringList pasos;
    QString accionTexto;
    QString preguntaConfirm;
    QStringList consecuenciasConfirm;
    QString textoSiConfirm;
    QString rutaDestinoTrasAccion;
    bool activa = true;
    bool reconocida = false;
    QString reconocidaPor;
    bool resuelta = false;
    QString resueltaPor;
};

} // namespace Tipos

#endif // TIPOS_H
