CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/BaseProtocol-$(TARGET)-LinuxGCC/

_BaseProtocol_OBJS = \
	EncodedFields.o \
	HemisphereGNSSCodec.o \
	HemisphereGNSSFrame.o \
	NIL.o \
	NILChecksum.o \
	NILEncoderDecoder.o \
	NMEA0183Codec.o \
	NMEA0183Frame.o \

BaseProtocol_OBJS = $(patsubst %,$(OBJDIR)%, $(_BaseProtocol_OBJS))

ALL_OBJS = $(sort $(BaseProtocol_OBJS))

_TARGETS = BaseProtocol-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)BaseProtocol-$(TARGET).a: $(BaseProtocol_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)BaseProtocol-$(TARGET).a $(BaseProtocol_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

