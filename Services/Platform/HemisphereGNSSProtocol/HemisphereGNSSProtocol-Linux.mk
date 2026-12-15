CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HemisphereGNSSProtocol-$(TARGET)-LinuxGCC/

_HemisphereGNSSProtocol_OBJS = \
	Message.o \
	Protocol.o \

HemisphereGNSSProtocol_OBJS = $(patsubst %,$(OBJDIR)%, $(_HemisphereGNSSProtocol_OBJS))

ALL_OBJS = $(sort $(HemisphereGNSSProtocol_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\
    
_TARGETS = HemisphereGNSSProtocol-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HemisphereGNSSProtocol-$(TARGET).a: $(HemisphereGNSSProtocol_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HemisphereGNSSProtocol-$(TARGET).a $(HemisphereGNSSProtocol_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

