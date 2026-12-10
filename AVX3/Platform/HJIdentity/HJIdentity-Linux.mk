CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I../HamRTime/Interface/
CFLAGS += -I../AVX3Types/Interface/
CFLAGS += -I../HJIdentity/Interface/
CFLAGS += -I../HJTypes/Interface/
CFLAGS += -I../HJConsoleApp/Interface/
CFLAGS += -I../HJDataUtilities/Interface/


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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HJIdentity-$(TARGET)-LinuxGCC/


_IDENTITY_OBJS = \
	NodeIdentity.o\
	Revision.o\
	Version.o\
	Implementations/LinuxNodeIdentity.o

IDENTITY_OBJS = $(patsubst %,$(OBJDIR)%, $(_IDENTITY_OBJS))

ALL_OBJS = $(sort $(HJHAL_OBJS))

_TARGETS = HJIdentity-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HJIdentity-$(TARGET).a: $(IDENTITY_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HJIdentity-$(TARGET).a $(IDENTITY_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

