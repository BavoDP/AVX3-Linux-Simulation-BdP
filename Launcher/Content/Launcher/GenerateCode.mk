#
# Do all the Code Generation required for the Launcher project
#

TOPDIR ?= ../../
TARGETDIR ?= Source/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
PYTHON ?= python.exe

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-Launcher.xml
BUILD_NUMBER ?= 0


all: $(TARGETDIR)VersionNumber.cs
	mkdir -p $(TARGETDIR)

clean:
	rm -rf $(TARGETDIR)

$(TARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(TARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

FORCE:
