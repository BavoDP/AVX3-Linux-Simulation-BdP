# Build the python distribution for the HamJet.Protocol framework
#

TOPDIR = ../../../
PLATFORMDIR ?= $(TOPDIR)Platform
CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
PYTHON ?= python.exe

GENERATEDDIR = Source/Generated/
DISTRIBUTIONDIR = $(TOPDIR)/Output/HamJet/

BASEPROTOCOLDIR = $(PLATFORMDIR)/BaseProtocol/Interface/HamJet
UTILSDIR = $(PLATFORMDIR)/HamJet

PROTOCOLS = AVX3Protocol IPCProtocol XCProtocol NMEA2000Protocol ISO11783Protocol HJProtocol
TYPES = AVX3Types IPCTypes XCTypes NMEA2000Types ISO11783Types HJTypes NMEA0183Types

# Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-HJProtocolFramework.xml Version-HamJet.Protocol.xml
BUILD_NUMBER ?= 0

all: $(PROTOCOLS) $(TYPES) BaseProtocol Utils $(GENERATEDDIR)VersionNumber.py
	mkdir -p $(GENERATEDDIR)

%Protocol:
	@echo "Packaging the Python Distribution for $@"
	@mkdir -p $(DISTRIBUTIONDIR)$@
	@cp -r $(GENERATEDDIR)/$@/*py $(DISTRIBUTIONDIR)/$@
	@if [ -d $(PLATFORMDIR)/$@/Interface/$@/Interoperability/Python/HamJet/$@/ ]; then \
		cp -r $(PLATFORMDIR)/$@/Interface/$@/Interoperability/Python/HamJet/$@/*py $(DISTRIBUTIONDIR)/$@; \
	fi

%Types:
	@echo "Packaging the Python Distribution for $@"
	@mkdir -p $(DISTRIBUTIONDIR)$@
	@cp -r $(GENERATEDDIR)/$@/*py $(DISTRIBUTIONDIR)/$@

BaseProtocol:
	@echo "Packaging the Python Distribution for BaseProtocol"
	@mkdir -p $(DISTRIBUTIONDIR)
	@cp -r $(BASEPROTOCOLDIR)/* $(DISTRIBUTIONDIR)

Utils:
	@echo "Packaging the Python Utils"
	@mkdir -p $(DISTRIBUTIONDIR)
	@cp -r $(UTILSDIR)/* $(DISTRIBUTIONDIR)

$(GENERATEDDIR)VersionNumber.py: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.py.tmpl
	echo "Making $@"
	echo > $(GENERATEDDIR)__init__.py
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.py.tmpl -o $(GENERATEDDIR)VersionNumber.py \
		$(VERSIONXMLFILES)
	cp -r $(GENERATEDDIR)VersionNumber.py $(DISTRIBUTIONDIR)

clean:
	rm -rf $(GENERATEDDIR)

FORCE:
