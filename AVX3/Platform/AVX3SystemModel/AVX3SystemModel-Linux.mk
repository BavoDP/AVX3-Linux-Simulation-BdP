CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface/
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/AVX3Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/XCTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/AVX3Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJNetworkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataLinkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/SystemModelBase/Interface/

ifeq ($(TARGET), Linux-x86-64)
  CFLAGS += -DARCHITECTURE_X86
else
  # Assume target is ARM
  CFLAGS += -DARCHITECTURE_ARMV7A
endif
CFLAGS += -DTOOLCHAIN_LINUX_GCC

VPATH = Source

CONFIGURATION ?= Debug

ifeq ($(CONFIGURATION), Debug)
  CFLAGS += -D_DEBUG -O0 -g
else
  CFLAGS += -DNDEBUG -O2 -s
endif

OUTPUT ?= $(SolutionDir)Output/$(CONFIGURATION)/
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/AVX3SystemModel-$(TARGET)-LinuxGCC/

_AVX3SystemModel_OBJS = \
	Layout/AdvancedController.o \
	Layout/AssociatedAlarmAckOrSilenceHMI.o \
	Layout/VesselIOExpander.o \
	Layout/Area/Area.o \
	Layout/Area/BackupControlSet.o \
	Layout/Area/ControlStation.o \
	Layout/Area/DualInput.o \
	Layout/Area/EngineerHMI.o \
	Layout/Area/EngineeringStation.o \
	Layout/Area/FireFightingControlSet.o \
	Layout/Area/NavigationControlSet.o \
	Layout/Area/OperatingPosition.o \
	Layout/Area/OperatorHMI.o \
	Layout/Area/RemoteControlSet.o \
	Layout/Area/SharedGearboxInput.o \
	Layout/Area/StandardControlSet.o \
	Layout/Area/TargetedControlSet.o \
	Layout/Area/ThreeAxisControlSet.o \
	Layout/Area/UserHMI.o \
	Layout/Autopilot.o \
	Layout/AutopilotController.o \
	Layout/Checks/FireFightingControlSetCheck.o \
	Layout/Checks/OperatorHMICheck.o \
	Layout/Checks/PropulsionLineCheck.o \
	Layout/Checks/RemoteControlSetCheck.o \
	Layout/DisplayController.o \
	Layout/ElectricalSystemController.o \
	Layout/ExternalInterfaces/SupportInterface.o \
	Layout/ExternalInterfaces/EnergyStorageSystem.o \
	Layout/ExternalInterfaces/ElectricalSystem.o \
	Layout/ExternalInterfaces/ElectricalSystemInterface.o \
	Layout/NotificationIndicator.o \
	Layout/PropulsionLine/BackupDemandController.o \
	Layout/PropulsionLine/DirectPropulsionController.o \
	Layout/PropulsionLine/Engine.o \
	Layout/PropulsionLine/ElectricMachineInterface/ElectricMachineInterface.o \
	Layout/PropulsionLine/ExternalHybridControlInterface.o \
	Layout/PropulsionLine/FFSController.o \
	Layout/PropulsionLine/Gearbox.o \
	Layout/PropulsionLine/IOExpander.o \
	Layout/PropulsionLine/JetReverse.o \
	Layout/PropulsionLine/JetSteering.o \
	Layout/PropulsionLine/LocalDemandController.o \
	Layout/PropulsionLine/PropulsionErrorController.o \
	Layout/PropulsionLine/PropulsionLine.o \
	Layout/PropulsionLine/PropulsionOutputController.o \
	Layout/RemoteController.o \
	Layout/RemoteDemandController.o \
	Layout/RemoteErrorController.o \
	Layout/RemoteNetworkExtender.o \
	Layout/RemoteNotificationController.o \
	Layout/Source/ListSourceItems.o \
	Layout/Source/AutoSource.o \
	Layout/Source/UpdatableSource.o \
	Physical/Nodes/Node.o \
	Physical/Units/AdvancedControlUnit.o \
	Physical/Units/BackupInputUnit.o \
	Physical/Units/CombinedControlUnit.o \
	Physical/Units/DualLeverUnit.o \
	Physical/Units/DirectPropulsionInterfaceUnit.o \
	Physical/Units/ElectricalSystemInterfaceUnit.o \
	Physical/Units/ExternalControlInterfaceUnit.o \
	Physical/Units/ExternalInterfaceUnit.o \
	Physical/Units/FireFightingControlUnit.o \
	Physical/Units/HelmJoystickUnit.o \
	Physical/Units/HelmTillerUnit.o \
	Physical/Units/HelmWheelUnit.o \
	Physical/Units/JetControlUnit.o \
	Physical/Units/LocalControlUnit.o \
	Physical/Units/ManoeuvringJoystickUnit.o \
	Physical/Units/MouseBoatUnit.o \
	Physical/Units/NetworkTeeUnit.o \
	Physical/Units/PropulsionControlExpansionUnit.o \
	Physical/Units/PropulsionControlUnit.o \
	Physical/Units/StationDisplayUnit.o \
	Physical/Units/SteeringJoystickUnit.o \
	Physical/Units/SupportToolUnit.o \
	Physical/Units/VesselControlUnit.o \
	Physical/Units/VoyageDataRecorderInterfaceUnit.o \
	ElectricalSystemLookup.o \
	SystemModel.o \

AVX3SystemModel_OBJS = $(patsubst %,$(OBJDIR)%, $(_AVX3SystemModel_OBJS))

ALL_OBJS = $(sort $(AVX3SystemModel_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\

_TARGETS = AVX3SystemModel-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)AVX3SystemModel-$(TARGET).a: $(AVX3SystemModel_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)AVX3SystemModel-$(TARGET).a $(AVX3SystemModel_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

