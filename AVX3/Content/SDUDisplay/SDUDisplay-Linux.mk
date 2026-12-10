MAKE = make

ifeq ($(origin CROSS_COMPILE), undefined)
    TARGET = Linux-x86-64
else
    TARGET = $(notdir $(CROSS_COMPILE))
endif

CC = $(CROSS_COMPILE)g++

SolutionDir ?= $(CURDIR)/../../

LFLAGS += -lpthread -lrt -lunwind -lstdc++
CFLAGS += -g -ggdb -Wall -Werror -std=c++20 -fno-threadsafe-statics
CFLAGS += -ISource
CFLAGS += -I../Common/Interface
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface
CFLAGS += -I$(SolutionDir)Platform/HJProtocol/Interface
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3Protocol/Interface
CFLAGS += -I$(SolutionDir)Platform/HJConsoleApp/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3SystemModel/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3SystemAccess/AVX3SystemTracking/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3NodeDataStore/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3NodeRecords/AVX3NodeRecords/Interface
CFLAGS += -I$(SolutionDir)Platform/ISO11783Types/Interface
CFLAGS += -I$(SolutionDir)Platform/ISO11783Protocol/Interface
CFLAGS += -I$(SolutionDir)Platform/HJNetworkComms/Interface
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Comms/Interface
CFLAGS += -I$(SolutionDir)Platform/HJDataLinkComms/Interface
CFLAGS += -I$(SolutionDir)Platform/HJFileSystem/Interface
CFLAGS += -I$(SolutionDir)Platform/ISO11783Comms/Interface
CFLAGS += -I$(SolutionDir)Platform/HJIdentity/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3Types/Interface
CFLAGS += -I$(SolutionDir)Platform/XCTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/IPCProtocol/Interface
CFLAGS += -I$(SolutionDir)Platform/IPCTypes/Interface
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Protocol/Interface
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Types/Interface
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface
CFLAGS += -I$(SolutionDir)Platform/SystemModelBase/Interface

ifeq ($(TARGET), Linux-x86-64)
  CFLAGS += -DARCHITECTURE_X86
else
  # Assume target is ARM
  CFLAGS += -DARCHITECTURE_ARMV7A
endif
CFLAGS += -DTOOLCHAIN_LINUX_GCC

CONFIGURATION ?= Debug
VPATH = $(SolutionDir)Applications/

ifeq ($(CONFIGURATION), Debug)
  CFLAGS += -D_DEBUG -O0 -g
else
  CFLAGS += -DNDEBUG -O2 -s
endif

# This gives us symbol info in backtrace in the event of a crash
# HLDM 537
CFLAGS += -rdynamic


COMMON_DIR ?= Common/Source/
SDUDISPLAY_DIR ?= SDUDisplay/Source/

OUTPUT ?= $(SolutionDir)Output/$(CONFIGURATION)/
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/SDUDisplay-$(TARGET)-LinuxGCC/

_COMMON_OBJS = \
	$(COMMON_DIR)AppHeader.o \
	$(COMMON_DIR)SoftwareVersionReporter.o \
	$(COMMON_DIR)Startup.o \

_SDUDISPLAY_OBJS = \
	$(SDUDISPLAY_DIR)BacklightIndicator.o \
	$(SDUDISPLAY_DIR)Context.o \
	$(SDUDISPLAY_DIR)DisplayButtonManager.o \
	$(SDUDISPLAY_DIR)DisplayExpiryWatcher.o \
	$(SDUDISPLAY_DIR)DisplayModelManager.o \
	$(SDUDISPLAY_DIR)DisplayNotificationData.o \
	$(SDUDISPLAY_DIR)DisplayNotificationManager.o \
	$(SDUDISPLAY_DIR)DisplaySourceManager.o \
	$(SDUDISPLAY_DIR)ElectricAndHybridButtonMonitor.o \
	$(SDUDISPLAY_DIR)HybridSettingsModel.o \
	$(SDUDISPLAY_DIR)SDUJetSetupController.o \
	$(SDUDISPLAY_DIR)Logger.o \
	$(SDUDISPLAY_DIR)MainTask.o \
	$(SDUDISPLAY_DIR)RemoteElectionMonitor.o \
	$(SDUDISPLAY_DIR)SDUcomPowerMonitor.o \
	$(SDUDISPLAY_DIR)SDUDisplay.o \
	$(SDUDISPLAY_DIR)SDUDisplayAdjustmentsBackup.o \
	$(SDUDISPLAY_DIR)SDUDisplayFaultMonitor.o \
	$(SDUDISPLAY_DIR)SDUDisplayParameters.o \
	$(SDUDISPLAY_DIR)SDUDisplayStatusReporter.o \
	$(SDUDISPLAY_DIR)SDUDisplayInControlTracker.o \
	$(SDUDISPLAY_DIR)LinuxBacklightIndicator.o \
	$(SDUDISPLAY_DIR)LinuxSplashScreenSelector.o \
	$(SDUDISPLAY_DIR)LinuxSDUcomPowerMonitor.o \
	$(SDUDISPLAY_DIR)LinuxWifiAccessPoint.o \
	$(SDUDISPLAY_DIR)LinuxSystemUpgradeController.o \
	$(SDUDISPLAY_DIR)WifiAccessPoint.o \
	$(SDUDISPLAY_DIR)NTUCANTerminationController.o \
	$(SDUDISPLAY_DIR)RemoteBackupButtonMonitor.o \
	$(SDUDISPLAY_DIR)SoftwareCompatibilityChecker.o \
	$(SDUDISPLAY_DIR)SoftwareUpdateProcedure.o \
	$(SDUDISPLAY_DIR)SoftwareUpdateSTM.o \
	$(SDUDISPLAY_DIR)SplashScreenSelector.o \
	$(SDUDISPLAY_DIR)StopSystemProcedure.o \
	$(SDUDISPLAY_DIR)SupportFunctionsLock.o \
	$(SDUDISPLAY_DIR)SupportOperationsController.o \
	$(SDUDISPLAY_DIR)SupportProcedure.o \
	$(SDUDISPLAY_DIR)SystemRecoveryProcedure.o \
	$(SDUDISPLAY_DIR)SystemUpgradeController.o \
	$(SDUDISPLAY_DIR)UnitReplacementDataBackupProcedure.o \
	$(SDUDISPLAY_DIR)UnitReplacementDescription.o \
	$(SDUDISPLAY_DIR)UnitReplacementProcedure.o \
	$(SDUDISPLAY_DIR)UnitReplacementStatusManager.o \
	$(SDUDISPLAY_DIR)Generated/BaseMainAreaSTM.o \
	$(SDUDISPLAY_DIR)Generated/BaseSoftwareUpdateSTM.o \
	$(SDUDISPLAY_DIR)Generated/DisplayNotificationDatabase.o \
	$(SDUDISPLAY_DIR)Generated/HAL-Linux.o \
	$(SDUDISPLAY_DIR)Generated/PeriodicTriggers.o \
	$(SDUDISPLAY_DIR)Generated/FunctionTriggers.o \
	$(SDUDISPLAY_DIR)Generated/NetworkPools-Linux.o \
	$(SDUDISPLAY_DIR)Generated/NetworkStack.o \
	$(SDUDISPLAY_DIR)Generated/PGCommandTriggers.o \
	$(SDUDISPLAY_DIR)Generated/PGComplexRequestTriggers.o \
	$(SDUDISPLAY_DIR)Generated/PGRequestTriggers.o \
	$(SDUDISPLAY_DIR)Generated/PGTriggers.o \
	$(SDUDISPLAY_DIR)Generated/SDUDisplayDiagnostics.o \
	$(SDUDISPLAY_DIR)GUI/AdvancedControllerModel.o \
	$(SDUDISPLAY_DIR)GUI/BatteryStatusViewModel.o \
	$(SDUDISPLAY_DIR)GUI/CollectionViewModel.o \
	$(SDUDISPLAY_DIR)GUI/GUIAttribute.o \
	$(SDUDISPLAY_DIR)GUI/GUIManager.o \
	$(SDUDISPLAY_DIR)GUI/PropulsionLineModel.o \
	$(SDUDISPLAY_DIR)GUI/ShoreChargingViewModel.o \
	$(SDUDISPLAY_DIR)GUI/StandardControlSetModel.o \
	$(SDUDISPLAY_DIR)GUI/StandardControlSetViewModel.o \
	$(SDUDISPLAY_DIR)GUI/StandardControlSetScreenViewModel.o \
	$(SDUDISPLAY_DIR)GUI/StandardFeedbackViewModel.o \
	$(SDUDISPLAY_DIR)GUI/TargetedControlSetModel.o \
	$(SDUDISPLAY_DIR)GUI/CommonFeedbackViewModel.o \
	$(SDUDISPLAY_DIR)GUI/ThreeAxisControlSetModel.o \
	$(SDUDISPLAY_DIR)GUI/ThreeAxisControlSetViewModel.o \
	$(SDUDISPLAY_DIR)GUI/DisplaySystemFaultTrackerConfiguration.o \
	$(SDUDISPLAY_DIR)GUI/IndicatorArea/IndicatorAreaManager.o \
	$(SDUDISPLAY_DIR)GUI/IndicatorArea/IndicatorViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MainAreaManager.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MainAreaSTM.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MainViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MainAreaViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/WifiIndicatorViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/AdvancedControlsStatusViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/HeadingAndVelocityScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/HeadingAndVelocityViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/InControlFeedbackScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/InControlFeedbackScreenWithBattery.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/NotInControlInputScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/NotInRemotePropulsionLineScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/NotParticipatingScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/NotParticipatingViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/PropulsionLineViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/SetPointTrackingScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/SetPointTrackingViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/ThreeAxisInControlFeedbackScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/ThreeAxisNotInControlInputScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/VesselViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/VirtualAnchorScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/HomeScreens/VirtualAnchorViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ActiveAlarmListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ActiveFaultListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/AdjustmentListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/AdjustmentScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SettingsMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/AdjustmentViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/EnterSetupWarningScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/EnterSetupWarningViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/PropulsionSettingsMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/PropulsionAdjustmentListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/PropulsionSettingCategoryListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/JetSetupProcedureListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/AlarmMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ClearElectricalSystemFaultsConfirmationScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ConfirmationViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/DropdownViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/LampTestScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/LampTestViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ListViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/MainMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/MainMenuViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/MenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/MissingUnitListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/MovedUnitListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/NodeFaultListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/RepairMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ReplacementConfirmationListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ReplacementConfirmationProgressScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/RegistrationStatusScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/RegistrationStatusViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/ShoreChargingScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SupportProcedureViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SystemMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SystemRecoveryScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/UnexpectedUnitListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/UnitFaultListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/UpdateRegistrationScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/UnitReplacementScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SupportPasscodeScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/WifiSettingsScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/NTUCANTerminationScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/NTUCANTerminationViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/NTUCANTerminationWarningScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/PasscodeScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/RegistrationCommander.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SoftwareUpdateProgressScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SoftwareCompatibilityScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/TableViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/JetSetupScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/JetSetupViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/JetSetupSummaryScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/JetSetupSummaryViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/UnitReplacementUnavailableScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SelectionListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/SelectionListViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/BackupScreens/BackupScreenBase.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/BackupScreens/RemoteBackupControlFeedbackScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/BackupScreens/RemoteBackupControlFeedbackViewModel.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/BackupScreens/RemoteBackupHelpScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/BackupScreens/RemoteBackupConfirmationScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/DiagnosticScreens/DisplayDiagnosticsMonitor.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/DiagnosticScreens/DiagnosticMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/DiagnosticScreens/DiagnosticSubMenuScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/DiagnosticScreens/DiagnosticListScreen.o \
	$(SDUDISPLAY_DIR)GUI/MainArea/MenuScreens/DiagnosticScreens/DiagnosticListViewModel.o \
	$(SDUDISPLAY_DIR)GUI/NotificationArea/NotificationAreaManager.o \
	$(SDUDISPLAY_DIR)GUI/NotificationArea/DynamicNotifications/AlignmentNotification.o \
	$(SDUDISPLAY_DIR)GUI/NotificationArea/DynamicNotifications/AlignmentViewModel.o \
	$(SDUDISPLAY_DIR)GUI/NotificationArea/StaticNotifications/AlertViewModel.o \
	$(SDUDISPLAY_DIR)GUI/NotificationArea/StaticNotifications/NotificationViewModel.o \
	$(SDUDISPLAY_DIR)GUI/SoftkeyArea/SoftkeyAreaManager.o \
	$(SDUDISPLAY_DIR)GUI/SoftkeyArea/SoftkeyViewModel.o \

COMMON_OBJS = $(patsubst %,$(OBJDIR)%, $(_COMMON_OBJS))

SDUDISPLAY_OBJS = $(patsubst %,$(OBJDIR)%, $(_SDUDISPLAY_OBJS))

COMMON = Common

COMMON_LIB = $(OUTPUT)Common-$(TARGET).a

# The ordering matters here as Platform will be built in this
# order so the order must reflect any compile time dependencies
# (e.g. Code Gen'ed headers)
#
PLATFORM = \
	HJTypes\
	AVX3Types\
	NMEA0183Types\
	NMEA2000Types\
	ISO11783Types\
	XCTypes\
	HJProtocol\
	AVX3Protocol\
	AVX3NodeDataStore\
	AVX3SystemModel\
	AVX3SystemAccess/AVX3SystemTracking\
	AVX3NodeRecords/AVX3NodeRecords\
	BaseProtocol\
	HamRTime\
	HJDataLinkComms\
	HJDataUtilities\
	HJFileSystem\
	HJHAL\
	HJNetworkComms\
	HJIdentity\
	IPCProtocol\
	ISO11783Comms\
	ISO11783Protocol\
	NMEA2000Comms\
	NMEA2000Protocol\
	SystemModelBase\

PLATFORM_LIBS = $(foreach p,$(PLATFORM),$(OUTPUT)$(lastword $(subst /, ,$p))-$(TARGET).a)

PLATFORM_CLEAN = $(foreach p,$(PLATFORM),$(p)-clean)

_OUTPUT_BINARIES = SDUDisplay
OUTPUT_BINARIES = $(patsubst %,$(OUTPUT)%,$(_OUTPUT_BINARIES))

.PHONY : all
all: prebuild $(OUTPUT_BINARIES)

#  Pre Build Steps
prebuild:
	${MAKE} PYTHON=python3 DOXYGEN=doxygen -f GenerateCode.mk all

# Command to make the common library
$(COMMON_LIB):
	echo "ATTEMPTING TO BUILD COMMON"
	${MAKE} -C ../Common -f Common-Linux.mk SolutionDir=$(SolutionDir) TARGET=$(TARGET) all

# Command to make the platform libraries
$(PLATFORM):
	${MAKE} -C $(SolutionDir)Platform/$@/ -f $(lastword $(subst /, ,$@))-Linux.mk SolutionDir=$(SolutionDir) TARGET=$(TARGET) all

# Command to clean the platform libraries
%-clean:
	${MAKE} -C $(SolutionDir)Platform/$*/ -f $(lastword $(subst /, ,$*))-Linux.mk SolutionDir=$(SolutionDir) TARGET=$(TARGET) clean

# The platform libraries depend on their command
$(PLATFORM_LIBS): $(PLATFORM)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT_BINARIES): $(PLATFORM_LIBS) $(COMMON_LIB) $(COMMON_OBJS) $(SDUDISPLAY_OBJS) $(OUTPUT)AVX3NodeRecords-$(TARGET).a
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $(COMMON_OBJS) $(SDUDISPLAY_OBJS) -Wl,-\( ${COMMON_LIB} ${PLATFORM_LIBS} $(OUTPUT)AVX3NodeRecords-$(TARGET).a -Wl,-\) $(LFLAGS)

.PHONY : clean
clean: ${PLATFORM_CLEAN}
	rm -f *.o $(TARGETS)
