CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataLinkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface/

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/ISO11783Comms-$(TARGET)-LinuxGCC/

_ISO11783Comms_OBJS = \
	AddressClaimSTM.o \
	FrameMaker.o \
	Generated/BaseAddressClaimSTM.o \
	PDU.o \
	PDUBuffer.o \
	PDUForge.o \
	PDUMaker.o \
	Generated/BaseConnectedModeOriginatorSTM.o \
	ConnectedModeOriginatorSTM.o \
	Generated/BaseConnectedModeReceiverSTM.o \
	ConnectedModeReceiverSTM.o

ISO11783Comms_OBJS = $(patsubst %,$(OBJDIR)%, $(_ISO11783Comms_OBJS))

ALL_OBJS = $(sort $(ISO11783Comms_OBJS))

DEPENDENCIES = \
	${OUTPUTDIR}BaseProtocol-$(TARGET).a \
	${OUTPUTDIR}HamRTime-$(TARGET).a \
	${OUTPUTDIR}HJDataLinkComms-$(TARGET).a \
	${OUTPUTDIR}HJHAL-$(TARGET).a \
	${OUTPUTDIR}ISO11783Protocol-$(TARGET).a
    
_TARGETS = ISO11783Comms-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
.PHONY: prebuild
prebuild:
	${MAKE} PYTHON=python3 -f StateMachine.mk all

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)ISO11783Comms-$(TARGET).a: $(ISO11783Comms_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)ISO11783Comms-$(TARGET).a $(ISO11783Comms_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

