#
# Do all the Code Generation required for the DanfossECSSystemModel component group
#

TOPDIR = ../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-HamJet.Models.SystemModels.DanfossECS.xml
BUILD_NUMBER ?= 0

PYTHON ?= python.exe

all: $(TARGETDIR)VersionNumber.cs
	mkdir -p $(TARGETDIR)

# Generate the DLL's 'Version Number' C# source
#
$(TARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(TARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

clean:
	rm -rf $(TARGETDIR)

