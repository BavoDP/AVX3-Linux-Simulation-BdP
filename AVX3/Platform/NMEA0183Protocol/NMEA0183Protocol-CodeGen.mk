#
# Do all the Code Generation required for the project
#

TOPDIR ?= ../../
TARGETDIR ?= .
HEADERTARGETDIR ?= $(TARGETDIR)/Interface/NMEA0183Protocol/
CPPTARGETDIR ?= $(TARGETDIR)/Source/Generated/
CSTARGETDIR ?= $(TARGETDIR)/Source/Generated/NMEA0183Protocol/
PYTHONTARGETDIR ?= $(TARGETDIR)/Source/Generated/NMEA0183Protocol/

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
PROTOCOLGENDIR = $(CODEGENDIR)ProtocolGen/
PROTOCOLGEN = $(PROTOCOLGENDIR)Source/ProtocolGen.py
PROTOCOLTEMPLATESDIR = ./Templates/

PROTOCOLXMLDIR = Definitions/
PROTOCOLXMLFILE = $(PROTOCOLXMLDIR)Protocol.xml
HJDICTIONARYXMLDIR = $(TOPDIR)Platform/HJTypes/Definitions/
NMEA0183DICTIONARYXMLDIR = $(TOPDIR)Platform/NMEA0183Types/Definitions/
TYPESXMLFILES = $(HJDICTIONARYXMLDIR)Types.xml $(NMEA0183DICTIONARYXMLDIR)Types.xml

PYTHON ?= python.exe

#all: Cpp
all: CppEncodingOnly csharpIDOnly
CppEncodingOnly: $(HEADERTARGETDIR)SentenceID.h $(HEADERTARGETDIR)Protocol.h $(CPPTARGETDIR)Protocol.cpp
csharpIDOnly: $(CSTARGETDIR)SentenceID.cs
Cpp: $(HEADERTARGETDIR)SentenceID.h $(HEADERTARGETDIR)Protocol.h $(CPPTARGETDIR)Protocol.cpp
Csharp: $(CSTARGETDIR)PGN.cs $(CSTARGETDIR)Protocol.cs  $(CSTARGETDIR)PDUDecoder.cs
Python: $(PYTHONTARGETDIR)PGN.py $(PYTHONTARGETDIR)Protocol.py $(PYTHONTARGETDIR)__init__.py

$(HEADERTARGETDIR)SentenceID.h : $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PROTOCOLTEMPLATESDIR)SentenceID.h.tmpl
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)SentenceID.h.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(HEADERTARGETDIR)Protocol.h : $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PROTOCOLTEMPLATESDIR)Protocol.h.tmpl
	echo "Making $@"
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.h.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(CPPTARGETDIR)Protocol.cpp : $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PROTOCOLTEMPLATESDIR)Protocol.cpp.tmpl
	echo "Making $@"
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.cpp.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

$(CSTARGETDIR)SentenceID.cs : $(PROTOCOLTEMPLATESDIR)SentenceID.cs.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES)
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)SentenceID.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

#$(CSTARGETDIR)Protocol.cs : $(PROTOCOLTEMPLATESDIR)Protocol.cs.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES)
#	echo "Making $@"
#	mkdir -p $(CSTARGETDIR)
#	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

#$(CSTARGETDIR)PDUDecoder.cs : $(PROTOCOLTEMPLATESDIR)PDUDecoder.cs.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES)
#	echo "Making $@"
#	mkdir -p $(CSTARGETDIR)
#	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)PDUDecoder.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

#$(PYTHONTARGETDIR):
#	mkdir -p $(PYTHONTARGETDIR)

#$(PYTHONTARGETDIR)__init__.py: $(PYTHONTARGETDIR)
#	echo > $(PYTHONTARGETDIR)__init__.py

#$(PYTHONTARGETDIR)SentenceID.py: $(PROTOCOLTEMPLATESDIR)SentenceID.py.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PYTHONTARGETDIR)
#	echo "Making $@"
#	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)SentenceID.py.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)

#$(PYTHONTARGETDIR)Protocol.py: $(PROTOCOLTEMPLATESDIR)Protocol.py.tmpl $(PROTOCOLXMLFILE) $(TYPESXMLFILES) $(PYTHONTARGETDIR)
#	echo "Making $@"
#	$(PYTHON) $(PROTOCOLGEN) -t $(PROTOCOLTEMPLATESDIR)Protocol.py.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $(PROTOCOLXMLFILE)