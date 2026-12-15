#
# Do all the Code Generation required for the project
#

TOPDIR ?= ../../
TARGETDIR ?= .
HEADERTARGETDIR ?= $(TARGETDIR)/Interface/AVX3Protocol/
CPPTARGETDIR ?= $(TARGETDIR)/Source/Generated/
# Pointed where it's needed for HJProtocolFramework and HJCANFramework by default, standalone builds can override this
# to be "normal" by appending the following to their invocation: CSTARGETDIR=./Source/Generated/
# PENDING: It would make more sense to default to the normal location, and instead make the frameworks override this.
CSTARGETDIR ?= $(TARGETDIR)/Source/Generated/AVX3Protocol/
PYTHONTARGETDIR ?= $(TARGETDIR)/Source/Generated/AVX3Protocol/

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
PROTOCOLGENDIR = $(CODEGENDIR)ProtocolGen/
PROTOCOLGEN = $(PROTOCOLGENDIR)Source/ProtocolGen.py
PROTOCOLTEMPLATESDIR = $(TOPDIR)Platform/BaseProtocol/Templates/

PROTOCOLXMLDIR = Definitions/
PROTOCOLXMLFILE = $(PROTOCOLXMLDIR)Protocol.xml
DICTIONARYXMLDIR = $(TOPDIR)Platform/AVX3Types/Definitions/
HJDICTIONARYXMLDIR = $(TOPDIR)Platform/HJTypes/Definitions/
XCDICTIONARYXMLDIR = $(TOPDIR)Platform/XCTypes/Definitions/
NMEA0183DICTIONARYXMLDIR = $(TOPDIR)Platform/NMEA0183Types/Definitions/
TYPESXMLFILES = $(DICTIONARYXMLDIR)Types.xml $(HJDICTIONARYXMLDIR)Types.xml $(XCDICTIONARYXMLDIR)Types.xml $(NMEA0183DICTIONARYXMLDIR)Types.xml

# Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-AVX3Protocol.xml
BUILD_NUMBER ?= 0

PYTHON ?= python.exe

all: Cpp Csharp Python
Cpp: $(HEADERTARGETDIR)PGN.h $(HEADERTARGETDIR)Protocol.h $(CPPTARGETDIR)Protocol.cpp
Csharp: $(CSTARGETDIR)PGN.cs $(CSTARGETDIR)Protocol.cs $(CSTARGETDIR)PDUDecoder.cs $(CSTARGETDIR)CANMessageDecoder.cs $(CSTARGETDIR)VersionNumber.cs
Python: $(PYTHONTARGETDIR)PGN.py $(PYTHONTARGETDIR)Protocol.py $(PYTHONTARGETDIR)__init__.py

$(HEADERTARGETDIR)PGN.h : $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PROTOCOLTEMPLATESDIR)PGN.h.tmpl
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PGN.h.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(HEADERTARGETDIR)Protocol.h : $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PROTOCOLTEMPLATESDIR)Protocol.h.tmpl
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.h.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(CPPTARGETDIR)Protocol.cpp : $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PROTOCOLTEMPLATESDIR)Protocol.cpp.tmpl
	echo "Making $@"
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.cpp.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(CSTARGETDIR)PGN.cs : $(PROTOCOLTEMPLATESDIR)PGN.cs.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PGN.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(CSTARGETDIR)Protocol.cs : $(PROTOCOLTEMPLATESDIR)Protocol.cs.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(CSTARGETDIR)PDUDecoder.cs : $(PROTOCOLTEMPLATESDIR)PDUDecoder.cs.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PDUDecoder.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(CSTARGETDIR)CANMessageDecoder.cs : $(PROTOCOLTEMPLATESDIR)CANMessageDecoder.cs.tmpl $(TYPESXMLFILE) $(PROTOCOLXMLFILE)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)CANMessageDecoder.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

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

$(PYTHONTARGETDIR)PGN.py: $(PROTOCOLTEMPLATESDIR)PGN.py.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PYTHONTARGETDIR)
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PGN.py.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(PYTHONTARGETDIR)Protocol.py: $(PROTOCOLTEMPLATESDIR)Protocol.py.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PYTHONTARGETDIR)
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.py.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)