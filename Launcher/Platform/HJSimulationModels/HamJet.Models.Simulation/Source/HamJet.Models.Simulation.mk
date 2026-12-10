#
# Do all the Code Generation required for the HJSimulationModels component group
#

TOPDIR = ../../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-HJSimulationModels.xml Version-HamJet.Models.Simulation.xml
BUILD_NUMBER ?= 0

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe


all: $(TARGETDIR)VersionNumber.cs
	mkdir -p $(TARGETDIR)

# Generate the App's 'Version Number' C# source
#
$(TARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl FORCE
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(TARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

clean:
	rm -rf $(TARGETDIR)

FORCE:
