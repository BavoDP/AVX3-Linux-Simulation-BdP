CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/AVX3SystemAccess/AVX3SystemTracking/Interface/
CFLAGS += -I$(SolutionDir)Platform/AVX3SystemModel/Interface/
CFLAGS += -I$(SolutionDir)Platform/AVX3Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/XCTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/AVX3Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataLinkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJFileSystem/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJNetworkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface/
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/AVX3NodeDataStore-$(TARGET)-LinuxGCC/

_AVX3NodeDataStore_OBJS = \
	NodeDataStorage.o \
	NodeRecord.o \
	MemberMap.o \
	RegistrationData.o \
	NodeDataManager.o \
	IndividualNodeDataRetrievalSTM.o \
	NodeDataRetrievalSTM.o \
	CumulativeRegistrationUpdateData.o \
	Generated/BaseIndividualNodeDataRetrievalSTM.o \
	Generated/BaseNodeDataRetrievalSTM.o \

AVX3NodeDataStore_OBJS = $(patsubst %,$(OBJDIR)%, $(_AVX3NodeDataStore_OBJS))

ALL_OBJS = $(sort $(AVX3NodeDataStore_OBJS))

DEPENDENCIES = \
	$(OUTPUT)BaseProtocol-$(TARGET).a\
	$(OUTPUT)AVX3SystemTracking-$(TARGET).a\
	$(OUTPUT)AVX3SystemModel-$(TARGET).a\
	$(OUTPUT)AVX3Types-$(TARGET).a\
	$(OUTPUT)AVX3Protocol-$(TARGET).a\
	$(OUTPUT)HJDataLinkComms-$(TARGET).a\
	$(OUTPUT)HJFileSystem-$(TARGET).a\
	$(OUTPUT)HJHAL-$(TARGET).a\
	$(OUTPUT)HJNetworkComms-$(TARGET).a\
	$(OUTPUT)HJTypes-$(TARGET).a\
	$(OUTPUT)HamRTime-$(TARGET).a\
	$(OUTPUT)ISO11783Comms-$(TARGET).a\
	$(OUTPUT)ISO11783Types-$(TARGET).a\
	$(OUTPUT)ISO11783Protocol-$(TARGET).a\
	$(OUTPUT)NMEA2000Comms-$(TARGET).a\
	$(OUTPUT)NMEA2000Types-$(TARGET).a\
	$(OUTPUT)NMEA2000Protocol-$(TARGET).a\
    
_TARGETS = AVX3NodeDataStore-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
.PHONY: prebuild
prebuild:
	${MAKE} PYTHON=python3 -f AVX3NodeDataStore-CodeGen.mk all
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)AVX3NodeDataStore-$(TARGET).a: $(AVX3NodeDataStore_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)AVX3NodeDataStore-$(TARGET).a $(AVX3NodeDataStore_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

