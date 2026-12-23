QT += core gui qml quick quickcontrols2 widgets charts

CONFIG += c++17

TARGET = appInvernaderos
TEMPLATE = app

INCLUDEPATH += src

SOURCES += \
    src/main.cpp \
    src/invernadero.cpp \
    src/alarmasmodel.cpp \
    src/historicosmodel.cpp \
    src/controlinvernaderos.cpp

HEADERS += \
    src/tipos.h \
    src/invernadero.h \
    src/alarmasmodel.h \
    src/historicosmodel.h \
    src/controlinvernaderos.h

RESOURCES += qml.qrc

# En Windows/MSVC evita avisos de codificacion UTF-8 con tildes y simbolos
win32-msvc*: QMAKE_CXXFLAGS += /utf-8