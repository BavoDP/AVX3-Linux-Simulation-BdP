#
# Do all the Code Generation required for the AVX3NodeRecords component
#

TOPDIR = ../../../
TARGETDIR = Source/Generated/
HEADERTARGETDIR = Interface/AVX3NodeRecords/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3NodeRecords.xml Version-AVX3NodeRecords.xml
BUILD_NUMBER ?= 0

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe


all: $(TARGETDIR)VersionNumber.cs
	mkdir -p $(TARGETDIR)
	$(MAKE) -f ./GenerateCode.mk CS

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
