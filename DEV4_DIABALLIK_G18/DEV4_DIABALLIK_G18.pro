TEMPLATE = app
CONFIG += console
CONFIG -= app_bundle
##CONFIG -= qt
QT += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets


QMAKE_CXXFLAGS += -pedantic-errors\
-std=c++17

SOURCES += main.cpp \
    controller/controller.cpp \
    controller/controllerui.cpp \
    model/board.cpp \
    model/direction.cpp \
    model/game.cpp \
    model/move.cpp \
    model/observer/subject.cpp \
    model/player.cpp \
    model/piece.cpp \
    model/position.cpp \
    model/square.cpp \
    test/testModel.cpp \
    view/ui/endgui.cpp \
    view/ui/gamegui.cpp \
    view/ui/introgui.cpp \
    view/ui/uiview.cpp \
    view/view.cpp \

HEADERS += \
    controller/controller.h \
    controller/controllerui.h \
    model/keyboardAndStringConvert/keyboard.hpp \
    model/keyboardAndStringConvert/stringConvert.hpp \
    model/board.h \
    model/direction.h \
    model/game.h \
    model/move.h \
    model/observer/observer.h \
    model/observer/subject.h \
    model/playercolor.h \
    model/position.h \
    model/square.h \
    model/player.h \
    model/piece.h \
    test/catch.hpp \
    view/ui/endgui.h \
    view/ui/gamegui.h \
    view/ui/introgui.h \
    view/ui/uiview.h \
    view/view.h \

FORMS += \
    view/ui/introgui.ui \
    view/ui/endgui.ui \
    view/ui/gamegui.ui

RESOURCES += \
    ressources.qrc
