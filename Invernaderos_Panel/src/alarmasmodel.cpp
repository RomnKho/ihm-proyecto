#include "alarmasmodel.h"

AlarmasModel::AlarmasModel(QObject *parent)
    : QAbstractListModel(parent)
{
    cargarHistoricoResueltoInicial();
}

void AlarmasModel::cargarHistoricoResueltoInicial()
{
    auto addHist = [this](const QString &fecha, const QString &hora,
                          const QString &prioTxt, const QString &resumen,
                          const QString &resueltaPor, int invId, int tipo, int prioOrig) {
        Tipos::RegistroAlarma a;
        a.id = m_siguienteId++;
        a.invernId = invId;
        a.tipo = tipo;
        a.prioridad = Tipos::NivelNormal;
        a.prioridadOriginal = prioOrig;
        a.fechaCorta = fecha;
        a.hora = hora;
        a.titulo = prioTxt + " · " + resumen;
        a.resumenCorto = resumen;
        a.invernNombre = QString("Invernadero %1").arg(invId);
        a.activa = false;
        a.reconocida = true;
        a.reconocidaPor = resueltaPor;
        a.resuelta = true;
        a.resueltaPor = resueltaPor;
        m_registros.append(a);
    };

    addHist("18/12", "04:10", "Crítica", "Inv. 1 helada", "Agricultor", 1, Tipos::TempBaja, Tipos::NivelCritica);
    addHist("15/12", "18:02", "Alta", "Inv. 2 bomba parada", "Mantenimiento", 2, Tipos::AveriaBomba, Tipos::NivelAlta);
    addHist("12/12", "11:40", "Media", "Inv. 3 sensor S5 sin datos", "Agricultor", 3, Tipos::SensorSinDatos, Tipos::NivelMedia);
}

int AlarmasModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_registros.size();
}

QVariant AlarmasModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_registros.size())
        return {};

    const auto &a = m_registros.at(index.row());
    auto prioTexto = [](int p) -> QString {
        if (p == Tipos::NivelCritica) return "Crítica";
        if (p == Tipos::NivelAlta)    return "Alta";
        if (p == Tipos::NivelMedia)   return "Media";
        return "Resuelta";
    };

    switch (role) {
    case AlarmaIdRole:           return a.id;
    case InvernIdRole:           return a.invernId;
    case SectorRole:             return a.sector;
    case TipoRole:               return a.tipo;
    case PrioridadRole:          return a.activa ? a.prioridad : Tipos::NivelNormal;
    case PrioridadTextoRole:     return prioTexto(a.prioridadOriginal);
    case HoraRole:               return a.hora;
    case TituloRole:             return a.titulo;
    case ResumenFilaRole: {
        const QString prefijo = a.fechaCorta.isEmpty() ? QString("Hoy %1").arg(a.hora)
                                                       : QString("%1 %2").arg(a.fechaCorta, a.hora);
        return QString("%1 · %2 · %3").arg(prefijo, prioTexto(a.prioridadOriginal), a.resumenCorto);
    }
    case EstadoTextoRole: {
        if (a.resuelta)
            return QString("Resuelta · %1").arg(a.resueltaPor);
        if (a.reconocida)
            return QString("Reconocida · %1").arg(a.reconocidaPor);
        return "Activa";
    }
    case InvernNombreRole:         return a.invernNombre;
    case CausaRole:                return a.causa;
    case ConsecuenciaRole:         return a.consecuencia;
    case PasosRole:                return a.pasos;
    case AccionTextoRole:          return a.accionTexto;
    case PreguntaConfirmRole:      return a.preguntaConfirm;
    case ConsecuenciasConfirmRole: return a.consecuenciasConfirm;
    case TextoSiConfirmRole:       return a.textoSiConfirm;
    case ActivaRole:               return a.activa;
    case ReconocidaRole:           return a.reconocida;
    case ReconocidaPorRole:        return a.reconocidaPor;
    case ResueltaRole:             return a.resuelta;
    case ResueltaPorRole:          return a.resueltaPor;
    default:                       return {};
    }
}

QHash<int, QByteArray> AlarmasModel::roleNames() const
{
    return {
        { AlarmaIdRole, "alarmaId" },
        { InvernIdRole, "invernId" },
        { SectorRole, "sector" },
        { TipoRole, "tipo" },
        { PrioridadRole, "prioridad" },
        { PrioridadTextoRole, "prioridadTexto" },
        { HoraRole, "hora" },
        { TituloRole, "titulo" },
        { ResumenFilaRole, "resumenFila" },
        { EstadoTextoRole, "estadoTexto" },
        { InvernNombreRole, "invernNombre" },
        { CausaRole, "causa" },
        { ConsecuenciaRole, "consecuencia" },
        { PasosRole, "pasos" },
        { AccionTextoRole, "accionTexto" },
        { PreguntaConfirmRole, "preguntaConfirm" },
        { ConsecuenciasConfirmRole, "consecuenciasConfirm" },
        { TextoSiConfirmRole, "textoSiConfirm" },
        { ActivaRole, "activa" },
        { ReconocidaRole, "reconocida" },
        { ReconocidaPorRole, "reconocidaPor" },
        { ResueltaRole, "resuelta" },
        { ResueltaPorRole, "resueltaPor" }
    };
}

int AlarmasModel::totalActivas() const
{
    int n = 0;
    for (const auto &a : m_registros)
        if (a.activa) ++n;
    return n;
}

int AlarmasModel::totalSinReconocer() const
{
    int n = 0;
    for (const auto &a : m_registros)
        if (a.activa && !a.reconocida) ++n;
    return n;
}

int AlarmasModel::alarmaPrioritariaId() const
{
    auto peso = [](const Tipos::RegistroAlarma &a) -> int {
        int p = 0;
        if (a.prioridadOriginal == Tipos::NivelCritica) p = 30;
        else if (a.prioridadOriginal == Tipos::NivelAlta) p = 20;
        else if (a.prioridadOriginal == Tipos::NivelMedia) p = 10;
        if (!a.reconocida) p += 5;
        return p;
    };

    int bestId = -1;
    int bestScore = -1;
    for (const auto &a : m_registros) {
        if (!a.activa) continue;
        const int s = peso(a);
        if (s > bestScore) {
            bestScore = s;
            bestId = a.id;
        }
    }
    return bestId;
}

int AlarmasModel::agregarAlarma(Tipos::RegistroAlarma a)
{
    a.id = m_siguienteId++;
    a.activa = true;
    a.resuelta = false;
    a.prioridadOriginal = a.prioridad;

    beginInsertRows(QModelIndex(), 0, 0);
    m_registros.prepend(a);
    endInsertRows();

    notificarCambio();
    return a.id;
}

bool AlarmasModel::marcarReconocida(int id, const QString &rol)
{
    const int idx = buscarIndice(id);
    if (idx < 0 || !m_registros[idx].activa)
        return false;

    if (!m_registros[idx].reconocida) {
        m_registros[idx].reconocida = true;
        m_registros[idx].reconocidaPor = rol.isEmpty() ? "Operador" : rol;
        const QModelIndex mi = index(idx, 0);
        emit dataChanged(mi, mi);
        notificarCambio();
    }
    return true;
}

bool AlarmasModel::marcarResuelta(int id, const QString &rol)
{
    const int idx = buscarIndice(id);
    if (idx < 0 || !m_registros[idx].activa)
        return false;

    m_registros[idx].activa = false;
    m_registros[idx].resuelta = true;
    m_registros[idx].prioridad = Tipos::NivelNormal;
    m_registros[idx].resueltaPor = rol.isEmpty() ? "Operador" : rol;

    const QModelIndex mi = index(idx, 0);
    emit dataChanged(mi, mi);
    notificarCambio();
    return true;
}

int AlarmasModel::resolverPorCondicion(int invernId, int tipo, int sector, const QString &rol)
{
    int resueltas = 0;
    for (int i = 0; i < m_registros.size(); ++i) {
        auto &a = m_registros[i];
        if (!a.activa) continue;
        if (a.invernId == invernId && a.tipo == tipo && (sector < 0 || a.sector == sector)) {
            a.activa = false;
            a.resuelta = true;
            a.prioridad = Tipos::NivelNormal;
            a.resueltaPor = rol.isEmpty() ? "Operador" : rol;
            const QModelIndex mi = index(i, 0);
            emit dataChanged(mi, mi);
            ++resueltas;
        }
    }
    if (resueltas > 0)
        notificarCambio();
    return resueltas;
}

void AlarmasModel::limpiarActivas(const QString &rol)
{
    bool cambio = false;
    for (int i = 0; i < m_registros.size(); ++i) {
        if (m_registros[i].activa) {
            m_registros[i].activa = false;
            m_registros[i].resuelta = true;
            m_registros[i].prioridad = Tipos::NivelNormal;
            m_registros[i].resueltaPor = rol;
            cambio = true;
        }
    }
    if (cambio) {
        emit dataChanged(index(0, 0), index(m_registros.size() - 1, 0));
        notificarCambio();
    }
}

bool AlarmasModel::hayAlarmaDeTipo(int invernId, int tipo, int sector) const
{
    for (const auto &a : m_registros) {
        if (a.activa && a.invernId == invernId && a.tipo == tipo) {
            if (sector < 0 || a.sector == sector)
                return true;
        }
    }
    return false;
}

int AlarmasModel::nivelInvernadero(int invernId) const
{
    int best = Tipos::NivelNormal;
    for (const auto &a : m_registros) {
        if (!a.activa || a.invernId != invernId) continue;
        if (a.prioridadOriginal == Tipos::NivelCritica) return Tipos::NivelCritica;
        if (a.prioridadOriginal == Tipos::NivelAlta) best = Tipos::NivelAlta;
        else if (a.prioridadOriginal == Tipos::NivelMedia && best == Tipos::NivelNormal) best = Tipos::NivelMedia;
    }
    return best;
}

int AlarmasModel::idAlarmaInvernadero(int invernId, int tipo, int sector) const
{
    for (const auto &a : m_registros) {
        if (!a.activa || a.invernId != invernId) continue;
        if (tipo >= 0 && a.tipo != tipo) continue;
        if (sector >= 0 && a.sector != sector) continue;
        return a.id;
    }
    return -1;
}

QVariantMap AlarmasModel::aMapa(const Tipos::RegistroAlarma &a) const
{
    auto prioTexto = [](int p) -> QString {
        if (p == Tipos::NivelCritica) return "Crítica";
        if (p == Tipos::NivelAlta)    return "Alta";
        if (p == Tipos::NivelMedia)   return "Media";
        return "Resuelta";
    };

    QVariantMap m;
    m["alarmaId"] = a.id;
    m["invernId"] = a.invernId;
    m["sector"] = a.sector;
    m["tipo"] = a.tipo;
    m["prioridad"] = a.activa ? a.prioridadOriginal : Tipos::NivelNormal;
    m["prioridadOriginal"] = a.prioridadOriginal;
    m["prioridadTexto"] = prioTexto(a.prioridadOriginal);
    m["hora"] = a.hora;
    m["titulo"] = a.titulo;
    m["resumenCorto"] = a.resumenCorto;
    m["invernNombre"] = a.invernNombre;
    m["causa"] = a.causa;
    m["consecuencia"] = a.consecuencia;
    m["pasos"] = a.pasos;
    m["accionTexto"] = a.accionTexto;
    m["preguntaConfirm"] = a.preguntaConfirm;
    m["consecuenciasConfirm"] = a.consecuenciasConfirm;
    m["textoSiConfirm"] = a.textoSiConfirm;
    m["rutaDestino"] = a.rutaDestinoTrasAccion;
    m["activa"] = a.activa;
    m["reconocida"] = a.reconocida;
    m["reconocidaPor"] = a.reconocidaPor;
    m["resuelta"] = a.resuelta;
    m["resueltaPor"] = a.resueltaPor;
    return m;
}

QVariantMap AlarmasModel::obtenerAlarma(int id) const
{
    const int idx = buscarIndice(id);
    if (idx < 0)
        return {};
    return aMapa(m_registros.at(idx));
}

QVariantMap AlarmasModel::alarmaPrioritaria() const
{
    const int id = alarmaPrioritariaId();
    if (id < 0)
        return {};
    return obtenerAlarma(id);
}

QVariantList AlarmasModel::listaActivasResumen() const
{
    QVariantList lista;
    for (const auto &a : m_registros) {
        if (a.activa)
            lista.append(aMapa(a));
    }
    return lista;
}

int AlarmasModel::buscarIndice(int id) const
{
    for (int i = 0; i < m_registros.size(); ++i) {
        if (m_registros.at(i).id == id)
            return i;
    }
    return -1;
}

void AlarmasModel::notificarCambio()
{
    ++m_revision;
    emit alarmasCambiadas();
}
