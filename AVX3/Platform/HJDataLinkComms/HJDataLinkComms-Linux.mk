CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt -fno-threadsafe-statics
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJHAL/Interface/
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface/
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HJDataLinkComms-$(TARGET)-LinuxGCC/

_HJDataLinkComms_OBJS = \
	AddressRecorder.o \
	BusBridge.o \
	BusPort.o \
	GuardedBusPort.o \
	MonitoringBusBridge.o \
	NodeMonitor.o

HJDataLinkComms_OBJS = $(patsubst %,$(OBJDIR)%, $(_HJDataLinkComms_OBJS))

ALL_OBJS = $(sort $(HJDataLinkComms_OBJS))

DEPENDENCIES = \
	${OUTPUTDIR}HamRTime-$(TARGET).a \
	${OUTPUTDIR}HJHAL-$(TARGET).a
    
_TARGETS = HJDataLinkComms-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HJDataLinkComms-$(TARGET).a: $(HJDataLinkComms_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HJDataLinkComms-$(TARGET).a $(HJDataLinkComms_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

