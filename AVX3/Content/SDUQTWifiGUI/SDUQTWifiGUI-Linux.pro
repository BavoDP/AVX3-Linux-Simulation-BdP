QT += core gui qml network

CONFIG += c++17

# Add the following for gdb building
# QMAKE_CXXFLAGS += -g -O0

# Comment out next line to enable debugging
DEFINES += QT_NO_WARNING_OUTPUT QT_NO_DEBUG_OUTPUT

QMAKE_CC = $(CROSS_COMPILE)gcc
QMAKE_CXX = $(CROSS_COMPILE)g++
QMAKE_LINK = $(CROSS_COMPILE)g++
QMAKE_LINK_SHLIB = $(CROSS_COMPILE)g++

TARGET = SDUQTWifiGUI
TEMPLATE = app

DESTDIR = $(O)
OBJECTS_DIR = $(OBJDIR)

RESOURCES = SDUQTWifiGUI.qrc

HEADERS += \
    Source/Scene.h \

SOURCES += \
    Source/Main.cpp \
    Source/Scene.cpp \
