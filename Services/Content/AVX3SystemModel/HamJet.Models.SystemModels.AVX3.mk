#
# Do all the Code Generation required for the AVX3SystemModel component group
#

TOPDIR = ../../
TARGETDIR = Source/Generated/

DIAGNOSTICSTARGETDIR = Source/DataItems/Diagnostics/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-HamJet.Models.SystemModels.AVX3.xml
BUILD_NUMBER ?= 0

AVX3TYPESXMLDIR = $(TOPDIR)Platform/AVX3Types/Definitions/
HJTYPESXMLDIR = $(TOPDIR)Platform/HJTypes/Definitions/
DANFOSSECSTYPESXMLDIR = $(TOPDIR)Platform/DanfossECSTypes/Definitions/
CORVUSESSTYPESXMLDIR = $(TOPDIR)Platform/CorvusESSTypes/Definitions/
XCTYPESXMLDIR = $(TOPDIR)Platform/XCTypes/Definitions/
DIAGNOSTICSXMLDIR = $(TOPDIR)Platform/AVX3DiagnosticsDefinition/

TYPESXMLFILES = $(AVX3TYPESXMLDIR)Types.xml $(HJTYPESXMLDIR)Types.xml $(XCTYPESXMLDIR)Types.xml

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
DIAGNOSTICSGENDIR = $(CODEGENDIR)DiagnosticsGen/
DIAGNOSTICSGEN = $(DIAGNOSTICSGENDIR)Source/DiagnosticsGen.py
DIAGNOSTICSTEMPLATESDIR = Templates/

NODES = \
	ACUBusGuardian ACUControl\
	BIUConsole\
	BTCUControl\
	CCUControl\
	CIUConsole\
	DPIUExternalInterface\
	ESIUBusGuardian ESIUControlInterface\
	FFCUConsole\
	HRIURemoteInterface\
	HRJUConsole\
	JCUControl\
	LCULocalControl\
	MBUConsole\
	NTUMonitor\
	PCUBackupControl PCUPropulsionLine\
	PCXUInputOutput\
	SDUDisplay SDUConsole SDUAPI\
	VCUControl VCUGateKeeper\
	VDRIUBusGuardian VDRIUExternalInterface\
	XCIUBusGuardian XCIUControlInterface\
	XIUBusGuardian XIUExternalInterface\
	xJUConsole

DIAGNOSTICSFILES = $(addprefix $(DIAGNOSTICSTARGETDIR),$(addsuffix Diagnostics.cs,$(NODES)))

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe

all: $(TARGETDIR)VersionNumber.cs $(DIAGNOSTICSFILES)
	mkdir -p $(TARGETDIR)

# Canned recipe for generating diagnostics
define generate-diagnostics =
echo "Making $@"
mkdir -p $(DIAGNOSTICSTARGETDIR)
$(PYTHON) $(DIAGNOSTICSGEN) -t $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl -o $@ -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` $1
endef

# General recipe for diagnostics for nodes that do not have an additional diagnostics definition
# file named after the hardware as well as a definition file named after the node
$(DIAGNOSTICSTARGETDIR)%Diagnostics.cs: $(DIAGNOSTICSXMLDIR)%Diagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml )
	$(call generate-diagnostics,$(DEFINITIONS) )

# Specialist recipes for diagnostics for nodes that have an additional diagnostics definition
# file named after the hardware as well as a definition file named after the node
$(DIAGNOSTICSTARGETDIR)ACUControlDiagnostics.cs: $(DIAGNOSTICSXMLDIR)ACUControlDiagnostics.xml $(DIAGNOSTICSXMLDIR)ACUacDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)ACUacDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)ACUBusGuardianDiagnostics.cs: $(DIAGNOSTICSXMLDIR)ACUBusGuardianDiagnostics.xml $(DIAGNOSTICSXMLDIR)ACUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)ACUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)BTCUControlDiagnostics.cs: $(DIAGNOSTICSXMLDIR)BTCUControlDiagnostics.xml $(DIAGNOSTICSXMLDIR)JCUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)JCUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)JCUControlDiagnostics.cs: $(DIAGNOSTICSXMLDIR)JCUControlDiagnostics.xml $(DIAGNOSTICSXMLDIR)JCUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)JCUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)DPIUExternalInterfaceDiagnostics.cs: $(DIAGNOSTICSXMLDIR)DPIUExternalInterfaceDiagnostics.xml $(DIAGNOSTICSXMLDIR)GPIUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)GPIUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)ESIUControlInterfaceDiagnostics.cs: $(DIAGNOSTICSXMLDIR)ESIUControlInterfaceDiagnostics.xml $(DIAGNOSTICSXMLDIR)EIUethDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)EIUethDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)ESIUBusGuardianDiagnostics.cs: $(DIAGNOSTICSXMLDIR)ESIUBusGuardianDiagnostics.xml $(DIAGNOSTICSXMLDIR)EIUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)EIUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)PCXUInputOutputDiagnostics.cs: $(DIAGNOSTICSXMLDIR)PCXUInputOutputDiagnostics.xml $(DIAGNOSTICSXMLDIR)GPIUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)GPIUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)XCIUControlInterfaceDiagnostics.cs: $(DIAGNOSTICSXMLDIR)XCIUControlInterfaceDiagnostics.xml $(DIAGNOSTICSXMLDIR)ACUacDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)EIUethDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)XCIUBusGuardianDiagnostics.cs: $(DIAGNOSTICSXMLDIR)XCIUBusGuardianDiagnostics.xml $(DIAGNOSTICSXMLDIR)ACUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)EIUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)VDRIUExternalInterfaceDiagnostics.cs: $(DIAGNOSTICSXMLDIR)VDRIUExternalInterfaceDiagnostics.xml $(DIAGNOSTICSXMLDIR)ACUacDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)ACUacDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

$(DIAGNOSTICSTARGETDIR)VDRIUBusGuardianDiagnostics.cs: $(DIAGNOSTICSXMLDIR)VDRIUBusGuardianDiagnostics.xml $(DIAGNOSTICSXMLDIR)ACUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml $(TYPESXMLS) $(DIAGNOSTICSTEMPLATESDIR)Diagnostics.cs.tmpl
	echo "Making $@"
	mkdir -p $(DIAGNOSTICSTARGETDIR)
	$(eval DEFINITIONS=$< $(DIAGNOSTICSXMLDIR)ACUmainDiagnostics.xml $(DIAGNOSTICSXMLDIR)CommonDiagnostics.xml $(DIAGNOSTICSXMLDIR)SourceDiagnostics.xml)
	$(call generate-diagnostics,$(DEFINITIONS) )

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

