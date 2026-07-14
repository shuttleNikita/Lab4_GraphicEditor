QT += testlib
QT += widgets
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

SOURCES +=  tst_shapestest.cpp \
            ../shape.cpp \
            ../circle.cpp \
            ../drawingarea.cpp \
            ../ellipse.cpp \
            ../line.cpp \
            ../mainwindow.cpp \
            ../rect.cpp \
            ../freepaint.cpp

HEADERS += ../shape.h \
            ../circle.h \
            ../drawingarea.h \
            ../ellipse.h \
            ../line.h \
            ../mainwindow.h \
            ../rect.h

FORMS += ../mainwindow.ui \
            ../drawingarea.ui