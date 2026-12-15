#
# Do all the Code Generation required for the HamJet.Comms project
#

TOPDIR = ../../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
TRIGGERGENDIR = $(CODEGENDIR)AttributeBasedCodeGen/
TRIGGERGENSOURCEDIR = $(TRIGGERGENDIR)Source/
TRIGGERGENTEMPLATEDIR = $(TRIGGERGENDIR)Templates/
PGTRIGGERGENTEMPLATEDIR = $(TOPDIR)Platform/HJNetworkComms/Templates/

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-HJCANFramework.xml Version-HamJet.CANComms.xml
BUILD_NUMBER ?= 0

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe
DOXYGEN ?= doxygen.exe

TRIGGERS =  PeriodicTriggers.cpp
TRIGGERS += FunctionTriggers.cpp

PGTRIGGERS = PGTriggers.cpp
PGTRIGGERS += PGRequestTriggers.cpp
PGTRIGGERS += PGCommandTriggers.cpp
PGTRIGGERS += PGComplexRequestTriggers.cpp

TRIGGERTIMESTAMPS := $(foreach file,$(TRIGGERS),$(TARGETDIR)$(file).trigger.ts)
PGTRIGGERTIMESTAMPS := $(foreach file,$(PGTRIGGERS),$(TARGETDIR)$(file).pgtrigger.ts)


interop: $(TARGETDIR)Attributes.xml $(TRIGGERTIMESTAMPS) $(PGTRIGGERTIMESTAMPS) $(TARGETDIR)VersionNumber.h
	mkdir -p $(TARGETDIR)

cSharp:  $(TARGETDIR)VersionNumber.cs
	mkdir -p $(TARGETDIR)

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


# Generate the App's 'Version Number' C# source
#
$(TARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(TARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)


# Generate the App's 'Version Number' C++ header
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
