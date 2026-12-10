QT += core gui qml network svg

CONFIG += c++17

# Add the following for gdb building
# QMAKE_CXXFLAGS += -g -O0

# Comment out next line to enable debugging
DEFINES += QT_NO_WARNING_OUTPUT QT_NO_DEBUG_OUTPUT

QMAKE_CC = $(CROSS_COMPILE)gcc
QMAKE_CXX = $(CROSS_COMPILE)g++
QMAKE_LINK = $(CROSS_COMPILE)g++
QMAKE_LINK_SHLIB = $(CROSS_COMPILE)g++

TARGET = SDUQTGUI
TEMPLATE = app

DESTDIR = $(O)
OBJECTS_DIR = $(OBJDIR)

RESOURCES = SDUQTGUI.qrc

HEADERS += \
    Source/ActiveAlarmsViewModel.h \
    Source/ActiveFaultsViewModel.h \
    Source/AdjustmentListViewModel.h \
    Source/AdjustmentsMenuViewModel.h \
    Source/AdjustmentViewModel.h \
    Source/CommonFeedbackViewModel.h \
    Source/ConfirmationViewModel.h \
    Source/EnterSetupWarningViewModel.h \
    Source/PropulsionAdjustmentListViewModel.h \
    Source/PropulsionSettingCategoryListViewModel.h \
    Source/PropulsionSettingsMenuViewModel.h \
    Source/AlarmDetailsViewModel.h \
    Source/AlarmMenuViewModel.h \
    Source/HeadingAndVelocityViewModel.h \
    Source/BatteryStatusViewModel.h \
    Source/IndicatorAreaViewModel.h \
    Source/IPCServer.h \
    Source/JetSetupSummaryViewModel.h \
    Source/JetSetupViewModel.h \
    Source/LampTestViewModel.h \
    Source/MainViewModel.h \
    Source/MainAreaViewModel.h \
    Source/MainMenuViewModel.h \
    Source/MissingUnitListViewModel.h \
    Source/MovedUnitListViewModel.h \
    Source/NodeFaultsViewModel.h \
    Source/NotificationViewModel.h \
    Source/PropulsionLineViewModel.h \
    Source/Protocol.h \
    Source/RepairMenuViewModel.h \
    Source/RegistrationStatusViewModel.h \
    Source/ReplacementConfirmationListViewModel.h \
    Source/Scene.h \
    Source/SelectionListViewModel.h \
    Source/SettingViewModel.h \
    Source/ShoreChargingViewModel.h \
    Source/SoftkeyAreaViewModel.h \
    Source/SoftkeyViewModel.h \
    Source/StandardControlSetScreenViewModel.h \
    Source/StandardControlSetViewModel.h \
    Source/StandardFeedbackViewModel.h \
    Source/SubmenuViewModel.h \
    Source/SupportProcedureViewModel.h \
    Source/SystemMenuViewModel.h \
    Source/TextListViewModel.h \
    Source/ThreeAxisControlSetViewModel.h \
    Source/ThreeAxisFeedbackViewModel.h \
    Source/Types.h \
    Source/UnexpectedUnitListViewModel.h \
    Source/UnitFaultsViewModel.h \
    Source/UpdateRegistrationViewModel.h \
    Source/UnitReplacementViewModel.h \
    Source/RemoteBackupControlFeedbackViewModel.h \
    Source/ViewModel.h \
    Source/PasscodeViewModel.h \
    Source/NTUCANTerminationViewModel.h \
    Source/WifiSettingsViewModel.h \
    Source/StandardControlSetAlignmentViewModel.h \
    Source/SetPointTrackingViewModel.h \
    Source/VirtualAnchorViewModel.h \
    Source/SoftwareCompatibilityViewModel.h \
    Source/TableViewModel.h \
    Source/CollectionViewModel.h \
    Source/DiagnosticListViewModel.h \
    Source/NotParticipatingViewModel.h

SOURCES += \
    Source/AdjustmentViewModel.cpp \
    Source/BatteryStatusViewModel.cpp \
    Source/CommonFeedbackViewModel.cpp \
    Source/ConfirmationViewModel.cpp \
    Source/EnterSetupWarningViewModel.cpp \
    Source/HeadingAndVelocityViewModel.cpp \
    Source/IndicatorAreaViewModel.cpp \
    Source/IPCServer.cpp \
    Source/JetSetupSummaryViewModel.cpp \
    Source/JetSetupViewModel.cpp \
    Source/LampTestViewModel.cpp \
    Source/Main.cpp \
    Source/MainViewModel.cpp \
    Source/MainAreaViewModel.cpp \
    Source/MainMenuViewModel.cpp \
    Source/NotificationViewModel.cpp \
    Source/PropulsionLineViewModel.cpp \
    Source/Protocol.cpp \
    Source/RegistrationStatusViewModel.cpp \
    Source/Scene.cpp \
    Source/SelectionListViewModel.cpp \
    Source/SettingViewModel.cpp \
    Source/ShoreChargingViewModel.cpp \
    Source/SoftkeyAreaViewModel.cpp \
    Source/SoftkeyViewModel.cpp \
    Source/StandardControlSetScreenViewModel.cpp \
    Source/StandardControlSetViewModel.cpp \
    Source/StandardFeedbackViewModel.cpp \
    Source/TextListViewModel.cpp \
    Source/ThreeAxisControlSetViewModel.cpp \
    Source/ThreeAxisFeedbackViewModel.cpp \
    Source/PasscodeViewModel.cpp \
    Source/NTUCANTerminationViewModel.cpp \
    Source/WifiSettingsViewModel.cpp \
    Source/StandardControlSetAlignmentViewModel.cpp \
    Source/SupportProcedureViewModel.cpp \
    Source/ViewModel.cpp \
    Source/SetPointTrackingViewModel.cpp \
    Source/RemoteBackupControlFeedbackViewModel.cpp \
    Source/VirtualAnchorViewModel.cpp \
    Source/SoftwareCompatibilityViewModel.cpp \
    Source/TableViewModel.cpp \
    Source/CollectionViewModel.cpp \
    Source/DiagnosticListViewModel.cpp \
    Source/NotParticipatingViewModel.cpp
