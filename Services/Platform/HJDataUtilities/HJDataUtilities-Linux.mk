CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt -fno-threadsafe-statics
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HJDataUtilities-$(TARGET)-LinuxGCC/


# Blocking
_HJDATAUTILITIES_OBJS = \
	Packer.o \
	Unpacker.o \


HJDATAUTILITIES_OBJS = $(patsubst %,$(OBJDIR)%, $(_HJDATAUTILITIES_OBJS))

ALL_OBJS = $(sort $(HJDATAUTILITIES_OBJS))

_TARGETS = HJDataUtilities-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HJDataUtilities-$(TARGET).a: $(HJDATAUTILITIES_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HJDataUtilities-$(TARGET).a $(HJDATAUTILITIES_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

