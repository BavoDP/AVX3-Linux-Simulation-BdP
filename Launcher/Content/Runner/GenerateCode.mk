#
# Do all the Code Generation required for the Launcher's Runner project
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


all: $(TARGETDIR)VersionNumber.h
	mkdir -p $(TARGETDIR)

clean:
	rm -rf $(TARGETDIR)

$(TARGETDIR)VersionNumber.h: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl FORCE
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl -o $(TARGETDIR)VersionNumber.h \
		$(VERSIONXMLFILES)

FORCE:
