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
CFLAGS += -I$(SolutionDir)Platform/AVX3Protocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJTypes/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJNetworkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataLinkComms/Interface/
CFLAGS += -I$(SolutionDir)Platform/ISO11783Comms/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Comms/Interface/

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/SystemModelBase-$(TARGET)-LinuxGCC/

_SystemModelBase_OBJS = \
	PropulsionLineMap.o \
	SourceStatus.o \
	SystemModel.o

SystemModelBase_OBJS = $(patsubst %,$(OBJDIR)%, $(_SystemModelBase_OBJS))

ALL_OBJS = $(sort $(SystemModelBase_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\

_TARGETS = SystemModelBase-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)SystemModelBase-$(TARGET).a: $(SystemModelBase_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)SystemModelBase-$(TARGET).a $(SystemModelBase_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

