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
CFLAGS += -I$(SolutionDir)Platform/ISO11783Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Types/Interface/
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/NMEA2000Comms-$(TARGET)-LinuxGCC/

_NMEA2000Comms_OBJS = \
	Commander.o \
	FastPacket.o \
	FrameMaker.o \
	GroupFunction.o \
	GroupFunctionManager.o \
	PDUForge.o \
	PDUMaker.o \
	Requestor.o

NMEA2000Comms_OBJS = $(patsubst %,$(OBJDIR)%, $(_NMEA2000Comms_OBJS))

ALL_OBJS = $(sort $(NMEA2000Comms_OBJS))

DEPENDENCIES = \
	${OUTPUTDIR}HamRTime-$(TARGET).a \
	${OUTPUTDIR}HJDataLinkComms-$(TARGET).a \
	${OUTPUTDIR}ISO11783Types-$(TARGET).a \
	${OUTPUTDIR}ISO11783Comms-$(TARGET).a \
	${OUTPUTDIR}ISO11783Protocol-$(TARGET).a \
	${OUTPUTDIR}NMEA2000Protocol-$(TARGET).a
    
_TARGETS = NMEA2000Comms-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)NMEA2000Comms-$(TARGET).a: $(NMEA2000Comms_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)NMEA2000Comms-$(TARGET).a $(NMEA2000Comms_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

