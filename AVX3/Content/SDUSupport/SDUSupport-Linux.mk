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
CFLAGS += -I$(SolutionDir)Platform/XCTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface/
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
SDUSUPPORT_DIR ?= SDUSupport/Source/


OUTPUT ?= $(SolutionDir)Output/$(CONFIGURATION)/
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/SDUSupport-$(TARGET)-LinuxGCC/

_COMMON_OBJS = \
	$(COMMON_DIR)AppHeader.o \
	$(COMMON_DIR)SoftwareVersionReporter.o \
	$(COMMON_DIR)Startup.o \

_SDUSUPPORT_OBJS = \
	$(SDUSUPPORT_DIR)Applet.o \
	$(SDUSUPPORT_DIR)AppletRunner.o \
	$(SDUSUPPORT_DIR)CheckAndCorrectVesselIdentifier.o \
	$(SDUSUPPORT_DIR)CommandAndRequestOperations.o \
	$(SDUSUPPORT_DIR)DoReset.o \
	$(SDUSUPPORT_DIR)IdentifyAndProgramNode.o \
	$(SDUSUPPORT_DIR)ImageLoader.o \
	$(SDUSUPPORT_DIR)MainTask.o \
	$(SDUSUPPORT_DIR)OverrideSystem.o \
	$(SDUSUPPORT_DIR)Programmer.o \
	$(SDUSUPPORT_DIR)ReformatNVFileSystem.o \
	$(SDUSUPPORT_DIR)ReplaceUnit.o \
	$(SDUSUPPORT_DIR)RetrieveNodeRecordsAndMemberMap.o \
	$(SDUSUPPORT_DIR)RetrieveVesselIdentifier.o \
	$(SDUSUPPORT_DIR)ScanProgramImages.o \
	$(SDUSUPPORT_DIR)SDUSupport.o \
	$(SDUSUPPORT_DIR)SDUSupportFaultMonitor.o \
	$(SDUSUPPORT_DIR)StopSystem.o \
	$(SDUSUPPORT_DIR)SupportOperation.o \
	$(SDUSUPPORT_DIR)SupportOperationsManager.o \
	$(SDUSUPPORT_DIR)VesselControllerReplacementMonitor.o \
	$(SDUSUPPORT_DIR)WaitForNetworkExitBoot.o \
	$(SDUSUPPORT_DIR)WaitForSystemCredentialSynchronisation.o \
	$(SDUSUPPORT_DIR)WaitForURDBackupCompletion.o \
	$(SDUSUPPORT_DIR)Generated/HAL-Linux.o \
	$(SDUSUPPORT_DIR)Generated/PeriodicTriggers.o \
	$(SDUSUPPORT_DIR)Generated/FunctionTriggers.o \
	$(SDUSUPPORT_DIR)Generated/NetworkPools-Linux.o \
	$(SDUSUPPORT_DIR)Generated/NetworkStack.o \
	$(SDUSUPPORT_DIR)Generated/PGCommandTriggers.o \
	$(SDUSUPPORT_DIR)Generated/PGComplexRequestTriggers.o \
	$(SDUSUPPORT_DIR)Generated/PGRequestTriggers.o \
	$(SDUSUPPORT_DIR)Generated/PGTriggers.o \
	$(SDUSUPPORT_DIR)Implementations/LinuxImageLoaderConfiguration.o \


COMMON_OBJS = $(patsubst %,$(OBJDIR)%, $(_COMMON_OBJS))

SDUSUPPORT_OBJS = $(patsubst %,$(OBJDIR)%, $(_SDUSUPPORT_OBJS))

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

_OUTPUT_BINARIES = SDUSupport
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

$(OUTPUT_BINARIES): $(PLATFORM_LIBS) $(COMMON_LIB) $(COMMON_OBJS) $(SDUSUPPORT_OBJS) $(OUTPUT)AVX3NodeRecords-$(TARGET).a
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $(COMMON_OBJS) $(SDUSUPPORT_OBJS) -Wl,-\( ${COMMON_LIB} ${PLATFORM_LIBS} $(OUTPUT)AVX3NodeRecords-$(TARGET).a -Wl,-\) $(LFLAGS)

.PHONY : clean
clean: ${PLATFORM_CLEAN}
	rm -f *.o $(TARGETS)
