#
# Do all the Code Generation required for the project
#

TOPDIR ?= ../../
TARGETDIR ?= .
HEADERTARGETDIR ?= $(TARGETDIR)/Interface/TransfluidProtocol/
CPPTARGETDIR ?= $(TARGETDIR)/Source/Generated/
# Pointed where it's needed for HJProtocolFramework and HJCANFramework by default, standalone builds can override this
# to be "normal" by appending the following to their invokation: CSTARGETDIR=./Source/Generated/
# PENDING: It would make more sense to default to the normal location, and instead make the frameworks override this.
CSTARGETDIR ?= $(TARGETDIR)/Source/Generated/TransfluidProtocol/
HTMLTARGETDIR ?= $(TARGETDIR)/Source/Generated/TransfluidProtocol/
PYTHONTARGETDIR ?= $(TARGETDIR)/Source/Generated/TransfluidProtocol/

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
PROTOCOLGENDIR = $(CODEGENDIR)ProtocolGen/
PROTOCOLGEN = $(PROTOCOLGENDIR)Source/ProtocolGen.py
PROTOCOLTEMPLATESDIR = $(TOPDIR)Platform/BaseProtocol/Templates/

PROTOCOLXMLDIR = Definitions/
PROTOCOLXMLFILE = $(PROTOCOLXMLDIR)Protocol.xml
TYPESXMLDIR = $(TOPDIR)Platform/TransfluidTypes/Definitions/
TYPESXMLFILE = $(TYPESXMLDIR)Types.xml

# Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-TransfluidProtocol.xml
BUILD_NUMBER ?= 0

PYTHON ?= python.exe

all: Cpp Csharp Python
Cpp: $(HEADERTARGETDIR)PGN.h $(HEADERTARGETDIR)Protocol.h $(CPPTARGETDIR)Protocol.cpp
Csharp: $(CSTARGETDIR)PGN.cs $(CSTARGETDIR)Protocol.cs  $(CSTARGETDIR)PDUDecoder.cs $(CSTARGETDIR)VersionNumber.cs
Python: $(PYTHONTARGETDIR)PGN.py $(PYTHONTARGETDIR)Protocol.py $(PYTHONTARGETDIR)__init__.py

$(HEADERTARGETDIR)PGN.h : $(TYPESXMLFILE) $(PROTOCOLXMLFILE) $(PROTOCOLTEMPLATESDIR)PGN.h.tmpl
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PGN.h.tmpl -o $(HEADERTARGETDIR)PGN.h -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)

$(HEADERTARGETDIR)Protocol.h : $(TYPESXMLFILE) $(PROTOCOLXMLFILE) $(PROTOCOLTEMPLATESDIR)Protocol.h.tmpl
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.h.tmpl -o $(HEADERTARGETDIR)Protocol.h -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)

$(CPPTARGETDIR)Protocol.cpp : $(TYPESXMLFILE) $(PROTOCOLXMLFILE) $(PROTOCOLTEMPLATESDIR)Protocol.cpp.tmpl
	echo "Making $@"
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.cpp.tmpl -o $(CPPTARGETDIR)Protocol.cpp -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)

$(CSTARGETDIR)PGN.cs : $(PROTOCOLTEMPLATESDIR)PGN.cs.tmpl $(TYPESXMLFILE) $(PROTOCOLXMLFILE)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PGN.cs.tmpl -o $(CSTARGETDIR)PGN.cs -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)

$(CSTARGETDIR)Protocol.cs : $(PROTOCOLTEMPLATESDIR)Protocol.cs.tmpl $(TYPESXMLFILE) $(PROTOCOLXMLFILE)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.cs.tmpl -o $(CSTARGETDIR)Protocol.cs -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)

$(CSTARGETDIR)PDUDecoder.cs : $(PROTOCOLTEMPLATESDIR)PDUDecoder.cs.tmpl $(TYPESXMLFILE) $(PROTOCOLXMLFILE)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PDUDecoder.cs.tmpl -o $@ -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)

# Generate the DLL's 'Version Number' C# source
#
$(CSTARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(CSTARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

$(PYTHONTARGETDIR):
	mkdir -p $(PYTHONTARGETDIR)

$(PYTHONTARGETDIR)__init__.py: $(PYTHONTARGETDIR)
	echo > $(PYTHONTARGETDIR)__init__.py

$(PYTHONTARGETDIR)PGN.py: $(PROTOCOLTEMPLATESDIR)PGN.py.tmpl $(TYPESXMLFILE) $(PROTOCOLXMLFILE) $(PYTHONTARGETDIR)
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PGN.py.tmpl -o $@ -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)

$(PYTHONTARGETDIR)Protocol.py: $(PROTOCOLTEMPLATESDIR)Protocol.py.tmpl $(TYPESXMLFILE) $(PROTOCOLXMLFILE) $(PYTHONTARGETDIR)
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.py.tmpl -o $@ -d $(TYPESXMLFILE) $(PROTOCOLXMLFILE)
