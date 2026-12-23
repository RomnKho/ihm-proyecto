#include "historicosmodel.h"
#include <QRandomGenerator>
#include <algorithm>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;

double ruidoGauss(double sigma) {
    auto *rng = QRandomGenerator::global();
    const double u1 = std::max(1e-7, rng->generateDouble());
    const double u2 = rng->generateDouble();
    return sigma * std::sqrt(-2.0 * std::log(u1)) * std::cos(2.0 * kPi * u2);
}

double clampD(double v, double lo, double hi) {
    return std::max(lo, std::min(hi, v));
}
} // namespace

HistoricosModel::HistoricosModel(QObject *parent)
    : QObject(parent)
{
    generarRango(0, 72, 24.0 / 71.0);
    generarRango(1, 84, (7.0 * 24.0) / 83.0);
    generarRango(2, 90, (30.0 * 24.0) / 89.0);
}

void HistoricosModel::generarRango(int r, int n, double horasPaso)
{
    SeriesRango &sr = m_rangos[r];
    sr.temp.resize(3);
    sr.humAire.resize(3);
    sr.radiacion.resize(3);
    sr.suelo.resize(3);

    const double tempBase[3]  = { 23.8, 25.1, 24.4 };
    const double humBase[3]   = { 64.0, 60.0, 66.0 };
    const double sueloBase[3] = { 42.5, 39.5, 41.2 };
    const double radFactor[3] = { 1.00, 0.94, 0.98 };
    const double horaFin = 7.7;

    for (int inv = 0; inv < 3; ++inv) {
        sr.temp[inv].resize(n);
        sr.humAire[inv].resize(n);
        sr.radiacion[inv].resize(n);
        sr.suelo[inv].resize(Tipos::NUM_SECTORES);

        double paseoT = 0.0;
        double paseoH = 0.0;
        double nube = 1.0;

        double paseoS[Tipos::NUM_SECTORES] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
        for (int s = 0; s < Tipos::NUM_SECTORES; ++s) {
            sr.suelo[inv][s].resize(n);
        }

        for (int i = 0; i < n; ++i) {
            const double horasAtras = (n - 1 - i) * horasPaso;
            const double hDia = std::fmod(horaFin - horasAtras + 2400.0, 24.0);
            const double diaFrac = horasAtras / 24.0;

            const double ondaSinoptica = (r == 0) ? 0.0
                : 1.4 * std::sin(diaFrac * 0.7 + inv * 1.1)
                  + 0.7 * std::cos(diaFrac * 1.8 + inv * 0.5);

            paseoT = 0.80 * paseoT + ruidoGauss(0.22);
            paseoH = 0.78 * paseoH + ruidoGauss(0.85);
            nube = clampD(0.85 * nube + 0.15 * 1.0 + ruidoGauss(0.08), 0.55, 1.05);

            const double cicloT = std::sin((hDia - 9.0) * kPi / 12.0);
            const double tVal = tempBase[inv] + 3.2 * cicloT + ondaSinoptica
                              + paseoT + ruidoGauss(0.18);
            sr.temp[inv][i] = clampD(tVal, 11.0, 33.0);

            const double hVal = humBase[inv] - 9.5 * cicloT - 1.5 * ondaSinoptica
                              + paseoH + ruidoGauss(0.75);
            sr.humAire[inv][i] = clampD(hVal, 32.0, 88.0);

            double rad = 0.0;
            if (hDia >= 6.5 && hDia <= 20.5) {
                const double fase = (hDia - 6.5) / 14.0;
                rad = 840.0 * radFactor[inv] * std::pow(std::sin(fase * kPi), 1.25) * nube
                    + ruidoGauss(14.0);
            } else {
                rad = std::abs(ruidoGauss(3.0));
            }
            sr.radiacion[inv][i] = clampD(rad, 0.0, 980.0);

            for (int s = 0; s < Tipos::NUM_SECTORES; ++s) {
                const double offsetSec = (s - 2.5) * 0.8;
                const double sawRiego = 2.6 * std::sin((hDia + s * 1.4) * kPi / 12.0)
                                      + 1.1 * std::cos(diaFrac * 2.1 + s);
                paseoS[s] = 0.82 * paseoS[s] + ruidoGauss(0.32);
                const double sv = sueloBase[inv] + offsetSec + sawRiego
                                + paseoS[s] + ruidoGauss(0.25);
                sr.suelo[inv][s][i] = clampD(sv, 24.0, 62.0);
            }
        }
    }
}

void HistoricosModel::registrarMuestraEnVivo(const QVector<double> &temps,
                                             const QVector<double> &humAires,
                                             const QVector<QVector<double>> &suelos,
                                             const QVector<double> &radiaciones)
{
    for (int r = 0; r < 3; ++r) {
        auto &sr = m_rangos[r];
        for (int inv = 0; inv < 3 && inv < temps.size(); ++inv) {
            if (sr.temp[inv].size() >= 2) {
                if (r == 0) {
                    sr.temp[inv].removeFirst();
                    sr.temp[inv].append(temps[inv]);

                    sr.humAire[inv].removeFirst();
                    sr.humAire[inv].append(humAires[inv]);

                    sr.radiacion[inv].removeFirst();
                    sr.radiacion[inv].append(radiaciones[inv]);

                    for (int s = 0; s < Tipos::NUM_SECTORES && inv < suelos.size() && s < suelos[inv].size(); ++s) {
                        sr.suelo[inv][s].removeFirst();
                        sr.suelo[inv][s].append(suelos[inv][s]);
                    }
                } else {
                    sr.temp[inv].last() = temps[inv];
                    sr.humAire[inv].last() = humAires[inv];
                    sr.radiacion[inv].last() = radiaciones[inv];
                    for (int s = 0; s < Tipos::NUM_SECTORES && inv < suelos.size() && s < suelos[inv].size(); ++s) {
                        sr.suelo[inv][s].last() = suelos[inv][s];
                    }
                }
            }
        }
    }
    ++m_version;
    emit datosActualizados();
}

QVariantList HistoricosModel::aVariant(const QVector<double> &v) const
{
    QVariantList out;
    out.reserve(v.size());
    for (double d : v)
        out.append(std::round(d * 10.0) / 10.0);
    return out;
}

QVariantList HistoricosModel::aVariant2D(const QVector<QVector<double>> &vv) const
{
    QVariantList out;
    out.reserve(vv.size());
    for (const auto &v : vv)
        out.append(QVariant::fromValue(aVariant(v)));
    return out;
}

QVariantList HistoricosModel::serieTempGeneral(int rango) const
{
    const int r = std::clamp(rango, 0, 2);
    return aVariant2D(m_rangos[r].temp);
}

QVariantList HistoricosModel::serieHumGeneral(int rango) const
{
    const int r = std::clamp(rango, 0, 2);
    return aVariant2D(m_rangos[r].humAire);
}

QVariantList HistoricosModel::serieSueloGeneral(int rango) const
{
    const int r = std::clamp(rango, 0, 2);
    QVector<QVector<double>> medias(3);
    for (int inv = 0; inv < 3; ++inv) {
        const int n = m_rangos[r].suelo[inv][0].size();
        medias[inv].resize(n);
        for (int i = 0; i < n; ++i) {
            double suma = 0.0;
            for (int s = 0; s < Tipos::NUM_SECTORES; ++s)
                suma += m_rangos[r].suelo[inv][s][i];
            medias[inv][i] = suma / Tipos::NUM_SECTORES;
        }
    }
    return aVariant2D(medias);
}

QVariantList HistoricosModel::serieRadGeneral(int rango) const
{
    const int r = std::clamp(rango, 0, 2);
    return aVariant2D(m_rangos[r].radiacion);
}

QVariantList HistoricosModel::serieTempInv(int invId, int rango) const
{
    const int inv = std::clamp(invId - 1, 0, 2);
    const int r = std::clamp(rango, 0, 2);
    return aVariant(m_rangos[r].temp[inv]);
}

QVariantList HistoricosModel::serieSueloSector(int invId, int sectorIdx, int rango) const
{
    const int inv = std::clamp(invId - 1, 0, 2);
    const int s = std::clamp(sectorIdx, 0, Tipos::NUM_SECTORES - 1);
    const int r = std::clamp(rango, 0, 2);
    return aVariant(m_rangos[r].suelo[inv][s]);
}

QStringList HistoricosModel::etiquetasTiempo(int rango) const
{
    if (rango == 1)
        return { "Hace 7 días", "Hace 3 días", "Ahora" };
    if (rango == 2)
        return { "Hace 30 días", "Hace 15 días", "Ahora" };
    return { "Ayer 07:42", "Ayer 19:42", "Hoy 07:42" };
}
