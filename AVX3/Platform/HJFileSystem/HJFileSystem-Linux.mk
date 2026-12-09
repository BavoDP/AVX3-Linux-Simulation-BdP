CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I./Source
CFLAGS += -I../HamRTime/Interface/
CFLAGS += -I../HJDataUtilities/Interface/
CFLAGS += -I../HJHAL/Interface/
CFLAGS += -I../BaseProtocol/Interface/
CFLAGS += -I../ISO11783Types/Interface/
CFLAGS += -I../ISO11783Protocol/Interface/
CFLAGS += -I../NMEA2000Types/Interface/
CFLAGS += -I../NMEA2000Protocol/Interface/
CFLAGS += -I../HJTypes/Interface/
CFLAGS += -I../HJProtocol/Interface/
CFLAGS += -I../ISO11783Comms/Interface/
CFLAGS += -I../HJDataLinkComms/Interface/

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HJNVFileSystem-$(TARGET)-LinuxGCC/


_HJFILESYSTEM_OBJS = \
	Bitset.o \
	Block.o \
	BlockHeader.o \
	File.o \
	Extensions/NVFileSystem.o \
	Extensions/NVStorage.o \
	FileSystemManager.o \

HJFILESYSTEM_OBJS = $(patsubst %,$(OBJDIR)%, $(_HJFILESYSTEM_OBJS))

ALL_OBJS = $(sort $(HJHAL_OBJS))

_TARGETS = HJFileSystem-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HJFileSystem-$(TARGET).a: $(HJFILESYSTEM_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HJFileSystem-$(TARGET).a $(HJFILESYSTEM_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

