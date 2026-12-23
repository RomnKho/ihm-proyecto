#include <QTime>
#include "controlinvernaderos.h"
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

QVariantMap fila(const QString &nombre, const QString &valor, int nivel = 0,
                 int alarmaId = -1, const QString &accion = QString())
{
    QVariantMap m;
    m["nombre"] = nombre;
    m["valor"] = valor;
    m["nivel"] = nivel;
    m["alarmaId"] = alarmaId;
    m["accion"] = accion;
    return m;
}
} // namespace

ControlInvernaderos::ControlInvernaderos(QObject *parent)
    : QObject(parent)
{
    m_invs.append(Invernadero(1, "Invernadero 1", "Tomate",   23.8, 64.0, 42.5));
    m_invs.append(Invernadero(2, "Invernadero 2", "Pimiento", 25.1, 60.0, 39.5));
    m_invs.append(Invernadero(3, "Invernadero 3", "Tomate",   24.4, 66.0, 41.2));

    emitirActualizacionHistoricos();

    m_timer.setInterval(2000);
    connect(&m_timer, &QTimer::timeout, this, &ControlInvernaderos::tickSimulacion);
    m_timer.start();
}

void ControlInvernaderos::setSimulacionActiva(bool activa)
{
    if (m_simulacionActiva == activa)
        return;
    m_simulacionActiva = activa;
    if (activa) m_timer.start();
    else m_timer.stop();
    emit simulacionCambiada();
}

Invernadero &ControlInvernaderos::invRef(int invId)
{
    return m_invs[std::clamp(invId - 1, 0, 2)];
}

const Invernadero &ControlInvernaderos::invCRef(int invId) const
{
    return m_invs[std::clamp(invId - 1, 0, 2)];
}

QString ControlInvernaderos::fmtDecimal(double valor, int decimales) const
{
    return QString::number(valor, 'f', decimales).replace('.', ',');
}

QString ControlInvernaderos::ahoraTexto() const
{
    return QTime::currentTime().toString("HH:mm");
}

bool ControlInvernaderos::iniciarSesion(const QString &pin)
{
    QString nuevoRol;
    if (pin == "1234")      nuevoRol = "Agricultor";
    else if (pin == "2222") nuevoRol = "Administrador";
    else if (pin == "9999") nuevoRol = "Mantenimiento";
    else return false;

    m_rol = nuevoRol;
    emit sesionCambiada();
    return true;
}

void ControlInvernaderos::cerrarSesion()
{
    m_rol.clear();
    emit sesionCambiada();
}

void ControlInvernaderos::tickSimulacion()
{
    ++m_tickCount;
    if (m_tickCount % 5 == 0) {
        m_minutosSim = (m_minutosSim + 1) % (24 * 60);
        m_horaTexto = QString("%1:%2")
            .arg(m_minutosSim / 60, 2, 10, QChar('0'))
            .arg(m_minutosSim % 60, 2, 10, QChar('0'));
    }

    const bool hayRadExtrema = m_alarmas.hayAlarmaDeTipo(1, Tipos::RadiacionExtrema)
                            || m_alarmas.hayAlarmaDeTipo(2, Tipos::RadiacionExtrema)
                            || m_alarmas.hayAlarmaDeTipo(3, Tipos::RadiacionExtrema);
    const double objRad = hayRadExtrema ? 955.0 : 685.0;
    m_tempExt = std::clamp(m_tempExt + (28.4 - m_tempExt) * 0.08 + ruidoGauss(0.14), 5.0, 44.0);
    m_humExt  = std::clamp(m_humExt + (42.0 - m_humExt) * 0.08 + ruidoGauss(0.40), 15.0, 95.0);
    m_radExt  = std::clamp(m_radExt + (objRad - m_radExt) * 0.12 + ruidoGauss(10.0), 0.0, 1050.0);

    for (auto &inv : m_invs) {
        const bool tAlta = m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::TempAlta);
        const bool tBaja = m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::TempBaja);
        const bool rad   = m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::RadiacionExtrema);
        inv.avanzarSimulacion(m_tempExt, m_humExt, m_radExt, tAlta, tBaja, rad);
    }

    emitirActualizacionHistoricos();
    ++m_version;
    emit datosCambiados();
}

void ControlInvernaderos::emitirActualizacionHistoricos()
{
    QVector<double> ts, hs, rs;
    QVector<QVector<double>> ss;
    for (const auto &inv : m_invs) {
        ts.append(inv.tempInterior);
        hs.append(inv.humAire);
        rs.append(m_radExt * (inv.mallaExtendida ? 0.55 : 1.0));
        QVector<double> sec;
        for (const auto &s : inv.sectores)
            sec.append(s.humedadSuelo);
        ss.append(sec);
    }
    m_historicos.registrarMuestraEnVivo(ts, hs, ss, rs);
}

QVariantList ControlInvernaderos::resumenGeneral() const
{
    QVariantList lista;
    for (const auto &inv : m_invs) {
        const int niv = m_alarmas.nivelInvernadero(inv.id());
        const int idTempAlta = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::TempAlta);
        const int idTempBaja = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::TempBaja);
        const int idRad      = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::RadiacionExtrema);
        const int idValv     = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::ValvulaAtascada);
        const int idSeco     = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::SueloSeco);
        const int idBomba    = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::AveriaBomba);
        const int idSens     = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::SensorSinDatos);

        QString tempTxt = fmtDecimal(inv.tempInterior) + " °C";
        int tempNiv = 0;
        int tempAlId = -1;
        if (idTempAlta >= 0) { tempTxt = "▲ " + tempTxt; tempNiv = 2; tempAlId = idTempAlta; }
        else if (idTempBaja >= 0) { tempTxt = "▼ " + tempTxt; tempNiv = 2; tempAlId = idTempBaja; }

        QString sueloTxt = fmtDecimal(inv.humedadSueloMedia(), 0) + " %";
        int sueloNiv = 0;
        int sueloAlId = -1;
        if (idValv >= 0) {
            const auto am = m_alarmas.obtenerAlarma(idValv);
            const int sIdx = am["sector"].toInt() - 1;
            if (sIdx >= 0 && sIdx < Tipos::NUM_SECTORES) {
                sueloTxt = QString("S%1: %2 %").arg(sIdx + 1).arg(fmtDecimal(inv.sectores[sIdx].humedadSuelo, 0));
            }
            sueloNiv = 1;
            sueloAlId = idValv;
        } else if (idSeco >= 0) {
            const auto am = m_alarmas.obtenerAlarma(idSeco);
            const int sIdx = am["sector"].toInt() - 1;
            if (sIdx >= 0 && sIdx < Tipos::NUM_SECTORES) {
                sueloTxt = QString("S%1: %2 %").arg(sIdx + 1).arg(fmtDecimal(inv.sectores[sIdx].humedadSuelo, 0));
            }
            sueloNiv = 1;
            sueloAlId = idSeco;
        } else if (idSens >= 0) {
            const auto am = m_alarmas.obtenerAlarma(idSens);
            const int sIdx = am["sector"].toInt();
            sueloTxt = QString("S%1 sin datos").arg(sIdx);
            sueloNiv = 3;
            sueloAlId = idSens;
        }

        QString riegoTxt = inv.bombaEnMarcha ? "Regando" : "Parado";
        int riegoNiv = 0;
        int riegoAlId = -1;
        if (idBomba >= 0) { riegoTxt = "Avería bomba"; riegoNiv = 1; riegoAlId = idBomba; }
        else if (idValv >= 0) {
            const int secNum = m_alarmas.obtenerAlarma(idValv)["sector"].toInt();
            riegoTxt = QString("Avería S%1").arg(secNum);
            riegoNiv = 1;
            riegoAlId = idValv;
        }

        QString ventTxt = inv.ventanasAbiertas ? "Abiertas" : "Cerradas";
        int ventNiv = 0;
        if (idRad >= 0) { ventTxt += " · Rad. alta"; ventNiv = 1; }

        QVariantList filas;
        filas.append(fila("Temp. interior", tempTxt, tempNiv, tempAlId));
        filas.append(fila("Humedad aire", fmtDecimal(inv.humAire, 0) + " %", 0));
        filas.append(fila("Humedad suelo", sueloTxt, sueloNiv, sueloAlId));
        filas.append(fila("Ventanas", ventTxt, ventNiv, idRad));
        filas.append(fila("Riego", riegoTxt, riegoNiv, riegoAlId));

        QVariantMap card;
        card["invernId"] = inv.id();
        card["titulo"] = inv.tituloCompleto();
        card["nivel"] = niv;
        card["filas"] = filas;
        lista.append(card);
    }
    return lista;
}

QVariantList ControlInvernaderos::detalleInvernadero(int invId) const
{
    const auto &inv = invCRef(invId);
    const int idTempAlta = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::TempAlta);
    const int idTempBaja = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::TempBaja);
    const int idRad      = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::RadiacionExtrema);
    const int idBomba    = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::AveriaBomba);

    QString tempTxt = fmtDecimal(inv.tempInterior) + " °C";
    int tempNiv = 0;
    int tempAlId = -1;
    if (idTempAlta >= 0) { tempTxt = "▲ " + tempTxt; tempNiv = 2; tempAlId = idTempAlta; }
    else if (idTempBaja >= 0) { tempTxt = "▼ " + tempTxt; tempNiv = 2; tempAlId = idTempBaja; }

    QVariantList clima;
    clima.append(fila("Temp. interior", tempTxt, tempNiv, tempAlId));
    clima.append(fila("Humedad int.", fmtDecimal(inv.humAire, 0) + " %", 0));
    clima.append(fila("Temp. exterior", fmtDecimal(m_tempExt) + " °C", 0));
    clima.append(fila("Humedad ext.", fmtDecimal(m_humExt, 0) + " %", 0));
    clima.append(fila("Radiación", fmtDecimal(m_radExt, 0) + " W/m²",
                      idRad >= 0 ? 1 : 0, idRad));

    QVariantList suelo;
    for (int i = 0; i < Tipos::NUM_SECTORES; ++i) {
        const auto &s = inv.sectores[i];
        int niv = 0;
        int alId = -1;
        QString val = fmtDecimal(s.humedadSuelo, 0) + " %";
        if (s.atascada) {
            val = "▲ " + val;
            niv = 1;
            alId = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::ValvulaAtascada, i + 1);
        } else if (s.alarmaSeco) {
            val = "▼ " + val;
            niv = 1;
            alId = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::SueloSeco, i + 1);
        } else if (s.sensorSinDatos) {
            val = "Sin datos";
            niv = 3;
            alId = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::SensorSinDatos, i + 1);
        }
        suelo.append(fila(QString("Sector %1").arg(i + 1), val, niv, alId));
    }

    QString valvTxt = "Cerradas";
    int valvNiv = 0;
    int valvAlId = -1;
    QStringList atascadas, abiertas;
    for (int i = 0; i < Tipos::NUM_SECTORES; ++i) {
        if (inv.sectores[i].atascada) atascadas << QString("S%1").arg(i + 1);
        else if (inv.sectores[i].abierta) abiertas << QString("S%1").arg(i + 1);
    }
    if (!atascadas.isEmpty()) {
        valvTxt = atascadas.join(", ") + " atascada";
        valvNiv = 1;
        valvAlId = m_alarmas.idAlarmaInvernadero(inv.id(), Tipos::ValvulaAtascada);
    } else if (!abiertas.isEmpty()) {
        valvTxt = abiertas.join(", ") + " abierta";
    }

    QVariantList equipos;
    equipos.append(fila("Bomba", inv.bombaAveriada ? "Avería" : (inv.bombaEnMarcha ? QString("En marcha (%1 %)").arg(inv.bombaPotenciaPct) : "Parada"),
                        idBomba >= 0 ? 1 : 0, idBomba));
    equipos.append(fila("Válvulas S1–S6", valvTxt, valvNiv, valvAlId));
    equipos.append(fila("Ventanas", inv.ventanasAbiertas ? QString("Abiertas (%1 %)").arg(inv.ventanasAperturaPct) : "Cerradas", 0));
    equipos.append(fila("Calefacción", inv.calefaccionEncendida ? QString("Encendida (%1 °C)").arg(inv.calefaccionTempObj) : "Apagada", 0));
    equipos.append(fila("Malla sombreo", inv.mallaExtendida ? QString("Extendida (%1 %)").arg(inv.mallaExtensionPct) : "Recogida", 0));

    QVariantList cards;
    auto mkCard = [](const QString &t, int n, const QVariantList &f) {
        QVariantMap c;
        c["titulo"] = t;
        c["nivel"] = n;
        c["filas"] = f;
        return c;
    };
    cards.append(mkCard("Clima", (idTempAlta >= 0 || idTempBaja >= 0) ? 2 : (idRad >= 0 ? 1 : 0), clima));
    int sueloCardNiv = 0;
    for (const auto &v : suelo) {
        const int lv = v.toMap()["nivel"].toInt();
        if (lv == 1) sueloCardNiv = 1;
    }
    cards.append(mkCard("Humedad del suelo", sueloCardNiv, suelo));
    cards.append(mkCard("Equipos", (idBomba >= 0 || valvNiv > 0) ? 1 : 0, equipos));
    return cards;
}

QVariantMap ControlInvernaderos::estadoActuadores(int invId) const
{
    const auto &inv = invCRef(invId);
    QVariantMap m;
    m["ventanasEstado"] = inv.ventanasAbiertas ? QString("Abiertas (%1 %)").arg(inv.ventanasAperturaPct) : "Cerradas";
    m["ventanasAccion"] = inv.ventanasAbiertas ? "Cerrar" : "Abrir";
    m["ventanasManual"] = inv.ventanasManual;
    m["ventanasAlerta"] = m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::TempAlta);
    m["ventanasParam"]  = inv.ventanasAperturaPct;

    m["mallaEstado"] = inv.mallaExtendida ? QString("Extendida (%1 %)").arg(inv.mallaExtensionPct) : "Recogida";
    m["mallaAccion"] = inv.mallaExtendida ? "Recoger" : "Extender";
    m["mallaManual"] = inv.mallaManual;
    m["mallaAlerta"] = m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::RadiacionExtrema);
    m["mallaParam"]  = inv.mallaExtensionPct;

    m["calefEstado"] = inv.calefaccionEncendida ? QString("Encendida (%1 °C)").arg(inv.calefaccionTempObj) : "Apagada";
    m["calefAccion"] = inv.calefaccionEncendida ? "Apagar" : "Encender";
    m["calefManual"] = inv.calefaccionManual;
    m["calefAlerta"] = m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::TempBaja);
    m["calefParam"]  = inv.calefaccionTempObj;

    m["riegoEstado"] = inv.bombaAveriada ? "Avería bomba" : (inv.riegoActivo ? QString("Regando (%1 min)").arg(inv.riegoDuracionMin) : "Parado");
    m["riegoAccion"] = inv.riegoActivo ? "Parar" : "Regar";
    m["riegoManual"] = inv.riegoManual;
    m["riegoAlerta"] = m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::SueloSeco)
                    || m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::AveriaBomba);
    m["riegoParam"]  = inv.riegoDuracionMin;

    m["bombaAlerta"] = inv.bombaAveriada || m_alarmas.hayAlarmaDeTipo(inv.id(), Tipos::ValvulaAtascada);
    return m;
}

QVariantMap ControlInvernaderos::estadoEsquema(int invId) const
{
    const auto &inv = invCRef(invId);
    QVariantList valvulas;
    int sectorAlerta = -1;
    for (int i = 0; i < Tipos::NUM_SECTORES; ++i) {
        const auto &s = inv.sectores[i];
        QVariantMap vm;
        vm["indice"] = i;
        vm["numero"] = i + 1;
        vm["abierta"] = s.abierta;
        vm["atascada"] = s.atascada;
        vm["manual"] = s.manual;
        vm["aperturaPct"] = s.aperturaPct;
        vm["alarmaSeco"] = s.alarmaSeco;
        vm["sensorSinDatos"] = s.sensorSinDatos;
        vm["suelo"] = s.sensorSinDatos ? "Sin datos" : ("Humedad suelo\n" + fmtDecimal(s.humedadSuelo, 0) + " %");

        if (s.atascada) {
            vm["estadoValvula"] = "atascada";
            vm["estadoSector"] = "Alarma: atascada";
            vm["posicion"] = "No responde";
            vm["nivel"] = 1;
            if (sectorAlerta < 0) sectorAlerta = i;
        } else if (s.alarmaSeco) {
            vm["estadoValvula"] = s.abierta ? "abierta" : "cerrada";
            vm["estadoSector"] = "Alarma: seco";
            vm["posicion"] = s.abierta ? QString("Abierta (%1 %)").arg(s.aperturaPct) : "Cerrada (0 %)";
            vm["nivel"] = 1;
            if (sectorAlerta < 0) sectorAlerta = i;
        } else if (s.sensorSinDatos) {
            vm["estadoValvula"] = s.abierta ? "abierta" : "cerrada";
            vm["estadoSector"] = "Sensor sin datos";
            vm["posicion"] = "Lectura perdida";
            vm["nivel"] = 3;
            if (sectorAlerta < 0) sectorAlerta = i;
        } else if (s.abierta) {
            vm["estadoValvula"] = "abierta";
            vm["estadoSector"] = "Regando";
            vm["posicion"] = QString("Abierta (%1 %)").arg(s.aperturaPct);
            vm["nivel"] = 0;
        } else {
            vm["estadoValvula"] = "cerrada";
            vm["estadoSector"] = "Parado";
            vm["posicion"] = "Cerrada (0 %)";
            vm["nivel"] = 0;
        }
        valvulas.append(vm);
    }

    QVariantMap out;
    out["invernId"] = inv.id();
    out["titulo"] = inv.tituloCompleto();
    out["bombaEnMarcha"] = inv.bombaEnMarcha;
    out["bombaAveriada"] = inv.bombaAveriada;
    out["bombaManual"] = inv.bombaManual;
    out["bombaPotenciaPct"] = inv.bombaPotenciaPct;
    out["sectorSugerido"] = sectorAlerta >= 0 ? sectorAlerta : 0;
    out["valvulas"] = valvulas;
    return out;
}

QString ControlInvernaderos::textoEstadoCabecera(int invId) const
{
    if (invId >= 1 && invId <= 3) {
        const auto &inv = invCRef(invId);
        const int n = inv.cantidadEnManual();
        if (n == 0) return "Modo automático";
        if (n >= 4) return "Modo manual";
        return QString("Mixto: %1 en manual").arg(n);
    }
    int enManual = 0;
    for (const auto &inv : m_invs)
        if (inv.cantidadEnManual() > 0) ++enManual;
    if (enManual == 0) return "Modo automático";
    return QString("Mixto: %1 inv. en manual").arg(enManual);
}

QVariantMap ControlInvernaderos::obtenerConfig(int invId) const
{
    const auto &c = invCRef(invId).config;
    QVariantMap m;
    m["tempMax"] = c.tempMax;
    m["radMax"] = c.radMax;
    m["tempMin"] = c.tempMin;
    m["sueloMin"] = c.sueloMin;
    return m;
}

QVariantList ControlInvernaderos::obtenerFranjas(int invId) const
{
    const auto &inv = invCRef(invId);
    QVariantList lista;
    for (int i = 0; i < inv.franjas.size(); ++i) {
        QVariantMap m;
        m["indice"] = i;
        m["texto"] = inv.franjas[i].texto();
        lista.append(m);
    }
    return lista;
}

void ControlInvernaderos::ponerTodoAuto(int invId)
{
    invRef(invId).ponerTodoAuto();
    emit datosCambiados();
    emit mensajeUsuario(QString("Invernadero %1 puesto en modo automático").arg(invId), false);
}

void ControlInvernaderos::ponerTodoManual(int invId)
{
    invRef(invId).ponerTodoManual();
    emit datosCambiados();
    emit mensajeUsuario(QString("Invernadero %1 puesto en modo manual (vuelve a auto en 2 h)").arg(invId), false);
}

void ControlInvernaderos::cambiarModoActuador(int invId, const QString &actuador, bool manual)
{
    auto &inv = invRef(invId);
    if (actuador == "ventanas") inv.ventanasManual = manual;
    else if (actuador == "malla") inv.mallaManual = manual;
    else if (actuador == "calefaccion") inv.calefaccionManual = manual;
    else if (actuador == "riego") inv.riegoManual = manual;

    if (manual) inv.reiniciarManualTimer();
    emit datosCambiados();
}

bool ControlInvernaderos::accionarActuador(int invId, const QString &pedido, int valorParam)
{
    auto &inv = invRef(invId);
    QString actuador = pedido;
    // "guardar:x" aplica el valor y deja el actuador en marcha (no lo conmuta a apagado)
    if (actuador.startsWith("guardar:")) {
        actuador = actuador.mid(8);
        if (actuador == "ventanas") inv.ventanasAbiertas = false;
        else if (actuador == "malla") inv.mallaExtendida = false;
        else if (actuador == "calefaccion") inv.calefaccionEncendida = false;
        else if (actuador == "riego") inv.riegoActivo = false;
    }
    const QString rol = m_rol.isEmpty() ? "Operador" : m_rol;
    int resueltas = 0;
    QString msg;

    if (actuador == "ventanas") {
        inv.ventanasAbiertas = !inv.ventanasAbiertas;
        inv.ventanasManual = true;
        if (valorParam >= 0) inv.ventanasAperturaPct = std::clamp(valorParam, 10, 100);
        inv.reiniciarManualTimer();
        msg = inv.ventanasAbiertas ? QString("Ventanas abiertas al %1 %").arg(inv.ventanasAperturaPct) : "Ventanas cerradas";
        if (inv.ventanasAbiertas)
            resueltas = m_alarmas.resolverPorCondicion(inv.id(), Tipos::TempAlta, -1, rol);
    } else if (actuador == "malla") {
        inv.mallaExtendida = !inv.mallaExtendida;
        inv.mallaManual = true;
        if (valorParam >= 0) inv.mallaExtensionPct = std::clamp(valorParam, 10, 100);
        inv.reiniciarManualTimer();
        msg = inv.mallaExtendida ? QString("Malla de sombreo extendida al %1 %").arg(inv.mallaExtensionPct) : "Malla de sombreo recogida";
        if (inv.mallaExtendida)
            resueltas = m_alarmas.resolverPorCondicion(inv.id(), Tipos::RadiacionExtrema, -1, rol);
    } else if (actuador == "calefaccion") {
        inv.calefaccionEncendida = !inv.calefaccionEncendida;
        inv.calefaccionManual = true;
        if (valorParam >= 0) inv.calefaccionTempObj = std::clamp(valorParam, 10, 35);
        inv.reiniciarManualTimer();
        msg = inv.calefaccionEncendida ? QString("Calefacción encendida (obj. %1 °C)").arg(inv.calefaccionTempObj) : "Calefacción apagada";
        if (inv.calefaccionEncendida)
            resueltas = m_alarmas.resolverPorCondicion(inv.id(), Tipos::TempBaja, -1, rol);
    } else if (actuador == "riego") {
        if (inv.bombaAveriada) {
            emit mensajeUsuario("La bomba está averiada: revísala en el esquema antes de regar.", true);
            return false;
        }
        inv.riegoActivo = !inv.riegoActivo;
        inv.riegoManual = true;
        if (valorParam >= 0) inv.riegoDuracionMin = std::clamp(valorParam, 5, 180);
        inv.reiniciarManualTimer();
        for (auto &s : inv.sectores) {
            if (!s.atascada) {
                s.abierta = inv.riegoActivo;
                if (inv.riegoActivo) s.alarmaSeco = false;
            }
        }
        inv.bombaEnMarcha = inv.riegoActivo;
        msg = inv.riegoActivo ? QString("Riego iniciado en S1–S6 (%1 min)").arg(inv.riegoDuracionMin) : "Riego detenido";
        if (inv.riegoActivo)
            resueltas = m_alarmas.resolverPorCondicion(inv.id(), Tipos::SueloSeco, -1, rol);
    } else {
        return false;
    }

    if (resueltas > 0)
        msg += QString(" · %1 alarma(s) resuelta(s)").arg(resueltas);

    emit datosCambiados();
    emit mensajeUsuario(msg, false);
    return true;
}

void ControlInvernaderos::cambiarModoValvula(int invId, int sectorIdx, bool manual)
{
    auto &inv = invRef(invId);
    if (sectorIdx < 0 || sectorIdx >= Tipos::NUM_SECTORES) return;
    inv.sectores[sectorIdx].manual = manual;
    if (manual) inv.reiniciarManualTimer();
    emit datosCambiados();
}

bool ControlInvernaderos::cerrarValvula(int invId, int sectorIdx)
{
    auto &inv = invRef(invId);
    if (sectorIdx < 0 || sectorIdx >= Tipos::NUM_SECTORES) return false;
    const QString rol = m_rol.isEmpty() ? "Operador" : m_rol;

    auto &s = inv.sectores[sectorIdx];
    const bool estabaAtascada = s.atascada;
    s.abierta = false;
    s.atascada = false;
    s.manual = true;
    inv.reiniciarManualTimer();

    bool algunaAbierta = false;
    for (const auto &sec : inv.sectores)
        if (sec.abierta || sec.atascada) algunaAbierta = true;
    if (!inv.bombaManual)
        inv.bombaEnMarcha = algunaAbierta && !inv.bombaAveriada;

    int res = 0;
    if (estabaAtascada)
        res = m_alarmas.resolverPorCondicion(inv.id(), Tipos::ValvulaAtascada, sectorIdx + 1, rol);

    QString msg = QString("Válvula sector %1 cerrada").arg(sectorIdx + 1);
    if (res > 0) msg += " · Alarma resuelta";
    emit datosCambiados();
    emit mensajeUsuario(msg, false);
    return true;
}

bool ControlInvernaderos::abrirValvula(int invId, int sectorIdx, int aperturaPct)
{
    auto &inv = invRef(invId);
    if (sectorIdx < 0 || sectorIdx >= Tipos::NUM_SECTORES) return false;
    if (inv.bombaAveriada) {
        emit mensajeUsuario("Bomba averiada: no se puede abrir riego.", true);
        return false;
    }
    const QString rol = m_rol.isEmpty() ? "Operador" : m_rol;
    auto &s = inv.sectores[sectorIdx];
    s.abierta = true;
    s.alarmaSeco = false;
    s.manual = true;
    s.aperturaPct = std::clamp(aperturaPct, 10, 100);
    if (!inv.bombaManual)
        inv.bombaEnMarcha = true;
    inv.reiniciarManualTimer();

    const int res = m_alarmas.resolverPorCondicion(inv.id(), Tipos::SueloSeco, sectorIdx + 1, rol);
    QString msg = QString("Válvula sector %1 abierta al %2 %").arg(sectorIdx + 1).arg(s.aperturaPct);
    if (res > 0) msg += " · Alarma resuelta";
    emit datosCambiados();
    emit mensajeUsuario(msg, false);
    return true;
}

void ControlInvernaderos::cambiarModoBomba(int invId, bool manual)
{
    auto &inv = invRef(invId);
    inv.bombaManual = manual;
    if (manual) inv.reiniciarManualTimer();
    emit datosCambiados();
}

bool ControlInvernaderos::accionarBomba(int invId, bool encender, int potenciaPct)
{
    auto &inv = invRef(invId);
    if (inv.bombaAveriada) {
        emit mensajeUsuario("La bomba está averiada: reármala primero.", true);
        return false;
    }
    inv.bombaManual = true;
    inv.bombaPotenciaPct = std::clamp(potenciaPct, 10, 100);
    inv.bombaEnMarcha = encender;
    inv.reiniciarManualTimer();

    const QString msg = encender
        ? QString("Bomba principal encendida al %1 %").arg(inv.bombaPotenciaPct)
        : "Bomba principal parada";
    emit datosCambiados();
    emit mensajeUsuario(msg, false);
    return true;
}

bool ControlInvernaderos::resetearBomba(int invId)
{
    auto &inv = invRef(invId);
    const QString rol = m_rol.isEmpty() ? "Operador" : m_rol;
    inv.bombaAveriada = false;
    inv.bombaEnMarcha = false;
    const int res = m_alarmas.resolverPorCondicion(inv.id(), Tipos::AveriaBomba, -1, rol);
    emit datosCambiados();
    emit mensajeUsuario(res > 0 ? "Bomba rearmada · Alarma resuelta" : "Bomba operativa", false);
    return true;
}

QVariantMap ControlInvernaderos::guardarConfig(int invId, int tempMax, int radMax,
                                               int tempMin, int sueloMin)
{
    QVariantMap resp;
    if (tempMax < 15 || tempMax > 45) {
        resp["ok"] = false;
        resp["error"] = "La temperatura de apertura debe estar entre 15 °C y 45 °C.";
        return resp;
    }
    if (tempMin < 0 || tempMin > 30) {
        resp["ok"] = false;
        resp["error"] = "La temperatura de calefacción debe estar entre 0 °C y 30 °C.";
        return resp;
    }
    if (tempMax < tempMin + 2) {
        resp["ok"] = false;
        resp["error"] = "El umbral de ventanas debe ser al menos 2 °C mayor que el de calefacción.";
        return resp;
    }
    if (radMax < 300 || radMax > 1000) {
        resp["ok"] = false;
        resp["error"] = "La radiación debe estar entre 300 W/m² y 1000 W/m².";
        return resp;
    }
    if (sueloMin < 0 || sueloMin > 100) {
        resp["ok"] = false;
        resp["error"] = "La humedad de riego debe estar entre 0 % y 100 %.";
        return resp;
    }

    auto &c = invRef(invId).config;
    c.tempMax = tempMax;
    c.radMax = radMax;
    c.tempMin = tempMin;
    c.sueloMin = sueloMin;

    emit datosCambiados();
    emit mensajeUsuario(QString("Umbrales guardados en Invernadero %1").arg(invId), false);
    resp["ok"] = true;
    resp["error"] = "";
    return resp;
}

void ControlInvernaderos::anadirFranja(int invId, int hora, int minuto, int duracionMin)
{
    auto &inv = invRef(invId);
    inv.franjas.append({ std::clamp(hora, 0, 23), std::clamp(minuto, 0, 59), std::clamp(duracionMin, 5, 180) });
    emit datosCambiados();
    emit mensajeUsuario("Franja horaria añadida", false);
}

void ControlInvernaderos::eliminarFranja(int invId, int idx)
{
    auto &inv = invRef(invId);
    if (idx < 0 || idx >= inv.franjas.size()) return;
    inv.franjas.removeAt(idx);
    emit datosCambiados();
}

bool ControlInvernaderos::reconocerAlarma(int alarmaId)
{
    const QString rol = m_rol.isEmpty() ? "Operador" : m_rol;
    const bool ok = m_alarmas.marcarReconocida(alarmaId, rol);
    if (ok) {
        emit datosCambiados();
        emit mensajeUsuario("Alarma reconocida (silenciada). Sigue activa hasta realizar la acción.", false);
    }
    return ok;
}

QVariantMap ControlInvernaderos::ejecutarAccionAlarma(int alarmaId)
{
    QVariantMap res;
    const auto a = m_alarmas.obtenerAlarma(alarmaId);
    if (a.isEmpty() || !a["activa"].toBool()) {
        res["ok"] = false;
        res["destino"] = "datos";
        return res;
    }

    const int invId = a["invernId"].toInt();
    const int tipo = a["tipo"].toInt();
    const int sector = a["sector"].toInt();
    const QString rol = m_rol.isEmpty() ? "Operador" : m_rol;
    auto &inv = invRef(invId);
    QString msg;
    QString destino = a["rutaDestino"].toString();
    if (destino.isEmpty()) destino = "acciones";

    switch (tipo) {
    case Tipos::TempAlta:
        inv.ventanasAbiertas = true;
        inv.ventanasManual = true;
        inv.ventanasAperturaPct = 100;
        inv.reiniciarManualTimer();
        msg = QString("Ventanas abiertas en Inv. %1 · Alarma resuelta").arg(invId);
        break;
    case Tipos::TempBaja:
        inv.calefaccionEncendida = true;
        inv.calefaccionManual = true;
        inv.calefaccionTempObj = std::max(inv.config.tempMin + 4, 20);
        inv.reiniciarManualTimer();
        msg = QString("Calefacción encendida en Inv. %1 · Alarma resuelta").arg(invId);
        break;
    case Tipos::ValvulaAtascada:
        if (sector >= 1 && sector <= Tipos::NUM_SECTORES) {
            inv.sectores[sector - 1].abierta = false;
            inv.sectores[sector - 1].atascada = false;
            inv.sectores[sector - 1].manual = true;
            inv.reiniciarManualTimer();
        }
        msg = QString("Válvula S%1 cerrada en Inv. %2 · Alarma resuelta").arg(sector).arg(invId);
        break;
    case Tipos::RadiacionExtrema:
        inv.mallaExtendida = true;
        inv.mallaManual = true;
        inv.mallaExtensionPct = 100;
        inv.reiniciarManualTimer();
        msg = QString("Malla extendida en Inv. %1 · Alarma resuelta").arg(invId);
        break;
    case Tipos::SueloSeco:
        if (sector >= 1 && sector <= Tipos::NUM_SECTORES && !inv.bombaAveriada) {
            inv.sectores[sector - 1].abierta = true;
            inv.sectores[sector - 1].alarmaSeco = false;
            inv.sectores[sector - 1].manual = true;
            inv.riegoActivo = true;
            inv.bombaEnMarcha = true;
            inv.reiniciarManualTimer();
        }
        msg = QString("Riego activado en S%1 (Inv. %2) · Alarma resuelta").arg(sector).arg(invId);
        break;
    case Tipos::AveriaBomba:
        inv.bombaAveriada = false;
        inv.bombaEnMarcha = false;
        msg = QString("Bomba rearmada en Inv. %1 · Alarma resuelta").arg(invId);
        break;
    case Tipos::SensorSinDatos:
        if (sector >= 1 && sector <= Tipos::NUM_SECTORES) {
            inv.sectores[sector - 1].sensorSinDatos = false;
            inv.sectores[sector - 1].humedadSuelo = inv.sueloBase;
        }
        msg = QString("Sensor S%1 restablecido en Inv. %2 · Alarma resuelta").arg(sector).arg(invId);
        break;
    default:
        msg = QString("Incidencia atendida en Inv. %1 · Alarma resuelta").arg(invId);
        destino = "alarmas";
        break;
    }

    m_alarmas.marcarResuelta(alarmaId, rol);
    emitirActualizacionHistoricos();
    emit datosCambiados();
    emit mensajeUsuario(msg, false);

    res["ok"] = true;
    res["invernId"] = invId;
    res["destino"] = destino;
    return res;
}

QVariantMap ControlInvernaderos::obtenerConfirmacionActuador(int invId, const QString &actuador, int valorParam) const
{
    const auto &inv = invCRef(invId);
    QVariantMap m;
    m["invernId"] = invId;
    m["actuador"] = actuador;

    if (actuador.startsWith("guardar:")) {
        const QString a = actuador.mid(8);
        QString nombre = "las ventanas", unidad = "%";
        int actual = inv.ventanasAperturaPct;
        bool activo = inv.ventanasAbiertas;
        if (a == "malla") { nombre = "la malla de sombreo"; actual = inv.mallaExtensionPct; activo = inv.mallaExtendida; }
        else if (a == "calefaccion") { nombre = "la calefacción"; unidad = "°C"; actual = inv.calefaccionTempObj; activo = inv.calefaccionEncendida; }
        else if (a == "riego") { nombre = "el riego"; unidad = "min"; actual = inv.riegoDuracionMin; activo = inv.riegoActivo; }
        m["pregunta"] = QString("¿Guardar los cambios de %1 del Invernadero %2?").arg(nombre).arg(invId);
        m["consecuencias"] = QStringList{
            QString("El valor pasará de %1 %3 a %2 %3").arg(actual).arg(valorParam).arg(unidad),
            activo ? "Se aplicará de inmediato" : "Ahora está parado: se pondrá en marcha con ese valor",
            "Pasará a manual (vuelve a automático a las 2 h)" };
        m["textoSi"] = "Sí, guardar cambios";
        return m;
    }

    if (actuador == "ventanas") {
        const bool abrir = !inv.ventanasAbiertas;
        const int pct = (valorParam >= 0) ? valorParam : inv.ventanasAperturaPct;
        m["pregunta"] = QString("¿%1 las ventanas del Invernadero %2%3?")
            .arg(abrir ? "Abrir" : "Cerrar")
            .arg(invId)
            .arg(abrir ? QString(" al %1 %").arg(pct) : "");
        m["consecuencias"] = abrir
            ? QStringList{ QString("Entrará aire exterior (%1 °C, %2 % HR)").arg(fmtDecimal(m_tempExt), fmtDecimal(m_humExt, 0)),
                           QString("Apertura seleccionada: %1 %").arg(pct),
                           "Las ventanas pasarán a manual (vuelven a automático a las 2 h)" }
            : QStringList{ "Se reducirá la ventilación natural",
                           "Puede aumentar la temperatura interior",
                           "Las ventanas permanecerán en manual (vuelven a automático a las 2 h)" };
        m["textoSi"] = abrir ? "Sí, abrir ventanas" : "Sí, cerrar ventanas";
    } else if (actuador == "calefaccion") {
        const bool encender = !inv.calefaccionEncendida;
        const int temp = (valorParam >= 0) ? valorParam : inv.calefaccionTempObj;
        m["pregunta"] = QString("¿%1 la calefacción del Invernadero %2%3?")
            .arg(encender ? "Encender" : "Apagar")
            .arg(invId)
            .arg(encender ? QString(" a %1 °C").arg(temp) : "");
        m["consecuencias"] = QStringList{
            encender ? QString("Subirá la temperatura interior hacia %1 °C").arg(temp) : "Dejará de aportar calor al cultivo",
            "Variará el consumo energético",
            "Pasará a manual (vuelve a automático a las 2 h)"
        };
        m["textoSi"] = encender ? "Sí, encender" : "Sí, apagar";
    } else if (actuador == "malla") {
        const bool ext = !inv.mallaExtendida;
        const int pct = (valorParam >= 0) ? valorParam : inv.mallaExtensionPct;
        m["pregunta"] = QString("¿%1 la malla de sombreo del Invernadero %2%3?")
            .arg(ext ? "Extender" : "Recoger")
            .arg(invId)
            .arg(ext ? QString(" al %1 %").arg(pct) : "");
        m["consecuencias"] = QStringList{
            ext ? QString("Se reducirá la radiación solar directa (extensión %1 %)").arg(pct) : "Aumentará la luz solar directa",
            "Pasará a manual (vuelve a automático a las 2 h)"
        };
        m["textoSi"] = ext ? "Sí, extender" : "Sí, recoger";
    } else {
        const bool regar = !inv.riegoActivo;
        const int mins = (valorParam >= 0) ? valorParam : inv.riegoDuracionMin;
        m["pregunta"] = QString("¿%1 el riego del Invernadero %2%3?")
            .arg(regar ? "Activar" : "Detener")
            .arg(invId)
            .arg(regar ? QString(" durante %1 min").arg(mins) : "");
        m["consecuencias"] = QStringList{
            regar ? QString("Se abrirán los sectores 1–6 durante %1 minutos").arg(mins) : "Se cerrarán los sectores y parará la bomba",
            "Pasará a manual (vuelve a automático a las 2 h)"
        };
        m["textoSi"] = regar ? "Sí, regar" : "Sí, detener";
    }
    return m;
}

int ControlInvernaderos::lanzarAlarmaEscenario(int invId, int tipo, int sector)
{
    const int idInv = std::clamp(invId, 1, 3);
    const int sec = std::clamp(sector, 1, Tipos::NUM_SECTORES);
    auto &inv = invRef(idInv);

    Tipos::RegistroAlarma a;
    a.invernId = idInv;
    a.hora = ahoraTexto();
    a.invernNombre = inv.nombreConCultivo();
    a.tipo = tipo;

    switch (tipo) {
    case Tipos::TempAlta:
        inv.tempInterior = 38.4;
        inv.ventanasAbiertas = false;
        a.sector = 0;
        a.prioridad = Tipos::NivelCritica;
        a.titulo = "Crítica · Temperatura muy alta";
        a.resumenCorto = QString("Inv. %1 temperatura alta").arg(idInv);
        a.causa = QString("38,4 °C (máximo %1 °C) con las ventanas cerradas").arg(inv.config.tempMax);
        a.consecuencia = "Estrés térmico y riesgo de pérdida de cosecha";
        a.pasos = { "Abrir las ventanas cenitales",
                    "Extender la malla de sombreo si la radiación es elevada",
                    "Comprobar en 10 min que la temperatura baja" };
        a.accionTexto = "Abrir ventanas";
        a.preguntaConfirm = QString("¿Abrir las ventanas del Invernadero %1?").arg(idInv);
        a.consecuenciasConfirm = {
            QString("Entrará aire exterior (%1 °C, %2 % HR)").arg(fmtDecimal(m_tempExt), fmtDecimal(m_humExt, 0)),
            "Bajará la humedad interior y se aliviará el calor",
            "Las ventanas pasarán a manual (vuelven a automático a las 2 h)"
        };
        a.textoSiConfirm = "Sí, abrir ventanas";
        a.rutaDestinoTrasAccion = "acciones";
        break;

    case Tipos::TempBaja:
        inv.tempInterior = 2.1;
        inv.calefaccionEncendida = false;
        a.sector = 0;
        a.prioridad = Tipos::NivelCritica;
        a.titulo = "Crítica · Temperatura muy baja (helada)";
        a.resumenCorto = QString("Inv. %1 helada / temp. baja").arg(idInv);
        a.causa = QString("2,1 °C (mínimo %1 °C) con la calefacción apagada").arg(inv.config.tempMin);
        a.consecuencia = "Daño grave por congelación en hojas y fruto";
        a.pasos = { "Encender inmediatamente la calefacción",
                    "Verificar que las ventanas cenitales están cerradas",
                    "Comprobar en 10 min que supera los 10 °C" };
        a.accionTexto = "Encender calefacción";
        a.preguntaConfirm = QString("¿Encender la calefacción del Invernadero %1?").arg(idInv);
        a.consecuenciasConfirm = {
            "Aumentará la temperatura interior hacia el umbral mínimo",
            "Se incrementará el consumo térmico",
            "La calefacción pasará a manual (vuelve a automático a las 2 h)"
        };
        a.textoSiConfirm = "Sí, encender calefacción";
        a.rutaDestinoTrasAccion = "acciones";
        break;

    case Tipos::ValvulaAtascada:
        inv.sectores[sec - 1].atascada = true;
        inv.sectores[sec - 1].abierta = true;
        inv.sectores[sec - 1].humedadSuelo = 91.0;
        inv.bombaEnMarcha = !inv.bombaAveriada;
        a.sector = sec;
        a.prioridad = Tipos::NivelAlta;
        a.titulo = QString("Alta · Válvula S%1 atascada").arg(sec);
        a.resumenCorto = QString("Inv. %1 aspersores S%2").arg(idInv).arg(sec);
        a.causa = QString("La válvula del sector %1 no responde (humedad del suelo 91 %)").arg(sec);
        a.consecuencia = "Encharcamiento, asfixia radicular y desperdicio de agua";
        a.pasos = { QString("Cerrar manualmente la válvula del sector %1").arg(sec),
                    "Revisar presión y solenoide en el esquema de riego",
                    "Avisar a mantenimiento si vuelve a bloquearse" };
        a.accionTexto = QString("Cerrar válvula S%1").arg(sec);
        a.preguntaConfirm = QString("¿Cerrar la válvula del sector %1 (Invernadero %2)?").arg(sec).arg(idInv);
        a.consecuenciasConfirm = {
            QString("Se cortará el agua del sector %1 (suelo al 91 %)").arg(sec),
            QString("El sector %1 quedará en pausa hasta su revisión").arg(sec),
            "La alarma quedará registrada como resuelta"
        };
        a.textoSiConfirm = "Sí, cerrar válvula";
        a.rutaDestinoTrasAccion = "esquema";
        break;

    case Tipos::RadiacionExtrema:
        m_radExt = 960.0;
        inv.mallaExtendida = false;
        a.sector = 0;
        a.prioridad = Tipos::NivelAlta;
        a.titulo = "Alta · Radiación solar extrema";
        a.resumenCorto = QString("Inv. %1 radiación 960 W/m²").arg(idInv);
        a.causa = QString("960 W/m² registrados (umbral %1 W/m²) con la malla recogida").arg(inv.config.radMax);
        a.consecuencia = "Quemaduras solares en hojas y aumento brusco del calor";
        a.pasos = { "Extender la malla de sombreo",
                    "Vigilar la temperatura interior en los próximos 15 min",
                    "Comprobar la humedad del suelo" };
        a.accionTexto = "Extender malla";
        a.preguntaConfirm = QString("¿Extender la malla de sombreo del Invernadero %1?").arg(idInv);
        a.consecuenciasConfirm = {
            "Se reducirá la radiación incidente en ~45 %",
            "Contribuirá a estabilizar la temperatura",
            "La malla pasará a manual (vuelve a automático a las 2 h)"
        };
        a.textoSiConfirm = "Sí, extender malla";
        a.rutaDestinoTrasAccion = "acciones";
        break;

    case Tipos::SueloSeco:
        inv.sectores[sec - 1].alarmaSeco = true;
        inv.sectores[sec - 1].abierta = false;
        inv.sectores[sec - 1].humedadSuelo = 18.0;
        a.sector = sec;
        a.prioridad = Tipos::NivelAlta;
        a.titulo = QString("Alta · Humedad de suelo muy baja (S%1)").arg(sec);
        a.resumenCorto = QString("Inv. %1 suelo seco S%2").arg(idInv).arg(sec);
        a.causa = QString("Sector %1 al 18 % (umbral mínimo %2 %)").arg(sec).arg(inv.config.sueloMin);
        a.consecuencia = "Marchitez y parada del crecimiento del cultivo";
        a.pasos = { QString("Activar el riego en el sector %1").arg(sec),
                    "Confirmar que la bomba arranca con presión normal",
                    "Verificar humedad pasados 20 min" };
        a.accionTexto = QString("Regar sector %1").arg(sec);
        a.preguntaConfirm = QString("¿Activar el riego en el sector %1 (Invernadero %2)?").arg(sec).arg(idInv);
        a.consecuenciasConfirm = {
            QString("Se abrirá la válvula S%1 y se pondrá en marcha la bomba").arg(sec),
            "La humedad del suelo subirá gradualmente",
            "El sector pasará a manual (vuelve a automático a las 2 h)"
        };
        a.textoSiConfirm = "Sí, activar riego";
        a.rutaDestinoTrasAccion = "esquema";
        break;

    case Tipos::AveriaBomba:
        inv.bombaAveriada = true;
        inv.bombaEnMarcha = false;
        a.sector = 0;
        a.prioridad = Tipos::NivelAlta;
        a.titulo = "Alta · Avería en bomba de riego";
        a.resumenCorto = QString("Inv. %1 bomba averiada").arg(idInv);
        a.causa = "Disparo térmico / fallo de presión en la bomba principal";
        a.consecuencia = "Sin riego disponible hasta su rearme o reparación";
        a.pasos = { "Comprobar visualmente ausencia de fugas o obstrucciones",
                    "Rearmar la bomba desde el esquema hidráulico",
                    "Si vuelve a disparar, avisar a mantenimiento" };
        a.accionTexto = "Rearmar bomba";
        a.preguntaConfirm = QString("¿Rearmar la bomba de riego del Invernadero %1?").arg(idInv);
        a.consecuenciasConfirm = {
            "Se restablecerá el circuito de bombeo",
            "Los sectores volverán a quedar listos para regar",
            "La incidencia quedará registrada como resuelta"
        };
        a.textoSiConfirm = "Sí, rearmar bomba";
        a.rutaDestinoTrasAccion = "esquema";
        break;

    case Tipos::SensorSinDatos:
    default:
        inv.sectores[sec - 1].sensorSinDatos = true;
        a.tipo = Tipos::SensorSinDatos;
        a.sector = sec;
        a.prioridad = Tipos::NivelMedia;
        a.titulo = QString("Media · Sensor S%1 sin datos").arg(sec);
        a.resumenCorto = QString("Inv. %1 sensor S%2 sin datos").arg(idInv).arg(sec);
        a.causa = QString("Sin lectura de humedad del sensor del sector %1 desde hace 12 min").arg(sec);
        a.consecuencia = "El riego automático del sector no dispone de medida fiable";
        a.pasos = { "Revisar conexión y batería de la sonda",
                    "Confirmar que no hay cableado dañado",
                    "Restablecer la lectura cuando esté operativo" };
        a.accionTexto = "Marcar revisado";
        a.preguntaConfirm = QString("¿Confirmar revisión del sensor S%1 (Invernadero %2)?").arg(sec).arg(idInv);
        a.consecuenciasConfirm = {
            QString("Se restablecerá la telemetría simulada del sensor S%1").arg(sec),
            "La alarma pasará a resuelta en el registro"
        };
        a.textoSiConfirm = "Sí, confirmar";
        a.rutaDestinoTrasAccion = "datos";
        break;
    }

    const int newId = m_alarmas.agregarAlarma(a);
    emitirActualizacionHistoricos();
    emit datosCambiados();
    emit nuevaAlarmaLanzada(newId, a.prioridad);
    return newId;
}

int ControlInvernaderos::lanzarAlarmaPersonalizada(int invId, int prioridad,
                                                   const QString &titulo,
                                                   const QString &causa,
                                                   const QString &consecuencia,
                                                   const QString &accionTexto)
{
    const int idInv = std::clamp(invId, 1, 3);
    const int prio = (prioridad == 1 || prioridad == 2 || prioridad == 3) ? prioridad : Tipos::NivelAlta;
    const QString prioTxt = (prio == 2) ? "Crítica" : (prio == 1 ? "Alta" : "Media");

    Tipos::RegistroAlarma a;
    a.invernId = idInv;
    a.sector = 0;
    a.tipo = Tipos::Personalizada;
    a.prioridad = prio;
    a.hora = ahoraTexto();
    a.invernNombre = invCRef(idInv).nombreConCultivo();
    a.titulo = QString("%1 · %2").arg(prioTxt, titulo.trimmed().isEmpty() ? "Incidencia manual" : titulo.trimmed());
    a.resumenCorto = QString("Inv. %1 · %2").arg(idInv).arg(titulo.trimmed().isEmpty() ? "Incidencia manual" : titulo.trimmed());
    a.causa = causa.trimmed().isEmpty() ? "Condición fuera de rango reportada por operador" : causa.trimmed();
    a.consecuencia = consecuencia.trimmed().isEmpty() ? "Requiere verificación en campo" : consecuencia.trimmed();
    a.pasos = { "Comprobar el invernadero afectado",
                "Ejecutar la acción correctiva indicada",
                "Confirmar la vuelta a normalidad" };
    a.accionTexto = accionTexto.trimmed().isEmpty() ? "Atender incidencia" : accionTexto.trimmed();
    a.preguntaConfirm = QString("¿Ejecutar «%1» en Invernadero %2?").arg(a.accionTexto).arg(idInv);
    a.consecuenciasConfirm = {
        "Se registrará la incidencia como atendida",
        "La alarma desaparecerá del panel activo"
    };
    a.textoSiConfirm = "Sí, confirmar";
    a.rutaDestinoTrasAccion = "alarmas";

    const int newId = m_alarmas.agregarAlarma(a);
    emit datosCambiados();
    emit nuevaAlarmaLanzada(newId, a.prioridad);
    return newId;
}

void ControlInvernaderos::limpiarAlarmasDemo()
{
    for (auto &inv : m_invs) {
        inv.tempInterior = inv.tempBase;
        inv.humAire = inv.humBase;
        inv.bombaAveriada = false;
        inv.bombaEnMarcha = false;
        inv.bombaManual = false;
        inv.bombaPotenciaPct = 100;
        inv.riegoActivo = false;
        inv.ventanasAbiertas = false;
        inv.mallaExtendida = false;
        inv.calefaccionEncendida = false;
        inv.ponerTodoAuto();
        for (int i = 0; i < Tipos::NUM_SECTORES; ++i) {
            inv.sectores[i].abierta = false;
            inv.sectores[i].atascada = false;
            inv.sectores[i].alarmaSeco = false;
            inv.sectores[i].sensorSinDatos = false;
            inv.sectores[i].manual = false;
            inv.sectores[i].aperturaPct = 100;
            inv.sectores[i].humedadSuelo = inv.sueloBase + (i % 2 == 0 ? 1.0 : -1.0);
        }
    }
    m_radExt = 685.0;
    m_alarmas.limpiarActivas("Reinicio demo");
    emitirActualizacionHistoricos();
    emit datosCambiados();
    emit mensajeUsuario("Demo reiniciada: sin alarmas activas", false);
}
