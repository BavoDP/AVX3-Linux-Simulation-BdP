#
# Do all the Code Generation required for the HamJet.SystemAccess.AVX3.CAN project
#

TOPDIR = ../../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3SystemAccess.xml Version-HamJet.SystemAccess.AVX3.CAN.xml
BUILD_NUMBER ?= 0

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe

GENTIMESTAMPS := $(foreach file,$(GENERATED),$(TARGETDIR)$(file).ts)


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

