#
# Do all the Code Generation required for the AVX3.PCUv2Emulator project
#

TOPDIR = ../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
PYTHON ?= python.exe

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3HWEmulators.xml Version-PCUv2Emulator.xml
BUILD_NUMBER ?= 0


all: $(TARGETDIR)VersionNumber.cs
	mkdir -p $(TARGETDIR)

clean:
	rm -rf $(TARGETDIR)

# Generate the App's 'Version Number' source
#
$(TARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl FORCE
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(TARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

FORCE:

