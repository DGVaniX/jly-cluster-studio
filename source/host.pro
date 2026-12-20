QT += network qml quick quick-private qml-private multimedia sql quickcontrols2
CONFIG += c++17 release
CONFIG -= debug_and_release debug_and_release_target
TARGET = ClusterStudio
HEADERS += mocks.h simstore.h engine.h theme.h cluster.h firmware.h connection.h online.h updater.h
SOURCES += main.cpp
RESOURCES += studio.qrc
QMAKE_CXXFLAGS += /MP /bigobj
RC_ICONS = icon.ico
VERSION = $$cat($$PWD/../VERSION)
DEFINES += APP_VERSION=\\\"$$VERSION\\\"
QMAKE_TARGET_PRODUCT = "Cluster Studio"
QMAKE_TARGET_COMPANY = DGVaniX
