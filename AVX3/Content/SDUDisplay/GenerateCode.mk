#
# Do all the Code Generation required for the project
#

TOPDIR = ../../
COMMONDIR = ../Common/
SOURCEDIR = Source/
TARGETDIR = Source/Generated/

PYTHON ?= python.exe
DOXYGEN ?= doxygen.exe

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

# Triggers
TRIGGERGENDIR = $(CODEGENDIR)AttributeBasedCodeGen/
TRIGGERGENSOURCEDIR = $(TRIGGERGENDIR)Source/
TRIGGERGENTEMPLATEDIR = $(TRIGGERGENDIR)Templates/
PGTRIGGERGENTEMPLATEDIR = $(TOPDIR)Platform/HJNetworkComms/Templates/

# HAL (Hardware Abstraction Layer)
HALGENDIR = $(CODEGENDIR)HALGen/
HALGENSOURCEDIR = $(HALGENDIR)Source/
HALGENTEMPLATEDIR = $(TOPDIR)Platform/HJHAL/Templates/
HALXMLFILE = $(TOPDIR)Platform/HJHardwareDefinitions/SDUcomiMX6h100HAL.xml
HALOVERRIDEXMLFILE = Source/SDUcomiMX6h100HALoverride.xml
HALOVERRIDEXMLFILE_LINUXSIM = Source/SDUcomiMX6h100HALoverride-LinuxSim.xml
	
# NOTIFICATION (Notification Database)
NOTIFICATIONGENDIR = $(CODEGENDIR)NotificationDatabaseGen/
NOTIFICATIONGENSOURCEDIR = $(NOTIFICATIONGENDIR)Source/
NOTIFICATIONTEMPLATEDIR = Templates/
NOTIFICATIONXMLFILE = $(TOPDIR)Platform/AVX3NotificationDefinitions/NotificationDatabase.xml

# FSM (Finite State Machine)
FSMGENDIR = $(CODEGENDIR)FSMGen/
FSMGENSOURCEDIR = $(FSMGENDIR)Source/
FSMTEMPLATEDIR = $(FSMGENDIR)Templates/

NODENAME = SDUDisplay

# Node Diagnostics Data Generation
DIAGNOSTICSGENDIR = $(CODEGENDIR)DiagnosticsGen/
DIAGNOSTICSSOURCEDIR = $(DIAGNOSTICSGENDIR)Source/
DIAGNOSTICSTEMPLATEDIR = $(COMMONDIR)Templates/
DIAGNOSTICSXMLDIR = $(TOPDIR)/Platform/AVX3DiagnosticsDefinition/
DIAGNOSTICSXMLFILES = $(DIAGNOSTICSXMLDIR)$(NODENAME)Diagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml

# Node Parameter .h/.cpp Generation
PARAMETERGENDIR = $(CODEGENDIR)ParameterGen/
PARAMETERSOURCEDIR = $(PARAMETERGENDIR)Source/
PARAMETERTEMPLATEDIR = $(COMMONDIR)/Templates/
PARAMETERXMLFILE = $(TOPDIR)/Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
PARAMETERTYPESXMLFILES = $(TOPDIR)Platform/AVX3Types/Definitions/Types.xml,$(TOPDIR)Platform/HJTypes/Definitions/Types.xml,$(TOPDIR)Platform/NMEA0183Types/Definitions/Types.xml,$(TOPDIR)Platform/XCTypes/Definitions/Types.xml

# Network Stack Generation
NETWORKSTACKGENDIR = $(CODEGENDIR)NetworkStackGen/
NETWORKSTACKSOURCEDIR = $(NETWORKSTACKGENDIR)Source/
NETWORKSTACKTEMPLATEDIR = $(TOPDIR)Platform/HJNetworkComms/Templates/
NETWORKSTACKXMLDIR = Definitions/
NETWORKSTACKXMLFILE = $(NETWORKSTACKXMLDIR)$(NODENAME)NetworkStack.xml

# Types XML Files
AVX3TYPESXMLDIR = $(TOPDIR)Platform/AVX3Types/Definitions/
HJTYPESXMLDIR = $(TOPDIR)Platform/HJTypes/Definitions/
AVX3TYPESXMLFILE = $(AVX3TYPESXMLDIR)Types.xml
TYPESXMLFILES = $(AVX3TYPESXMLFILE) $(HJTYPESXMLDIR)Types.xml

# Node App Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3.xml Version-$(NODENAME).xml
BUILD_NUMBER ?= 0

# Triggers src
TRIGGERS =  PeriodicTriggers.cpp
TRIGGERS += LinuxPeriodicTriggers.cpp
TRIGGERS += FunctionTriggers.cpp
TRIGGERS += LinuxFunctionTriggers.cpp

PGTRIGGERS = PGTriggers.cpp
PGTRIGGERS += LinuxPGTriggers.cpp
PGTRIGGERS += PGRequestTriggers.cpp
PGTRIGGERS += PGCommandTriggers.cpp
PGTRIGGERS += PGComplexRequestTriggers.cpp

TRIGGERTIMESTAMPS := $(foreach file,$(TRIGGERS),$(TARGETDIR)$(file).trigger.ts)
PGTRIGGERTIMESTAMPS := $(foreach file,$(PGTRIGGERS),$(TARGETDIR)$(file).pgtrigger.ts)

all: Triggers FSM NOTIFICATION HAL DIAGNOSTICS PARAMETERS NETWORK Version

# Triggers is dependent on DIAGNOSTICS (& PARAMETERS) because we need to generate the xxxDiagnostics.h file *before* running
# Doxygen so that the diagnostic request handlers get hooked to the appropriate trigger.
Triggers: DIAGNOSTICS PARAMETERS $(TARGETDIR)Attributes.xml $(TRIGGERTIMESTAMPS) $(PGTRIGGERTIMESTAMPS)
FSM: $(TARGETDIR)BaseMainAreaSTM.h $(TARGETDIR)BaseMainAreaSTM.cpp $(TARGETDIR)BaseSoftwareUpdateSTM.h $(TARGETDIR)BaseSoftwareUpdateSTM.cpp
HAL: $(TARGETDIR)HAL-Linux.cpp $(TARGETDIR)HAL-Win32.cpp $(TARGETDIR)HAL-LinuxSim.cpp $(TARGETDIR)HWMap.h
NOTIFICATION: $(TARGETDIR)DisplayNotificationDatabase.cpp
DIAGNOSTICS: $(TARGETDIR)$(NODENAME)Diagnostics.h $(TARGETDIR)$(NODENAME)Diagnostics.cpp
PARAMETERS: $(TARGETDIR)Parameters.h $(TARGETDIR)Parameters.cpp
NETWORK: $(TARGETDIR)NetworkMap.h $(TARGETDIR)NetworkStack.cpp $(TARGETDIR)NetworkPools-Win32.cpp $(TARGETDIR)NetworkPools-Linux.cpp
Version: $(TARGETDIR)VersionNumber.h

# The real code is generated as a side-effect of updating the timestamp (%.ts) file
# We expect a Template file to exist based on the name of the generated file (%.tmpl)
#
$(TARGETDIR)%.trigger.ts: $(TRIGGERGENTEMPLATEDIR)%.tmpl $(TARGETDIR)Attributes.xml
	echo Generating $*
	$(PYTHON) $(TRIGGERGENSOURCEDIR)$(if $(findstring Periodic, $<),PeriodicTriggerGen.py,TriggerGen.py) -t $< -o $(TARGETDIR)$* $(TARGETDIR)Attributes.xml
	touch $@

$(TARGETDIR)%.pgtrigger.ts: $(PGTRIGGERGENTEMPLATEDIR)%.tmpl $(TARGETDIR)Attributes.xml
	echo Generating $*
	$(PYTHON) $(TRIGGERGENSOURCEDIR)PGTriggerGen.py -t $< -o $(TARGETDIR)$* $(TARGETDIR)Attributes.xml
	touch $@

# Always re-run doxygen, as this is quicker than checking if we need to
# The new Attributes.xml will only be written if it changed to prevent unnecessarily
# rebuilding the triggers code
#
$(TARGETDIR)Attributes.xml: FORCE
	mkdir -p $(TARGETDIR)
	echo Need to build Attributes.xml - running doxygen
	rm -rf $(TARGETDIR)Doxygen/*
	$(DOXYGEN)
	echo Building Attributes.xml
	$(PYTHON) $(TRIGGERGENSOURCEDIR)AttributeGen.py -t $(TRIGGERGENTEMPLATEDIR)Attributes.xml.tmpl -o $@ "$(TARGETDIR)Doxygen/class*.xml" "$(TARGETDIR)Doxygen/namespace*.xml" ;\

$(TARGETDIR)Base%STM.h: $(FSMTEMPLATEDIR)FlatFSM.h.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		 -o $@ -t $< \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(TARGETDIR)Base%STM.cpp: $(FSMTEMPLATEDIR)FlatFSM.cpp.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		-o $@ -t $< \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(TARGETDIR)HAL-Linux.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HAL-Linux.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-Linux.cpp.tmpl -o $(TARGETDIR)HAL-Linux.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-Linux.cpp $(TARGETDIR)HAL-Linux.cpp

$(TARGETDIR)HAL-Win32.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HAL-Win32.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-Win32.cpp.tmpl -o $(TARGETDIR)HAL-Win32.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-Win32.cpp $(TARGETDIR)HAL-Win32.cpp

$(TARGETDIR)HAL-LinuxSim.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE_LINUXSIM) $(HALGENTEMPLATEDIR)HAL-LinuxSim.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-LinuxSim.cpp.tmpl -o $(TARGETDIR)HAL-LinuxSim.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE_LINUXSIM)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-LinuxSim.cpp $(TARGETDIR)HAL-LinuxSim.cpp

$(TARGETDIR)HWMap.h: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HWMap.h.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HWMap.h.tmpl -o $(TARGETDIR)HWMap.h $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HWMap.h $(TARGETDIR)HWMap.h

$(TARGETDIR)DisplayNotificationDatabase.cpp: $(NOTIFICATIONTEMPLATEDIR)DisplayNotificationDatabase.cpp.tmpl $(NOTIFICATIONXMLFILE) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py -o $@ -t $< -d $(AVX3TYPESXMLFILE) \
		$(NOTIFICATIONXMLFILE)
	$(PYTHON) $(GENRESTYLER) $@ $@

$(TARGETDIR)$(NODENAME)Diagnostics.h: $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.h.tmpl $(DIAGNOSTICSXMLFILES) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py -t $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.h.tmpl -o $@ $(DIAGNOSTICSXMLFILES)

$(TARGETDIR)$(NODENAME)Diagnostics.cpp: $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.cpp.tmpl $(DIAGNOSTICSXMLFILES) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py -t $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.cpp.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(DIAGNOSTICSXMLFILES)

 $(TARGETDIR)Parameters.h: $(PARAMETERTEMPLATEDIR)Parameters.h.tmpl $(PARAMETERXMLFILE)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(PARAMETERSOURCEDIR)ParameterGen.py -a $(NODENAME) -t $(PARAMETERTEMPLATEDIR)Parameters.h.tmpl -o $@ -d $(PARAMETERTYPESXMLFILES) -p $(TOPDIR)Platform/AVX3Protocol/Definitions/Protocol.xml $(PARAMETERXMLFILE)

 $(TARGETDIR)Parameters.cpp: $(PARAMETERTEMPLATEDIR)Parameters.cpp.tmpl $(PARAMETERXMLFILE)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(PARAMETERSOURCEDIR)ParameterGen.py -a $(NODENAME) -t $(PARAMETERTEMPLATEDIR)Parameters.cpp.tmpl -o $@ -d $(PARAMETERTYPESXMLFILES) -p $(TOPDIR)Platform/AVX3Protocol/Definitions/Protocol.xml $(PARAMETERXMLFILE)

$(TARGETDIR)NetworkMap.h: $(NETWORKSTACKTEMPLATEDIR)NetworkMap.h.tmpl $(NETWORKSTACKXMLFILE) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py -t $(NETWORKSTACKTEMPLATEDIR)NetworkMap.h.tmpl -o $@ $(NETWORKSTACKXMLFILE)

$(TARGETDIR)NetworkStack.cpp: $(NETWORKSTACKTEMPLATEDIR)NetworkStack.cpp.tmpl $(NETWORKSTACKXMLFILE) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py -t $(NETWORKSTACKTEMPLATEDIR)NetworkStack.cpp.tmpl -o $@ $(NETWORKSTACKXMLFILE)

$(TARGETDIR)NetworkPools-Win32.cpp: $(NETWORKSTACKTEMPLATEDIR)NetworkPools-Win32.cpp.tmpl $(NETWORKSTACKXMLFILE) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py -t $(NETWORKSTACKTEMPLATEDIR)NetworkPools-Win32.cpp.tmpl -o $@ $(NETWORKSTACKXMLFILE)

$(TARGETDIR)NetworkPools-Linux.cpp: $(NETWORKSTACKTEMPLATEDIR)NetworkPools-Linux.cpp.tmpl $(NETWORKSTACKXMLFILE) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py -t $(NETWORKSTACKTEMPLATEDIR)NetworkPools-Linux.cpp.tmpl -o $@ $(NETWORKSTACKXMLFILE)

# Generate the App's 'Version Number' header
#
$(TARGETDIR)VersionNumber.h: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl -o $(TARGETDIR)VersionNumber.h \
		$(VERSIONXMLFILES)

clean:
	rm -rf $(TARGETDIR)

FORCE:
