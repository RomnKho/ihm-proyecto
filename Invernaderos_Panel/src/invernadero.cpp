#include "invernadero.h"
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

Invernadero::Invernadero(int id, const QString &nombre, const QString &cultivo,
                         double tBase, double hBase, double sBase)
    : tempInterior(tBase),
      humAire(hBase),
      tempBase(tBase),
      humBase(hBase),
      sueloBase(sBase),
      m_id(id),
      m_nombre(nombre),
      m_cultivo(cultivo)
{
    sectores.resize(Tipos::NUM_SECTORES);
    for (int i = 0; i < Tipos::NUM_SECTORES; ++i) {
        sectores[i].humedadSuelo = sBase + (i % 2 == 0 ? 1.0 : -1.0) + (i * 0.25 - 0.5);
        sectores[i].aperturaPct = 100;
    }

    franjas.append({ 7, 0, 20 });
    franjas.append({ 19, 30, 15 });
}

double Invernadero::humedadSueloMedia() const
{
    if (sectores.isEmpty())
        return 0.0;
    double suma = 0.0;
    int validos = 0;
    for (const auto &s : sectores) {
        if (!s.sensorSinDatos) {
            suma += s.humedadSuelo;
            ++validos;
        }
    }
    return validos > 0 ? suma / validos : 0.0;
}

int Invernadero::cantidadEnManual() const
{
    int count = 0;
    if (ventanasManual) ++count;
    if (mallaManual) ++count;
    if (calefaccionManual) ++count;
    if (riegoManual) ++count;
    if (bombaManual) ++count;
    for (const auto &s : sectores) {
        if (s.manual) {
            ++count;
            break;
        }
    }
    return count;
}

void Invernadero::ponerTodoAuto()
{
    ventanasManual = false;
    mallaManual = false;
    calefaccionManual = false;
    riegoManual = false;
    bombaManual = false;
    for (auto &s : sectores)
        s.manual = false;
    segundosManualRestantes = 0;
}

void Invernadero::ponerTodoManual()
{
    ventanasManual = true;
    mallaManual = true;
    calefaccionManual = true;
    riegoManual = true;
    bombaManual = true;
    reiniciarManualTimer();
}

void Invernadero::reiniciarManualTimer()
{
    segundosManualRestantes = 2 * 3600;
}

void Invernadero::avanzarSimulacion(double tempExt, double humExt, double radiacion,
                                    bool hayAlarmaTempAlta, bool hayAlarmaTempBaja,
                                    bool hayAlarmaRadiacion)
{
    if (segundosManualRestantes > 0) {
        segundosManualRestantes = std::max(0, segundosManualRestantes - 2);
        if (segundosManualRestantes == 0)
            ponerTodoAuto();
    }

    double objetivoTemp = tempBase;
    if (ventanasAbiertas) {
        const double factor = std::clamp(ventanasAperturaPct / 100.0, 0.2, 1.0);
        const double eq = hayAlarmaTempAlta ? (tempBase + 1.5) : ((tempBase + tempExt) * 0.5);
        objetivoTemp = std::min(objetivoTemp, eq);
        if (tempInterior > tempBase + 0.8)
            tempInterior -= 0.45 * factor;
    }
    if (mallaExtendida) {
        const double factor = std::clamp(mallaExtensionPct / 100.0, 0.2, 1.0);
        objetivoTemp -= 1.2 * factor;
        if (radiacion > config.radMax)
            objetivoTemp += 0.6;
    }
    if (calefaccionEncendida) {
        objetivoTemp = std::max(objetivoTemp, static_cast<double>(calefaccionTempObj));
        if (tempInterior < calefaccionTempObj)
            tempInterior += 0.65;
    }

    if (hayAlarmaTempAlta && !ventanasAbiertas) {
        tempInterior += (38.4 - tempInterior) * 0.12 + ruidoGauss(0.18);
    } else if (hayAlarmaTempBaja && !calefaccionEncendida) {
        tempInterior += (2.1 - tempInterior) * 0.12 + ruidoGauss(0.15);
    } else {
        tempInterior += (objetivoTemp - tempInterior) * 0.08 + ruidoGauss(0.12);
    }
    tempInterior = clampD(tempInterior, -2.0, 48.0);

    double objetivoHum = humBase;
    if (ventanasAbiertas)
        objetivoHum = humBase * 0.65 + humExt * 0.35;
    if (hayAlarmaTempAlta && !ventanasAbiertas)
        objetivoHum = 47.0;
    else if (hayAlarmaRadiacion && !mallaExtendida)
        objetivoHum = 52.0;

    humAire += (objetivoHum - humAire) * 0.08 + ruidoGauss(0.35);
    humAire = clampD(humAire, 15.0, 99.0);

    bool algunaValvulaAbierta = false;
    for (int i = 0; i < sectores.size(); ++i) {
        auto &sec = sectores[i];
        if (sec.atascada) {
            sec.humedadSuelo += (91.0 - sec.humedadSuelo) * 0.12 + ruidoGauss(0.25);
            algunaValvulaAbierta = true;
        } else if (sec.alarmaSeco && !riegoActivo && !sec.abierta) {
            sec.humedadSuelo += (18.0 - sec.humedadSuelo) * 0.10 + ruidoGauss(0.22);
        } else if (sec.abierta && !bombaAveriada) {
            const double factorAp = std::clamp(sec.aperturaPct / 100.0, 0.2, 1.0);
            const double factorBomba = std::clamp(bombaPotenciaPct / 100.0, 0.2, 1.0);
            sec.humedadSuelo += (58.0 - sec.humedadSuelo) * (0.06 * factorAp * factorBomba) + ruidoGauss(0.20);
            algunaValvulaAbierta = true;
        } else {
            const double objS = sueloBase + (i % 2 == 0 ? 0.6 : -0.6);
            const double vel = sec.humedadSuelo > objS + 8.0 ? 0.06 : 0.05;
            sec.humedadSuelo += (objS - sec.humedadSuelo) * vel + ruidoGauss(0.18);
        }
        sec.humedadSuelo = clampD(sec.humedadSuelo, 5.0, 99.0);
    }

    if (bombaAveriada) {
        bombaEnMarcha = false;
    } else if (!bombaManual) {
        bombaEnMarcha = (riegoActivo || algunaValvulaAbierta);
    }
}
