#
# Do all the Code Generation required for the HJECSSystemModel component group
#

TOPDIR = ../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-HamJet.Models.SystemModels.HJECS.xml
BUILD_NUMBER ?= 0

PYTHON ?= python.exe

include $(CODEGENDIR)Common/CodeGenCommon.mk

all: $(TARGETDIR)VersionNumber.cs
	$(call MKDIR_P,$(TARGETDIR))

# Generate the DLL's 'Version Number' C# source
#
$(TARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl
	$(call MKDIR_P,$(TARGETDIR))
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(TARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

clean:
	$(call RM_RF,$(TARGETDIR))
