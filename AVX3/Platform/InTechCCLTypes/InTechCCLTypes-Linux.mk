CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++17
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/InTechCCLTypes-$(TARGET)-LinuxGCC/

_InTechCCLTypes_OBJS = \
	Generated/Types.o \

InTechCCLTypes_OBJS = $(patsubst %,$(OBJDIR)%, $(_InTechCCLTypes_OBJS))

ALL_OBJS = $(sort $(InTechCCLTypes_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\

_TARGETS = InTechCCLTypes-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
.PHONY: prebuild
prebuild:
	${MAKE} PYTHON=python3 -f InTechCCLTypes-CodeGen.mk Cpp

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)InTechCCLTypes-$(TARGET).a: $(InTechCCLTypes_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)InTechCCLTypes-$(TARGET).a $(InTechCCLTypes_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

