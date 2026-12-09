CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/ISO11783Types-$(TARGET)-LinuxGCC/

_ISO11783Types_OBJS = \
	Generated/Types.o \

ISO11783Types_OBJS = $(patsubst %,$(OBJDIR)%, $(_ISO11783Types_OBJS))

ALL_OBJS = $(sort $(ISO11783Types_OBJS))

DEPENDENCIES = \
	$(OUTPUT)HamRTime-$(TARGET).a\

_TARGETS = ISO11783Types-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: prebuild $(TARGETS)

#  Pre Build Steps
.PHONY: prebuild
prebuild:
	${MAKE} PYTHON=python3 -f ISO11783Types-CodeGen.mk Cpp

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)ISO11783Types-$(TARGET).a: $(ISO11783Types_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)ISO11783Types-$(TARGET).a $(ISO11783Types_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

