CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/AVX3Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/CorvusESSTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/DanfossECSTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/XCTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface/
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/AVX3NodeRecords-$(TARGET)-LinuxGCC/

_AVX3NodeRecords_OBJS = \
	Generated/ACUBusGuardianNodeRecord.o \
	Generated/ACUControlNodeRecord.o \
	Generated/BIUConsoleNodeRecord.o \
	Generated/CCUControlNodeRecord.o \
	Generated/CIUConsoleNodeRecord.o \
	Generated/ESIUBusGuardianNodeRecord.o \
	Generated/ESIUControlInterfaceNodeRecord.o \
	Generated/FFCUConsoleNodeRecord.o \
	Generated/HRIURemoteInterfaceNodeRecord.o \
	Generated/JCUControlNodeRecord.o \
	Generated/LCULocalControlNodeRecord.o \
	Generated/MBUConsoleNodeRecord.o \
	Generated/NTUMonitorNodeRecord.o \
	Generated/PCUBackupControlNodeRecord.o \
	Generated/PCUPropulsionLineNodeRecord.o \
	Generated/PCXUInputOutputNodeRecord.o \
	Generated/SDUAPINodeRecord.o \
	Generated/SDUConsoleNodeRecord.o \
	Generated/SDUDisplayNodeRecord.o \
	Generated/VCUControlNodeRecord.o \
	Generated/VCUGateKeeperNodeRecord.o \
	Generated/VDRIUBusGuardianNodeRecord.o \
	Generated/VDRIUExternalInterfaceNodeRecord.o \
	Generated/XCIUBusGuardianNodeRecord.o \
	Generated/XCIUControlInterfaceNodeRecord.o \
	Generated/XIUBusGuardianNodeRecord.o \
	Generated/XIUExternalInterfaceNodeRecord.o \
	Generated/xJUConsoleNodeRecord.o \

AVX3NodeRecords_OBJS = $(patsubst %,$(OBJDIR)%, $(_AVX3NodeRecords_OBJS))

ALL_OBJS = $(sort $(AVX3NodeRecords_OBJS))

_TARGETS = AVX3NodeRecords-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
.PHONY: prebuild
prebuild:
	${MAKE} PYTHON=python3 -f GenerateCode.mk all

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)AVX3NodeRecords-$(TARGET).a: $(AVX3NodeRecords_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)AVX3NodeRecords-$(TARGET).a $(AVX3NodeRecords_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

