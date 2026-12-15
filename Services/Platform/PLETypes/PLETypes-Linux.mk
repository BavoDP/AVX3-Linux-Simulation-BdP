CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++11
CFLAGS += -I./Interface
CFLAGS += -I$(SolutionDir)Platform/BaseProtocol/Interface/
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/PLETypes-$(TARGET)-LinuxGCC/

_PLETypes_OBJS = \
	Generated/Types.o \
	Convert.o \

PLETypes_OBJS = $(patsubst %,$(OBJDIR)%, $(_PLETypes_OBJS))

ALL_OBJS = $(sort $(PLETypes_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\
    
_TARGETS = PLETypes-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
.PHONY: prebuild
prebuild:
	${MAKE} PYTHON=python3 -f PLETypes-CodeGen.mk Cpp
    
$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)PLETypes-$(TARGET).a: $(PLETypes_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)PLETypes-$(TARGET).a $(PLETypes_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

