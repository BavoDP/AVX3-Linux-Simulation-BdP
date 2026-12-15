###########
#
# Makefile for ISO 11783-5 (Address Claim) State Machine
#
# @file   StateMachine.mk
# @date   22/04/2015
#

# Working directory paths
TOPDIR = ../../
CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
FSMGENDIR = $(CODEGENDIR)FSMGen/
FSMGENSOURCEDIR = $(FSMGENDIR)Source/
FSMTEMPLATEDIR = $(FSMGENDIR)Templates/
SOURCEDIR = Source/
INTERFACEDIR = Interface/ISO11783Comms/

# Where to put the common generated files
PUBLICINTERFACE = Interface/ISO11783Comms/
GENERATEDCONTENTS = Source/Generated/

# Re-indents generated code
GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

# So that the nightly build can set python25
PYTHON ?= python.exe

all: $(PUBLICINTERFACE)BaseAddressClaimSTM.h $(GENERATEDCONTENTS)BaseAddressClaimSTM.cpp \
     $(PUBLICINTERFACE)BaseConnectedModeReceiverSTM.h $(GENERATEDCONTENTS)BaseConnectedModeReceiverSTM.cpp \
     $(PUBLICINTERFACE)BaseConnectedModeOriginatorSTM.h $(GENERATEDCONTENTS)BaseConnectedModeOriginatorSTM.cpp

$(PUBLICINTERFACE)Base%STM.h: $(FSMTEMPLATEDIR)FlatFSM.h.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		-o $@ -t $< \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(GENERATEDCONTENTS)Base%STM.cpp: $(FSMTEMPLATEDIR)FlatFSM.cpp.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(GENERATEDCONTENTS)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		-o $@ -t $< \
		-D include_name=ISO11783Comms/Base$*STM.h \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

# Clean and rebuild
rebuild: clean all

# Clean all generated files
clean:
