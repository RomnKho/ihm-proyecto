#ifndef HISTORICOSMODEL_H
#define HISTORICOSMODEL_H

#include "tipos.h"
#include <QObject>
#include <QVariantList>
#include <QVector>
#include <QStringList>

class HistoricosModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int versionDatos READ versionDatos NOTIFY datosActualizados)

public:
    explicit HistoricosModel(QObject *parent = nullptr);

    int versionDatos() const { return m_version; }

    void registrarMuestraEnVivo(const QVector<double> &temps,
                                const QVector<double> &humAires,
                                const QVector<QVector<double>> &suelos,
                                const QVector<double> &radiaciones);

    Q_INVOKABLE QVariantList serieTempGeneral(int rango) const;
    Q_INVOKABLE QVariantList serieHumGeneral(int rango) const;
    Q_INVOKABLE QVariantList serieSueloGeneral(int rango) const;
    Q_INVOKABLE QVariantList serieRadGeneral(int rango) const;

    Q_INVOKABLE QVariantList serieTempInv(int invId, int rango) const;
    Q_INVOKABLE QVariantList serieSueloSector(int invId, int sectorIdx, int rango) const;

    Q_INVOKABLE QStringList etiquetasTiempo(int rango) const;

signals:
    void datosActualizados();

private:
    struct SeriesRango {
        QVector<QVector<double>> temp;              // [inv 0..2][punto]
        QVector<QVector<double>> humAire;           // [inv 0..2][punto]
        QVector<QVector<QVector<double>>> suelo;    // [inv 0..2][sector 0..5][punto]
        QVector<QVector<double>> radiacion;         // [inv 0..2][punto]
    };

    void generarRango(int rango, int numPuntos, double horasPaso);
    QVariantList aVariant(const QVector<double> &v) const;
    QVariantList aVariant2D(const QVector<QVector<double>> &vv) const;

    SeriesRango m_rangos[3];
    int m_version = 0;
};

#endif // HISTORICOSMODEL_H
