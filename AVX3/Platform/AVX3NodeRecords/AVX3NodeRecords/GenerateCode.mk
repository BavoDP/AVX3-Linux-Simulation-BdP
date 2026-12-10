#
# Do all the Code Generation required for the AVX3NodeRecords component
#

TOPDIR = ../../../
TARGETDIR = Source/Generated/
HEADERTARGETDIR = Interface/AVX3NodeRecords/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/

# Node Record Generation
NODERECORDGENDIR = $(CODEGENDIR)NodeRecordGen/
NODERECORDSOURCEDIR = $(NODERECORDGENDIR)Source/
NODERECORDTEMPLATEDIR = Templates/
NODERECORDXMLDIR = Definitions/

# Types XML Files
TYPES = \
	AVX3Types\
	HJTypes\
	NMEA0183Types\
	XCTypes\
	CorvusESSTypes\
	DanfossECSTypes\

# Create a comma separated list for supply as command line argument.
# The trick around declaring a single space as a variable is from the GNU Make manual 6.2.2 Simply Expanded Variable Assignment
# This lets us substitute the spaces in the original list with commas.
NULL :=
SPACE := $(NULL) #
COMMA := ,
TYPESXMLFILES = $(subst $(SPACE),$(COMMA),$(addprefix $(TOPDIR)Platform/, $(addsuffix /Definitions/Types.xml, $(TYPES))))

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe

# Skip CS file generation for 'all': even though this isn't really 'all' this makefile is only called directly by C++ projects
# C# projects use their own makefile where 'all' includes the C# Source generation.
all: CPP
	mkdir -p $(TARGETDIR)

NODENAMES = \
	ACUBusGuardian\
	ACUControl\
	BIUConsole\
	CCUControl\
	CIUConsole\
	DPIUExternalInterface\
	ESIUBusGuardian\
	ESIUControlInterface\
	FFCUConsole\
	HRIURemoteInterface\
	JCUControl\
	LCULocalControl\
	MBUConsole\
	NTUMonitor\
	PCUBackupControl\
	PCUPropulsionLine\
	PCXUInputOutput\
	SDUAPI\
	SDUConsole\
	SDUDisplay\
	VCUControl\
	VCUGateKeeper\
	VDRIUBusGuardian\
	VDRIUExternalInterface\
	XCIUBusGuardian\
	XCIUControlInterface\
	XIUBusGuardian\
	XIUExternalInterface\
	xJUConsole\

HEADERRECORDTARGETS = $(addprefix $(HEADERTARGETDIR), $(addsuffix NodeRecord.h, $(NODENAMES)))
CPPRECORDTARGETS = $(addprefix $(TARGETDIR), $(addsuffix NodeRecord.cpp, $(NODENAMES)))
CSRECORDTARGETS = $(addprefix $(TARGETDIR), $(addsuffix NodeRecord.cs, $(NODENAMES)))

CPP: $(HEADERRECORDTARGETS) $(CPPRECORDTARGETS)
CS: $(HEADERRECORDTARGETS) $(CSRECORDTARGETS)

$(HEADERRECORDTARGETS): $(HEADERTARGETDIR)%.h:  $(NODERECORDTEMPLATEDIR)NodeRecord.h.tmpl $(NODERECORDXMLDIR)%.xml $(NODERECORDSOURCEDIR)NodeRecordGen.py
	echo "Making $@"
	mkdir -p $(HEADERTARGETDIR)
	$(PYTHON)  $(NODERECORDSOURCEDIR)NodeRecordGen.py -t $(NODERECORDTEMPLATEDIR)NodeRecord.h.tmpl -d $(TYPESXMLFILES) -o $@ $(NODERECORDXMLDIR)$(basename $(notdir $@)).xml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(CPPRECORDTARGETS): $(TARGETDIR)%.cpp: $(NODERECORDTEMPLATEDIR)NodeRecord.cpp.tmpl $(NODERECORDXMLDIR)%.xml $(NODERECORDSOURCEDIR)NodeRecordGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON)  $(NODERECORDSOURCEDIR)NodeRecordGen.py -t $(NODERECORDTEMPLATEDIR)NodeRecord.cpp.tmpl -d $(TYPESXMLFILES) -o $@ $(NODERECORDXMLDIR)$(basename $(notdir $@)).xml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(CSRECORDTARGETS): $(TARGETDIR)%.cs: $(NODERECORDTEMPLATEDIR)NodeRecord.cs.tmpl $(NODERECORDXMLDIR)%.xml $(NODERECORDSOURCEDIR)NodeRecordGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON)  $(NODERECORDSOURCEDIR)NodeRecordGen.py -t $(NODERECORDTEMPLATEDIR)NodeRecord.cs.tmpl -d $(TYPESXMLFILES) -o $@ $(NODERECORDXMLDIR)$(basename $(notdir $@)).xml
	$(PYTHON) $(GENRESTYLER) $@ $@

clean:
	rm -rf $(TARGETDIR)

FORCE:
