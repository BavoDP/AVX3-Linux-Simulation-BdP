CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA2000Types/Interface/
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/
CFLAGS += -I$(SolutionDir)Platform/HJDataUtilities/Interface/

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/NMEA2000Protocol-$(TARGET)-LinuxGCC/

_NMEA2000Protocol_OBJS = \
	Generated/Protocol.o \

NMEA2000Protocol_OBJS = $(patsubst %,$(OBJDIR)%, $(_NMEA2000Protocol_OBJS))

ALL_OBJS = $(sort $(NMEA2000Protocol_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\
    
_TARGETS = NMEA2000Protocol-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
.PHONY: prebuild
prebuild:
	${MAKE} PYTHON=python3 -f NMEA2000Protocol-CodeGen.mk Cpp
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)NMEA2000Protocol-$(TARGET).a: $(NMEA2000Protocol_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)NMEA2000Protocol-$(TARGET).a $(NMEA2000Protocol_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

