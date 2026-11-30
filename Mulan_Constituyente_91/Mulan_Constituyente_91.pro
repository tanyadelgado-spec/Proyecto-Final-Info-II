QT += core gui widgets multimedia
CONFIG += c++17
msvc:QMAKE_CXXFLAGS += /utf-8   # fuentes en UTF-8 (tildes y comillas «»)
TARGET    = MulanConstituyente91
TEMPLATE  = app

INCLUDEPATH += Headers

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    agentemushu.cpp \
    audio.cpp \
    entidades.cpp \
    fisica.cpp \
    main.cpp \
    mainwindow.cpp \
    manejocolision.cpp \
    mulan.cpp \
    mushu.cpp \
    nivel.cpp \
    nivel1plataformas.cpp \
    nivel2asamblea.cpp

HEADERS += \
    agentemushu.h \
    audio.h \
    entidad.h \
    entidades.h \
    estadojuego.h \
    fisica.h \
    imagen.h \
    mainwindow.h \
    manejocolision.h \
    mulan.h \
    mushu.h \
    nivel.h \
    nivel1plataformas.h \
    nivel2asamblea.h

FORMS += \
    mainwindow.ui


RESOURCES += Resources/recursos.qrc \
    Resources/recursos.qrc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


