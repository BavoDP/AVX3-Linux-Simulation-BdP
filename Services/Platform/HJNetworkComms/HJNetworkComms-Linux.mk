CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt -fno-threadsafe-statics
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataLinkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface/
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/IPCTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/IPCProtocol/Interface/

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HJNetworkComms-$(TARGET)-LinuxGCC/

_HJNetworkComms_OBJS = \
	AddressProxy.o \
	FrameTunnel.o \
	NetworkOverCANPort.o \
	NetworkOverSocketPort.o \
	NetworkPort.o \
	NetworkService.o \
	NetworkStack.o \
	TunnelledNetworkPort.o \
	LoopbackPort.o \

HJNetworkComms_OBJS = $(patsubst %,$(OBJDIR)%, $(_HJNetworkComms_OBJS))

ALL_OBJS = $(sort $(HJNetworkComms_OBJS))

DEPENDENCIES = \
	${OUTPUTDIR}HJDataLinkComms-$(TARGET).a \
	${OUTPUTDIR}HJHAL-$(TARGET).a \
	${OUTPUTDIR}ISO11783Comms-$(TARGET).a \
	${OUTPUTDIR}ISO11783Protocol-$(TARGET).a \
	${OUTPUTDIR}HamRTime-$(TARGET).a \
	${OUTPUTDIR}NMEA2000Comms-$(TARGET).a \
	${OUTPUTDIR}IPCTypes-$(TARGET).a \
	${OUTPUTDIR}IPCProtocol-$(TARGET).a
    
_TARGETS = HJNetworkComms-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HJNetworkComms-$(TARGET).a: $(HJNetworkComms_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HJNetworkComms-$(TARGET).a $(HJNetworkComms_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

