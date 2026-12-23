#ifndef ALARMASMODEL_H
#define ALARMASMODEL_H

#include "tipos.h"
#include <QAbstractListModel>
#include <QVariantMap>
#include <QVector>

class AlarmasModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int totalActivas READ totalActivas NOTIFY alarmasCambiadas)
    Q_PROPERTY(int totalSinReconocer READ totalSinReconocer NOTIFY alarmasCambiadas)
    Q_PROPERTY(bool hayAlarmaActiva READ hayAlarmaActiva NOTIFY alarmasCambiadas)
    Q_PROPERTY(int alarmaPrioritariaId READ alarmaPrioritariaId NOTIFY alarmasCambiadas)
    Q_PROPERTY(int revision READ revision NOTIFY alarmasCambiadas)

public:
    enum Roles {
        AlarmaIdRole = Qt::UserRole + 1,
        InvernIdRole,
        SectorRole,
        TipoRole,
        PrioridadRole,
        PrioridadTextoRole,
        HoraRole,
        TituloRole,
        ResumenFilaRole,
        EstadoTextoRole,
        InvernNombreRole,
        CausaRole,
        ConsecuenciaRole,
        PasosRole,
        AccionTextoRole,
        PreguntaConfirmRole,
        ConsecuenciasConfirmRole,
        TextoSiConfirmRole,
        ActivaRole,
        ReconocidaRole,
        ReconocidaPorRole,
        ResueltaRole,
        ResueltaPorRole
    };

    explicit AlarmasModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int totalActivas() const;
    int totalSinReconocer() const;
    bool hayAlarmaActiva() const { return totalActivas() > 0; }
    int alarmaPrioritariaId() const;
    int revision() const { return m_revision; }

    int agregarAlarma(Tipos::RegistroAlarma a);
    bool marcarReconocida(int id, const QString &rol);
    bool marcarResuelta(int id, const QString &rol);
    int resolverPorCondicion(int invernId, int tipo, int sector, const QString &rol);
    void limpiarActivas(const QString &rol);
    bool hayAlarmaDeTipo(int invernId, int tipo, int sector = -1) const;
    int nivelInvernadero(int invernId) const;
    int idAlarmaInvernadero(int invernId, int tipo = -1, int sector = -1) const;
    const QVector<Tipos::RegistroAlarma> &registros() const { return m_registros; }

    Q_INVOKABLE QVariantMap obtenerAlarma(int id) const;
    Q_INVOKABLE QVariantMap alarmaPrioritaria() const;
    Q_INVOKABLE QVariantList listaActivasResumen() const;

signals:
    void alarmasCambiadas();

private:
    QVariantMap aMapa(const Tipos::RegistroAlarma &a) const;
    int buscarIndice(int id) const;
    void notificarCambio();
    void cargarHistoricoResueltoInicial();

    QVector<Tipos::RegistroAlarma> m_registros;
    int m_siguienteId = 1;
    int m_revision = 0;
};

#endif // ALARMASMODEL_H
