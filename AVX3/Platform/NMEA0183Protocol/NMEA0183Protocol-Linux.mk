CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/HamRTime/Interface/
CFLAGS += -I$(SolutionDir)Platform/NMEA0183Types/Interface/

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/NMEA0183Protocol-$(TARGET)-LinuxGCC/

_NMEA0183Protocol_OBJS = \
	Protocol.o \
	Sentence.o \

NMEA0183Protocol_OBJS = $(patsubst %,$(OBJDIR)%, $(_NMEA0183Protocol_OBJS))

ALL_OBJS = $(sort $(NMEA0183Protocol_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\
    
_TARGETS = NMEA0183Protocol-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)NMEA0183Protocol-$(TARGET).a: $(NMEA0183Protocol_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)NMEA0183Protocol-$(TARGET).a $(NMEA0183Protocol_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

