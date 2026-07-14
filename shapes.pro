QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    circle.cpp \
    drawingarea.cpp \
    ellipse.cpp \
    freepaint.cpp \
    line.cpp \
    main.cpp \
    mainwindow.cpp \
    rect.cpp \
    shape.cpp

HEADERS += \
    circle.h \
    drawingarea.h \
    ellipse.h \
    freepaint.h \
    line.h \
    mainwindow.h \
    rect.h \
    shape.h

FORMS += \
    drawingarea.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
