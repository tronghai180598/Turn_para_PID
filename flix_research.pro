QT += core widgets charts

CONFIG += c++11

TARGET = flix_research_qt
TEMPLATE = app

SOURCES += \
    main_qt.cpp \
    mainwindow.cpp \
    kren_model.cpp \
    kren_ctrl.cpp

HEADERS += \
    mainwindow.h \
    kren_model.hpp \
    kren_ctrl.hpp

INCLUDEPATH += .

