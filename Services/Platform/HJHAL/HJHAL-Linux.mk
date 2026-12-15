CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
CFLAGS += -I../BaseProtocol/Interface
CFLAGS += -I../HamRTime/Interface/
CFLAGS += -I../HemisphereGNSSProtocol/Interface
CFLAGS += -I../HJDataUtilities/Interface/
CFLAGS += -I../HJTypes/Interface
CFLAGS += -I../NMEA0183Protocol/Interface
CFLAGS += -I../NMEA0183Types/Interface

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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HJHAL-$(TARGET)-LinuxGCC/


# No need to build the stub.
_HJHAL_NOT_BUILT = \
	HAL.stub.o \


_HJHAL_DRIVER_OBJS = \
	ADCDriver.o \
	CANOverNILDriver.o \
	CHIMUMicroVRUDriver.o \
	HAL.o \
	ISL28023ADCDriver.o \
	MLX90316ADCDriver.o \
	NILOverUSARTDriver.o \
	PCA9655EGPIODriver.o \
	TLC5971PWMDriver.o  \
	uPInternalFlashLayout.o \
	GPSDriver.o \
	Extensions/LinuxNVDriver.o \
	Extensions/LinuxPipeDriver.o \
	Extensions/LinuxRTCDriver.o \
	Extensions/LinuxSocketDriver.o \
	Extensions/LinuxClientSocketDriver.o \
	Extensions/LinuxServerSocketDriver.o \
	Extensions/LinuxPipeOverSocketDriver.o \
	Extensions/LinuxuPDriver.o \
	Extensions/LinuxUSARTOverPipeDriver.o

_HJHAL_OBJS = \
	$(_HJHAL_DRIVER_OBJS)


HJHAL_OBJS = $(patsubst %,$(OBJDIR)%, $(_HJHAL_OBJS))

ALL_OBJS = $(sort $(HJHAL_OBJS))

_TARGETS = HJHAL-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HJHAL-$(TARGET).a: $(HJHAL_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HJHAL-$(TARGET).a $(HJHAL_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

