#
# Do all the Code Generation required for the project
#

TOPDIR = ../../
TARGETDIR = Source/Generated/

PYTHON ?= python.exe

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/

APPNAME = SDUQTGUI

# App Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3.xml Version-$(APPNAME).xml
BUILD_NUMBER ?= 0

all: Version cleanQRC
	mkdir -p $(TARGETDIR)

Version: $(TARGETDIR)VersionNumber.h

cleanQRC:
	rm -f $(TOPDIR)Output/Debug/SDUQTGUI-Win32/GeneratedFiles/qrc_SDUQTGUI.cpp
	rm -f $(TOPDIR)Output/Release/SDUQTGUI-Win32/GeneratedFiles/qrc_SDUQTGUI.cpp

clean: cleanQRC
	rm -rf $(TARGETDIR)

FORCE:


# Generate the App's 'Version Number' header
#
$(TARGETDIR)VersionNumber.h: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl -o $(TARGETDIR)VersionNumber.h \
		$(VERSIONXMLFILES)

