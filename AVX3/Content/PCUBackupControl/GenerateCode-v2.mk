#
# Do Code Generation specific to PCUBackupControl-v2
#

TOPDIR = ../../
SOURCEDIR = Source/
TARGETDIR = Source/Implementations/V2/Generated/

PYTHON ?= python.exe

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

# HAL (Hardware Abstraction Layer)
HALGENDIR = $(CODEGENDIR)HALGen/
HALGENSOURCEDIR = $(HALGENDIR)Source/
HALGENTEMPLATEDIR = $(TOPDIR)Platform/HJHAL/Templates/
HALXMLFILE = $(TOPDIR)Platform/HJHardwareDefinitions/PCUbackupF405h200HAL.xml
HALOVERRIDEXMLFILE = Source/PCUbackupF405h200HALoverride.xml

all: Common HAL

# 'Common' refers to base code that was shared between PCUv1 and PCUv2. PCUv1 has been retired & removed
# so, it's not really common any more! This might be useful if we ever have a PCUv3 ... or we might choose
# to unwind the 'Common' and Implementations folder structure in due course.
Common:
	$(MAKE) -f GenerateCode.mk all

HAL: $(TARGETDIR)HAL-STM32F4xx.cpp $(TARGETDIR)HAL-Win32.cpp $(TARGETDIR)HAL-LinuxSim.cpp $(TARGETDIR)HWMap.h

$(TARGETDIR)HAL-STM32F4xx.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HAL-STM32F4xx.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-STM32F4xx.cpp.tmpl -o $(TARGETDIR)HAL-STM32F4xx.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-STM32F4xx.cpp $(TARGETDIR)HAL-STM32F4xx.cpp

$(TARGETDIR)HAL-LinuxSim.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HAL-LinuxSim.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-LinuxSim.cpp.tmpl -o $(TARGETDIR)HAL-LinuxSim.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-LinuxSim.cpp $(TARGETDIR)HAL-LinuxSim.cpp

$(TARGETDIR)HAL-Win32.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HAL-Win32.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-Win32.cpp.tmpl -o $(TARGETDIR)HAL-Win32.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-Win32.cpp $(TARGETDIR)HAL-Win32.cpp

$(TARGETDIR)HWMap.h: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HWMap.h.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HWMap.h.tmpl -o $(TARGETDIR)HWMap.h $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HWMap.h $(TARGETDIR)HWMap.h

clean:
	rm -rf $(TARGETDIR)
	$(MAKE) -f GenerateCode.mk clean

FORCE:
