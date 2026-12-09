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

# FSM (Finite State Machine)
FSMGENDIR = $(CODEGENDIR)FSMGen/
FSMGENSOURCEDIR = $(FSMGENDIR)Source/
FSMTEMPLATEDIR = $(FSMGENDIR)Templates/

# HAL (Hardware Abstraction Layer)
HALGENDIR = $(CODEGENDIR)HALGen/
HALGENSOURCEDIR = $(HALGENDIR)Source/
HALGENTEMPLATEDIR = $(TOPDIR)Platform/HJHAL/Templates/
HALXMLFILE = $(TOPDIR)Platform/HJHardwareDefinitions/EIUethF469h100HAL.xml
HALOVERRIDEXMLFILE = Source/EIUethF469h100HALoverride.xml

NODENAME = ESIUControlInterface
MICRONAME = EIUeth

# Node Diagnostics Data Generation
DIAGNOSTICSGENDIR = $(CODEGENDIR)DiagnosticsGen/
DIAGNOSTICSSOURCEDIR = $(DIAGNOSTICSGENDIR)Source/
DIAGNOSTICSTEMPLATEDIR = $(COMMONDIR)Templates/
DIAGNOSTICSXMLDIR = $(TOPDIR)/Platform/AVX3DiagnosticsDefinition/
DIAGNOSTICSXMLFILES = $(DIAGNOSTICSXMLDIR)$(NODENAME)Diagnostics.xml $(DIAGNOSTICSXMLDIR)$(MICRONAME)Diagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml

# Network Stack Generation
NETWORKSTACKGENDIR = $(CODEGENDIR)NetworkStackGen/
NETWORKSTACKSOURCEDIR = $(NETWORKSTACKGENDIR)Source/
NETWORKSTACKTEMPLATEDIR = $(TOPDIR)Platform/HJNetworkComms/Templates/
NETWORKSTACKXMLDIR = Definitions/
NETWORKSTACKXMLFILE = $(NETWORKSTACKXMLDIR)$(NODENAME)NetworkStack.xml

# Error & Notification Generation
ERRORANDNOTIFICATIONSGENDIR = $(CODEGENDIR)ErrorAndNotificationsGen/
ERRORANDNOTIFICATIONSGEN = $(ERRORANDNOTIFICATIONSGENDIR)Source/ErrorAndNotificationsGen.py
ERRORANDNOTIFICATIONSTEMPLATEDIR = $(COMMONDIR)Templates/
ERRORANDNOTIFICATIONSXMLDIR = $(TOPDIR)Platform/AVX3NotificationDefinitions/
ERRORANDNOTIFICATIONSXMLFILE = $(ERRORANDNOTIFICATIONSXMLDIR)ElectricalSystemErrorsAndNotifications.xml

# Types XML Files
AVX3TYPESXMLDIR = $(TOPDIR)Platform/AVX3Types/Definitions/
HJTYPESXMLDIR = $(TOPDIR)Platform/HJTypes/Definitions/
DANFOSSECSTYPESXMLDIR = $(TOPDIR)Platform/DanfossECSTypes/Definitions/
CORVUSESSTYPESXMLDIR = $(TOPDIR)Platform/CorvusESSTypes/Definitions/
XCTYPESXMLDIR = $(TOPDIR)Platform/XCTypes/Definitions/
TYPESXMLFILES = $(AVX3TYPESXMLDIR)Types.xml $(HJTYPESXMLDIR)Types.xml $(XCTYPESXMLDIR)Types.xml
TYPESXMLLIST = `echo $(TYPESXMLFILES) | sed 's/ /,/g'`

# Node App Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3.xml Version-$(NODENAME).xml
BUILD_NUMBER ?= 0

# Triggers src
TRIGGERS =  PeriodicTriggers.cpp
TRIGGERS += FunctionTriggers.cpp

PGTRIGGERS = PGTriggers.cpp
PGTRIGGERS += PGRequestTriggers.cpp
PGTRIGGERS += PGCommandTriggers.cpp
PGTRIGGERS += PGComplexRequestTriggers.cpp

TRIGGERTIMESTAMPS := $(foreach file,$(TRIGGERS),$(TARGETDIR)$(file).trigger.ts)
PGTRIGGERTIMESTAMPS := $(foreach file,$(PGTRIGGERS),$(TARGETDIR)$(file).pgtrigger.ts)

all: Triggers FSM HAL DIAGNOSTICS NETWORK ERRORS Version

# Triggers is dependent on DIAGNOSTICS because we need to generate the xxxDiagnostics.h file *before* running
# Doxygen so that the diagnostic request handlers get hooked to the appropriate trigger.
Triggers: DIAGNOSTICS $(TARGETDIR)Attributes.xml $(TRIGGERTIMESTAMPS) $(PGTRIGGERTIMESTAMPS)
HAL: $(TARGETDIR)HAL-STM32F4xx.cpp $(TARGETDIR)HAL-Win32.cpp $(TARGETDIR)HWMap.h
DIAGNOSTICS: $(TARGETDIR)$(NODENAME)Diagnostics.h $(TARGETDIR)$(NODENAME)Diagnostics.cpp
NETWORK: $(TARGETDIR)NetworkMap.h $(TARGETDIR)NetworkStack.cpp $(TARGETDIR)NetworkPools-Win32.cpp $(TARGETDIR)NetworkPools-STM32.cpp
ERRORS: $(TARGETDIR)ElectricalSystemErrorControllerData.h $(TARGETDIR)ElectricalSystemErrorControllerData.cpp $(TARGETDIR)AVX3ErrorCheckers.cpp $(TARGETDIR)XCPErrorCheckers.cpp $(TARGETDIR)CorvusErrorCheckers.cpp $(TARGETDIR)DanfossErrorCheckers.cpp $(TARGETDIR)HJECSErrorCheckers.cpp $(TARGETDIR)InTechErrorCheckers.cpp $(TARGETDIR)ErrorsAndNotifications.md
FSM: $(TARGETDIR)BaseDanfossVesselModeControlSTM.h $(TARGETDIR)BaseDanfossVesselModeControlSTM.cpp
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
	cmd.exe /C "del /F /Q $(shell echo "$(TARGETDIR)Doxygen" | sed 's/\//\\/g') 1>nul"
	$(DOXYGEN)
	echo Building Attributes.xml
	$(PYTHON) $(TRIGGERGENSOURCEDIR)AttributeGen.py -t $(TRIGGERGENTEMPLATEDIR)Attributes.xml.tmpl -o $@ "$(TARGETDIR)Doxygen/class*.xml" "$(TARGETDIR)Doxygen/namespace*.xml"

#
# FSM
#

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


#
# HAL
#
$(TARGETDIR)HAL-STM32F4xx.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HAL-STM32F4xx.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-STM32F4xx.cpp.tmpl -o $(TARGETDIR)HAL-STM32F4xx.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-STM32F4xx.cpp $(TARGETDIR)HAL-STM32F4xx.cpp

$(TARGETDIR)HAL-Win32.cpp: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HAL-Win32.cpp.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HAL-Win32.cpp.tmpl -o $(TARGETDIR)HAL-Win32.cpp $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HAL-Win32.cpp $(TARGETDIR)HAL-Win32.cpp

$(TARGETDIR)HWMap.h: $(HALXMLFILE) $(HALOVERRIDEXMLFILE) $(HALGENTEMPLATEDIR)HWMap.h.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(HALGENSOURCEDIR)HALGen.py -t $(HALGENTEMPLATEDIR)HWMap.h.tmpl -o $(TARGETDIR)HWMap.h $(HALXMLFILE) $(HALOVERRIDEXMLFILE)
	$(PYTHON) $(GENRESTYLER) $(TARGETDIR)HWMap.h $(TARGETDIR)HWMap.h

#
# Diagnostics
#
$(TARGETDIR)$(NODENAME)Diagnostics.h: $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.h.tmpl $(DIAGNOSTICSXMLFILES) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py -t $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.h.tmpl -o $@ $(DIAGNOSTICSXMLFILES)

$(TARGETDIR)$(NODENAME)Diagnostics.cpp: $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.cpp.tmpl $(DIAGNOSTICSXMLFILES) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(DIAGNOSTICSSOURCEDIR)DiagnosticsGen.py -t $(DIAGNOSTICSTEMPLATEDIR)Diagnostics.cpp.tmpl -o $@ -d $(TYPESXMLLIST) $(DIAGNOSTICSXMLFILES)

#
# Network Stack
#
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

$(TARGETDIR)NetworkPools-STM32.cpp: $(NETWORKSTACKTEMPLATEDIR)NetworkPools-STM32.cpp.tmpl $(NETWORKSTACKXMLFILE) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(NETWORKSTACKSOURCEDIR)NetworkStackGen.py -t $(NETWORKSTACKTEMPLATEDIR)NetworkPools-STM32.cpp.tmpl -o $@ $(NETWORKSTACKXMLFILE)

#
# Errors
#

$(TARGETDIR)ElectricalSystemErrorControllerData.h: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)ErrorControllerData.h.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)ErrorControllerData.h.tmpl -o $@ -d $(TYPESXMLLIST) $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)ElectricalSystemErrorControllerData.cpp: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)ErrorControllerData.cpp.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)ErrorControllerData.cpp.tmpl -o $@ -d $(TYPESXMLLIST) $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)ErrorsAndNotifications.md: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)ErrorsAndNotifications.md.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)ErrorsAndNotifications.md.tmpl -o $@ -d $(TYPESXMLLIST) $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)AVX3ErrorCheckers.cpp: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl -o $@ -d $(TYPESXMLLIST) -D origin=AVX3 $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)XCPErrorCheckers.cpp: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl -o $@ -d $(TYPESXMLLIST) -D origin=XCP $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)CorvusErrorCheckers.cpp: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl -o $@ -d $(TYPESXMLLIST) -D origin=Corvus $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)DanfossErrorCheckers.cpp: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl -o $@ -d $(TYPESXMLLIST) -D origin=Danfoss $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)HJECSErrorCheckers.cpp: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl -o $@ -d $(TYPESXMLLIST) -D origin=HJECS $(ERRORANDNOTIFICATIONSXMLFILE)

$(TARGETDIR)InTechErrorCheckers.cpp: $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl $(ERRORANDNOTIFICATIONSXMLFILE) $(ERRORANDNOTIFICATIONSGEN)
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(ERRORANDNOTIFICATIONSGEN) -t $(ERRORANDNOTIFICATIONSTEMPLATEDIR)OptionalErrorCheckers.cpp.tmpl -o $@ -d $(TYPESXMLLIST) -D origin=InTech $(ERRORANDNOTIFICATIONSXMLFILE)

#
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
