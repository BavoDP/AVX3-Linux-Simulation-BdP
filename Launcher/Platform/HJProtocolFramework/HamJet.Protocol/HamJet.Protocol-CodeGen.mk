#
# Do all the Code Generation required for the HamJet.Protocol framework
#

TOPDIR = ../../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-HJProtocolFramework.xml Version-HamJet.Protocol.xml
BUILD_NUMBER ?= 0

PYTHON ?= python.exe

all: $(TARGETDIR)VersionNumber.cs $(TARGETDIR)VersionNumber.h
	mkdir -p $(TARGETDIR)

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
	@echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl -o $(TARGETDIR)VersionNumber.h \
		$(VERSIONXMLFILES)

clean:
	rm -rf $(TARGETDIR)

FORCE:
