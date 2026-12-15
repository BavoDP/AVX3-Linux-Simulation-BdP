CC = $(CROSS_COMPILE)g++
AR=ar

CFLAGS += -lrt -fno-threadsafe-statics
CFLAGS += -g -ggdb -Wall -Werror -std=c++20
CFLAGS += -I./Interface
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
OBJDIR ?= $(SolutionDir)Output/$(CONFIGURATION)/HamRTime-$(TARGET)-LinuxGCC/


# Blocking
_HAMRTIME_BLOCKING_OBJS = \
	Blocking/EventGroup.o \
        Extensions/Blocking/LinuxSignalHandler.o \

# Collections
_HAMRTIME_COLLECTIONS_OBJS = \
	Collections/BitArray.o \
	Collections/Blob.o \
	Collections/Buffer.o \
	Collections/LinkedList.o \
	Collections/List.o \
	Collections/Queue.o \
	Collections/TwoDimensionalBitset.o \
	Collections/SinglyLinkedList.o \

# Diagnostics
_HAMRTIME_DIAGNOSTICS_OBJS = \
	Diagnostics/Debug.o \
	Diagnostics/Trace.o \
	Diagnostics/StackChecker.o \
	Diagnostics/IntervalDiagnostic.o \
	Diagnostics/LevelDiagnostic.o \

# Math
_HAMRTIME_MATH_OBJS = \
	Math/Arithmetic.o \
	Math/Geometry.o \
	Math/Random.o \
	Math/Integrator.o \
	Math/Quaternion.o \

# Memory
_HAMRTIME_MEMORY_OBJS = \
	Memory/Heap.o \
	Memory/SystemHeap.o \

# Monitor
_HAMRTIME_MONITOR_OBJS = \
	Monitor/ConcurrentTrap.o

# Physics
_HAMRTIME_PHYSICS_OBJS = \
	Physics/Physics.o

# Timing
_HAMRTIME_TIMING_OBJS = \
	Timing/DateTime.o \
	Timing/ExpiryTimer.o \
	Timing/Hibernator.o \
	Timing/SoftwareTick.o \
	Timing/Stopwatch.o \
	Timing/SynchronisingTimer.o \
	Timing/TimeConverters.o \
	Timing/Timer.o \
	Timing/TimerManager.o \


# Utilities
_HAMRTIME_UTILITIES_OBJS = \
	Utilities/BitConverter.o \
	Utilities/CRC32.o \
	Utilities/CRC32STM.o \
	Utilities/CrockfordBase32.o \
	Utilities/IntelHexDecoder.o \
	Utilities/PID.o \
	Utilities/Jenkins96.o \
	Utilities/LeakyBucket.o \
	Utilities/StringHelper.o \
	Utilities/WPA2Passkey.o \

# Implementations
_HAMRTIME_IMPLEMENTATIONS_OBJS = \
	Implementations/Blocking/LinuxEventGroup.o \
	Implementations/Diagnostics/LinuxDebugger.o \
	Implementations/Diagnostics/LinuxTrace.o \
	Implementations/LinuxOSAL.o \
	Implementations/LinuxProcessRunner.o \
	Implementations/Memory/LinuxSystemHeap.o \
	Implementations/Threading/LinuxThread.o \
	Implementations/Threading/LinuxThreadHelper.o \
	Implementations/Threading/LinuxIdleThread.o \
	Implementations/Threading/LinuxMutex.o \
	Implementations/Timing/LinuxSystemTick.o \
	Implementations/Utilities/LinuxDirectory.o \
	Implementations/Utilities/LinuxSHA256.o \
	Implementations/Utilities/LinuxStringHelper.o \

_HAMRTIME_OBJS = \
	ErrorNo.o \
	$(_HAMRTIME_BLOCKING_OBJS) \
	$(_HAMRTIME_COLLECTIONS_OBJS)\
	$(_HAMRTIME_DIAGNOSTICS_OBJS) \
	$(_HAMRTIME_MATH_OBJS) \
	$(_HAMRTIME_MEMORY_OBJS) \
	$(_HAMRTIME_MONITOR_OBJS) \
    $(_HAMRTIME_PHYSICS_OBJS) \
	$(_HAMRTIME_TIMING_OBJS) \
	$(_HAMRTIME_UTILITIES_OBJS) \
	$(_HAMRTIME_IMPLEMENTATIONS_OBJS)\


HAMRTIME_OBJS = $(patsubst %,$(OBJDIR)%, $(_HAMRTIME_OBJS))

ALL_OBJS = $(sort $(HAMRTIME_OBJS))

_TARGETS = HamRTime-$(TARGET).a
TARGETS = $(patsubst %,$(OUTPUT)%,$(_TARGETS))

.PHONY : all
all: $(TARGETS)

$(OBJDIR)%.o: %.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) -o $@ $<

$(OUTPUT)HamRTime-$(TARGET).a: $(HAMRTIME_OBJS)
	mkdir -p $(dir $@)
	${AR} -rv $(OUTPUT)HamRTime-$(TARGET).a $(HAMRTIME_OBJS)

.PHONY : clean
clean:
	rm -f *.o $(TARGETS)

