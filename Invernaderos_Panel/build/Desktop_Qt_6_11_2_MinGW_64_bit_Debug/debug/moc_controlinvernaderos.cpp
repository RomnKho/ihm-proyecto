/****************************************************************************
** Meta object code from reading C++ file 'controlinvernaderos.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/controlinvernaderos.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'controlinvernaderos.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN19ControlInvernaderosE_t {};
} // unnamed namespace

template <> constexpr inline auto ControlInvernaderos::qt_create_metaobjectdata<qt_meta_tag_ZN19ControlInvernaderosE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ControlInvernaderos",
        "sesionCambiada",
        "",
        "datosCambiados",
        "simulacionCambiada",
        "mensajeUsuario",
        "texto",
        "esError",
        "nuevaAlarmaLanzada",
        "alarmaId",
        "prioridad",
        "tickSimulacion",
        "iniciarSesion",
        "pin",
        "cerrarSesion",
        "resumenGeneral",
        "QVariantList",
        "detalleInvernadero",
        "invId",
        "estadoActuadores",
        "QVariantMap",
        "estadoEsquema",
        "textoEstadoCabecera",
        "obtenerConfig",
        "obtenerFranjas",
        "fmtDecimal",
        "valor",
        "decimales",
        "ponerTodoAuto",
        "ponerTodoManual",
        "cambiarModoActuador",
        "actuador",
        "manual",
        "accionarActuador",
        "valorParam",
        "cambiarModoValvula",
        "sectorIdx",
        "cerrarValvula",
        "abrirValvula",
        "aperturaPct",
        "cambiarModoBomba",
        "accionarBomba",
        "encender",
        "potenciaPct",
        "resetearBomba",
        "guardarConfig",
        "tempMax",
        "radMax",
        "tempMin",
        "sueloMin",
        "anadirFranja",
        "hora",
        "minuto",
        "duracionMin",
        "eliminarFranja",
        "idx",
        "reconocerAlarma",
        "ejecutarAccionAlarma",
        "obtenerConfirmacionActuador",
        "lanzarAlarmaEscenario",
        "tipo",
        "sector",
        "lanzarAlarmaPersonalizada",
        "titulo",
        "causa",
        "consecuencia",
        "accionTexto",
        "limpiarAlarmasDemo",
        "usuarioRol",
        "horaActual",
        "tempExterior",
        "humExterior",
        "radiacionExterior",
        "simulacionActiva",
        "versionDatos"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'sesionCambiada'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'datosCambiados'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'simulacionCambiada'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'mensajeUsuario'
        QtMocHelpers::SignalData<void(const QString &, bool)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 6 }, { QMetaType::Bool, 7 },
        }}),
        // Signal 'nuevaAlarmaLanzada'
        QtMocHelpers::SignalData<void(int, int)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 9 }, { QMetaType::Int, 10 },
        }}),
        // Slot 'tickSimulacion'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Method 'iniciarSesion'
        QtMocHelpers::MethodData<bool(const QString &)>(12, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 13 },
        }}),
        // Method 'cerrarSesion'
        QtMocHelpers::MethodData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'resumenGeneral'
        QtMocHelpers::MethodData<QVariantList() const>(15, 2, QMC::AccessPublic, 0x80000000 | 16),
        // Method 'detalleInvernadero'
        QtMocHelpers::MethodData<QVariantList(int) const>(17, 2, QMC::AccessPublic, 0x80000000 | 16, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'estadoActuadores'
        QtMocHelpers::MethodData<QVariantMap(int) const>(19, 2, QMC::AccessPublic, 0x80000000 | 20, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'estadoEsquema'
        QtMocHelpers::MethodData<QVariantMap(int) const>(21, 2, QMC::AccessPublic, 0x80000000 | 20, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'textoEstadoCabecera'
        QtMocHelpers::MethodData<QString(int) const>(22, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'obtenerConfig'
        QtMocHelpers::MethodData<QVariantMap(int) const>(23, 2, QMC::AccessPublic, 0x80000000 | 20, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'obtenerFranjas'
        QtMocHelpers::MethodData<QVariantList(int) const>(24, 2, QMC::AccessPublic, 0x80000000 | 16, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'fmtDecimal'
        QtMocHelpers::MethodData<QString(double, int) const>(25, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Double, 26 }, { QMetaType::Int, 27 },
        }}),
        // Method 'fmtDecimal'
        QtMocHelpers::MethodData<QString(double) const>(25, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::QString, {{
            { QMetaType::Double, 26 },
        }}),
        // Method 'ponerTodoAuto'
        QtMocHelpers::MethodData<void(int)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'ponerTodoManual'
        QtMocHelpers::MethodData<void(int)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'cambiarModoActuador'
        QtMocHelpers::MethodData<void(int, const QString &, bool)>(30, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 18 }, { QMetaType::QString, 31 }, { QMetaType::Bool, 32 },
        }}),
        // Method 'accionarActuador'
        QtMocHelpers::MethodData<bool(int, const QString &, int)>(33, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 18 }, { QMetaType::QString, 31 }, { QMetaType::Int, 34 },
        }}),
        // Method 'accionarActuador'
        QtMocHelpers::MethodData<bool(int, const QString &)>(33, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Bool, {{
            { QMetaType::Int, 18 }, { QMetaType::QString, 31 },
        }}),
        // Method 'cambiarModoValvula'
        QtMocHelpers::MethodData<void(int, int, bool)>(35, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 36 }, { QMetaType::Bool, 32 },
        }}),
        // Method 'cerrarValvula'
        QtMocHelpers::MethodData<bool(int, int)>(37, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 36 },
        }}),
        // Method 'abrirValvula'
        QtMocHelpers::MethodData<bool(int, int, int)>(38, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 36 }, { QMetaType::Int, 39 },
        }}),
        // Method 'abrirValvula'
        QtMocHelpers::MethodData<bool(int, int)>(38, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Bool, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 36 },
        }}),
        // Method 'cambiarModoBomba'
        QtMocHelpers::MethodData<void(int, bool)>(40, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 18 }, { QMetaType::Bool, 32 },
        }}),
        // Method 'accionarBomba'
        QtMocHelpers::MethodData<bool(int, bool, int)>(41, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 18 }, { QMetaType::Bool, 42 }, { QMetaType::Int, 43 },
        }}),
        // Method 'accionarBomba'
        QtMocHelpers::MethodData<bool(int, bool)>(41, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Bool, {{
            { QMetaType::Int, 18 }, { QMetaType::Bool, 42 },
        }}),
        // Method 'resetearBomba'
        QtMocHelpers::MethodData<bool(int)>(44, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 18 },
        }}),
        // Method 'guardarConfig'
        QtMocHelpers::MethodData<QVariantMap(int, int, int, int, int)>(45, 2, QMC::AccessPublic, 0x80000000 | 20, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 46 }, { QMetaType::Int, 47 }, { QMetaType::Int, 48 },
            { QMetaType::Int, 49 },
        }}),
        // Method 'anadirFranja'
        QtMocHelpers::MethodData<void(int, int, int, int)>(50, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 51 }, { QMetaType::Int, 52 }, { QMetaType::Int, 53 },
        }}),
        // Method 'eliminarFranja'
        QtMocHelpers::MethodData<void(int, int)>(54, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 55 },
        }}),
        // Method 'reconocerAlarma'
        QtMocHelpers::MethodData<bool(int)>(56, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 9 },
        }}),
        // Method 'ejecutarAccionAlarma'
        QtMocHelpers::MethodData<QVariantMap(int)>(57, 2, QMC::AccessPublic, 0x80000000 | 20, {{
            { QMetaType::Int, 9 },
        }}),
        // Method 'obtenerConfirmacionActuador'
        QtMocHelpers::MethodData<QVariantMap(int, const QString &, int) const>(58, 2, QMC::AccessPublic, 0x80000000 | 20, {{
            { QMetaType::Int, 18 }, { QMetaType::QString, 31 }, { QMetaType::Int, 34 },
        }}),
        // Method 'obtenerConfirmacionActuador'
        QtMocHelpers::MethodData<QVariantMap(int, const QString &) const>(58, 2, QMC::AccessPublic | QMC::MethodCloned, 0x80000000 | 20, {{
            { QMetaType::Int, 18 }, { QMetaType::QString, 31 },
        }}),
        // Method 'lanzarAlarmaEscenario'
        QtMocHelpers::MethodData<int(int, int, int)>(59, 2, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 60 }, { QMetaType::Int, 61 },
        }}),
        // Method 'lanzarAlarmaEscenario'
        QtMocHelpers::MethodData<int(int, int)>(59, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Int, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 60 },
        }}),
        // Method 'lanzarAlarmaPersonalizada'
        QtMocHelpers::MethodData<int(int, int, const QString &, const QString &, const QString &, const QString &)>(62, 2, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::Int, 18 }, { QMetaType::Int, 10 }, { QMetaType::QString, 63 }, { QMetaType::QString, 64 },
            { QMetaType::QString, 65 }, { QMetaType::QString, 66 },
        }}),
        // Method 'limpiarAlarmasDemo'
        QtMocHelpers::MethodData<void()>(67, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'usuarioRol'
        QtMocHelpers::PropertyData<QString>(68, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'horaActual'
        QtMocHelpers::PropertyData<QString>(69, QMetaType::QString, QMC::DefaultPropertyFlags, 1),
        // property 'tempExterior'
        QtMocHelpers::PropertyData<double>(70, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'humExterior'
        QtMocHelpers::PropertyData<double>(71, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'radiacionExterior'
        QtMocHelpers::PropertyData<double>(72, QMetaType::Double, QMC::DefaultPropertyFlags, 1),
        // property 'simulacionActiva'
        QtMocHelpers::PropertyData<bool>(73, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
        // property 'versionDatos'
        QtMocHelpers::PropertyData<int>(74, QMetaType::Int, QMC::DefaultPropertyFlags, 1),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ControlInvernaderos, qt_meta_tag_ZN19ControlInvernaderosE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ControlInvernaderos::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19ControlInvernaderosE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19ControlInvernaderosE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN19ControlInvernaderosE_t>.metaTypes,
    nullptr
} };

void ControlInvernaderos::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ControlInvernaderos *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->sesionCambiada(); break;
        case 1: _t->datosCambiados(); break;
        case 2: _t->simulacionCambiada(); break;
        case 3: _t->mensajeUsuario((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 4: _t->nuevaAlarmaLanzada((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 5: _t->tickSimulacion(); break;
        case 6: { bool _r = _t->iniciarSesion((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 7: _t->cerrarSesion(); break;
        case 8: { QVariantList _r = _t->resumenGeneral();
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 9: { QVariantList _r = _t->detalleInvernadero((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 10: { QVariantMap _r = _t->estadoActuadores((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 11: { QVariantMap _r = _t->estadoEsquema((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 12: { QString _r = _t->textoEstadoCabecera((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 13: { QVariantMap _r = _t->obtenerConfig((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 14: { QVariantList _r = _t->obtenerFranjas((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 15: { QString _r = _t->fmtDecimal((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 16: { QString _r = _t->fmtDecimal((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 17: _t->ponerTodoAuto((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->ponerTodoManual((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 19: _t->cambiarModoActuador((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3]))); break;
        case 20: { bool _r = _t->accionarActuador((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 21: { bool _r = _t->accionarActuador((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 22: _t->cambiarModoValvula((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3]))); break;
        case 23: { bool _r = _t->cerrarValvula((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 24: { bool _r = _t->abrirValvula((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 25: { bool _r = _t->abrirValvula((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 26: _t->cambiarModoBomba((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 27: { bool _r = _t->accionarBomba((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 28: { bool _r = _t->accionarBomba((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 29: { bool _r = _t->resetearBomba((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 30: { QVariantMap _r = _t->guardarConfig((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[5])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 31: _t->anadirFranja((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[4]))); break;
        case 32: _t->eliminarFranja((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 33: { bool _r = _t->reconocerAlarma((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 34: { QVariantMap _r = _t->ejecutarAccionAlarma((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 35: { QVariantMap _r = _t->obtenerConfirmacionActuador((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 36: { QVariantMap _r = _t->obtenerConfirmacionActuador((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 37: { int _r = _t->lanzarAlarmaEscenario((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 38: { int _r = _t->lanzarAlarmaEscenario((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 39: { int _r = _t->lanzarAlarmaPersonalizada((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[6])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 40: _t->limpiarAlarmasDemo(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (ControlInvernaderos::*)()>(_a, &ControlInvernaderos::sesionCambiada, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (ControlInvernaderos::*)()>(_a, &ControlInvernaderos::datosCambiados, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (ControlInvernaderos::*)()>(_a, &ControlInvernaderos::simulacionCambiada, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (ControlInvernaderos::*)(const QString & , bool )>(_a, &ControlInvernaderos::mensajeUsuario, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (ControlInvernaderos::*)(int , int )>(_a, &ControlInvernaderos::nuevaAlarmaLanzada, 4))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->usuarioRol(); break;
        case 1: *reinterpret_cast<QString*>(_v) = _t->horaActual(); break;
        case 2: *reinterpret_cast<double*>(_v) = _t->tempExterior(); break;
        case 3: *reinterpret_cast<double*>(_v) = _t->humExterior(); break;
        case 4: *reinterpret_cast<double*>(_v) = _t->radiacionExterior(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->simulacionActiva(); break;
        case 6: *reinterpret_cast<int*>(_v) = _t->versionDatos(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 5: _t->setSimulacionActiva(*reinterpret_cast<bool*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *ControlInvernaderos::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ControlInvernaderos::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19ControlInvernaderosE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ControlInvernaderos::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 41)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 41;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 41)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 41;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void ControlInvernaderos::sesionCambiada()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void ControlInvernaderos::datosCambiados()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void ControlInvernaderos::simulacionCambiada()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void ControlInvernaderos::mensajeUsuario(const QString & _t1, bool _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2);
}

// SIGNAL 4
void ControlInvernaderos::nuevaAlarmaLanzada(int _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2);
}
QT_WARNING_POP
