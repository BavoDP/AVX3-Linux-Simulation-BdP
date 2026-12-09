#
# Do all the Code Generation required for the HamJet.SystemAccess.AVX3.Interop project
#

TOPDIR = ../../../
TARGETDIR = Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3SystemAccess.xml Version-HamJet.SystemAccess.AVX3.Interop.xml
BUILD_NUMBER ?= 0

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe

GENTIMESTAMPS := $(foreach file,$(GENERATED),$(TARGETDIR)$(file).ts)


all: $(TARGETDIR)VersionNumber.h
	mkdir -p $(TARGETDIR)

# Generate the App's 'Version Number' C++ header
#
$(TARGETDIR)VersionNumber.h: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl FORCE
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl -o $(TARGETDIR)VersionNumber.h \
		$(VERSIONXMLFILES)

clean:
	rm -rf $(TARGETDIR)

FORCE:
