#
# Do all the Code Generation required for the project
#

TOPDIR = ../../
SOURCEDIR = Source/
COMMONSOURCEDIR = ../Common/Source/
TARGETDIR = Source/Generated/

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
TRIGGERGENDIR = $(CODEGENDIR)AttributeBasedCodeGen/
TRIGGERGENSOURCEDIR = $(TRIGGERGENDIR)Source/
TRIGGERGENTEMPLATEDIR = $(TRIGGERGENDIR)Templates/

FSMGENDIR = $(CODEGENDIR)FSMGen/
FSMGENSOURCEDIR = $(FSMGENDIR)Source/
FSMTEMPLATEDIR = $(FSMGENDIR)Templates/

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python.exe

all: timestamp.ts $(TARGETDIR)BaseNodeDataRetrievalSTM.h $(TARGETDIR)BaseNodeDataRetrievalSTM.cpp $(TARGETDIR)BaseIndividualNodeDataRetrievalSTM.h $(TARGETDIR)BaseIndividualNodeDataRetrievalSTM.cpp

# Provide a do-nothing o/p file that we can use in the RACW 'Combining' project...
timestamp.ts:
	mkdir -p $(TARGETDIR)
	touch ./$(TARGETDIR)timestamp.ts

$(TARGETDIR)Base%STM.h: $(FSMTEMPLATEDIR)FlatFSM.h.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		 -Dpower_2_states=1 \
		 -o $@ -t $< \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(TARGETDIR)Base%STM.cpp: $(FSMTEMPLATEDIR)FlatFSM.cpp.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		-Dpower_2_states=1 \
		-o $@ -t $< \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

clean:
	rm -rf $(TARGETDIR)

FORCE:
