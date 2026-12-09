CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt -fno-threadsafe-statics
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I./Source
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface
CFLAGS += -I$(SolutionDir)Platform/HJProtocol/Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3Protocol/Interface
CFLAGS += -I$(SolutionDir)Platform/XCTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJConsoleApp/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3SystemModel/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3SystemAccess/AVX3SystemTracking/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3NodeDataStore/Interface
CFLAGS += -I$(SolutionDir)Platform/ISO11783Types/Interface
CFLAGS += -I$(SolutionDir)Platform/ISO11783Protocol/Interface
CFLAGS += -I$(SolutionDir)Platform/HJNetworkComms/Interface
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Comms/Interface
CFLAGS += -I$(SolutionDir)Platform/HJDataLinkComms/Interface
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface
CFLAGS += -I$(SolutionDir)Platform/HJFileSystem/Interface
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface
CFLAGS += -I$(SolutionDir)Platform/ISO11783Comms/Interface
CFLAGS += -I$(SolutionDir)Platform/HJIdentity/Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3Types/Interface
CFLAGS += -I$(SolutionDir)Platform/IPCProtocol/Interface
CFLAGS += -I$(SolutionDir)Platform/IPCTypes/Interface
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Protocol/Interface
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Types/Interface
CFLAGS += -I$(SolutionDir)Platform/SystemModelBase/Interface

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/Common-$(TARGET)-LinuxGCC/

_COMMON_OBJS = \
	AdjustmentData.o \
	Adjustments.o \
	AdjustmentsBackup.o \
	AdjustmentsCache.o \
	AdjustmentsOwner.o \
	AdvancedControlsLamp.o \
	AIO.o \
	Animator.o \
	BackupMembership.o \
	BatteryStateOfCharge.o \
	ButtonReceiver.o \
	BurstOnChangeSender.o \
	BusStatus.o \
	CommandTask.o \
	CommonCommandHandler.o \
	ControlSyncClient.o \
	DefaultSynchronisation.o \
	DiagnosticItem.o \
	DiagnosticsMonitor.o \
	DIO.o \
	ElectionMonitor.o \
	ElectricalSystemSubCode.o \
	FaultMonitor.o \
	IdleTask-Linux.o \
	IlluminationManager.o \
	Indicator.o \
	JetSetupController.o \
	Job.o \
	JobRunner.o \
	LabelReporter.o \
	LampTester.o \
	Leadership.o \
	LeadershipManager.o \
	LeadershipSTM.o \
	LinuxMuxManager.o \
	MainTask.o \
	ManualMembership.o \
	Measurements.o \
	MeasurementsBackupManager.o \
	Membership.o \
	MembershipManager.o \
	MuxManager.o \
	Node.o \
	NodeIdentity.o \
	NotificationScheduler.o \
	OperatingConditionManager.o \
	OperatingConditionSTM.o \
	Pacemaker.o \
	PerformanceMonitor.o \
	PowerMonitor.o \
	PowerSupplyManager.o \
	PrivateMembership.o \
	PropulsionLineMembership.o \
	PWMFlusher.o \
	RateLimitedSender.o \
	RemoteIlluminationManager.o \
	RemoteMembership.o \
	ScheduledNotification.o \
	SettingsModel.o \
	Sounder.o \
	SummaryNotificationData.o \
	SystemFaultTracker.o \
	SystemModelManager.o \
	SystemMembership.o \
	TimeServer.o \
	TransferRules.o \
	Utilities.o \
	VesselIdentityManager.o \
	VesselOrPropulsionLineMembership.o \
	VirtualButton.o \
	Watchdog.o \
	XCPTypeConvert.o \
	Generated/BaseAutomaticGearboxDemandSTM.o \
	Generated/BaseLeadershipSTM.o \
	Generated/BaseOperatingConditionSTM.o \
	Generated/BaseGearboxDemandSTM.o \
	Generated/NotificationDatabase.o \
	Generated/SounderNotificationDatabase.o \
	Implementations/DefaultNodeIdentity.o \

COMMON_OBJS = $(patsubst %,$(OBJDIR)%, $(_COMMON_OBJS))

ALL_OBJS = $(sort $(COMMON_OBJS))

_TARGETS = Common-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
prebuild:
	${MAKE} PYTHON=python3 -f GenerateCode.mk all

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)Common-$(TARGET).a: $(COMMON_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)Common-$(TARGET).a $(COMMON_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)



