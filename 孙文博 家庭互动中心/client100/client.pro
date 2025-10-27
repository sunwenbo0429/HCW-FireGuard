QT       += core gui network multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    abs.cpp \
    main.cpp \
    mythread.cpp \
    pack.cpp \
    userinterface.cpp \
    widget.cpp \
    myqlabel.cpp \
    mytablelist.cpp \
    mymessage.cpp \
    frienditem.cpp \
    audioinput.cpp \
    audiooutput.cpp \
    form1.cpp \
    form2.cpp

HEADERS += \
    abs.h \
    mythread.h \
    pack.h \
    userinterface.h \
    widget.h \
    myqlabel.h \
    mytablelist.h \
    mymessage.h \
    frienditem.h \
    audioinput.h \
    audiooutput.h \
    form1.h \
    form2.h

FORMS += \
    userinterface.ui \
    widget.ui \
    mymessage.ui \
    frienditem.ui \
    form1.ui \
    form2.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    qrc.qrc

DISTFILES += \
    qrc/LoginWidget.qss
