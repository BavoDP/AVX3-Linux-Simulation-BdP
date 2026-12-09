#
# Do all the Common "Jet Control" Code Generation required for the project
#

TOPDIR = ../../
COMMONDIR = ../Common/
SOURCEDIR = Source/
CPPTARGETDIR = Source/Generated/
HTARGETDIR = Interface/Generated/

PYTHON ?= python.exe
DOXYGEN ?= doxygen.exe

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

# FSM (Finite State Machine)
FSMGENDIR = $(CODEGENDIR)FSMGen/
FSMGENSOURCEDIR = $(FSMGENDIR)Source/
FSMTEMPLATEDIR = $(FSMGENDIR)Templates/

all: FSM

clean:
	rm -rf $(CPPTARGETDIR)
	rm -rf $(HTARGETDIR)

FORCE:


FSM: $(HTARGETDIR)BaseJetAxisSupervisorSTM.h $(CPPTARGETDIR)BaseJetAxisSupervisorSTM.cpp \
	 $(HTARGETDIR)BaseFindMovementSTM.h $(CPPTARGETDIR)BaseFindMovementSTM.cpp \
	 $(HTARGETDIR)BaseFindEndStopSTM.h $(CPPTARGETDIR)BaseFindEndStopSTM.cpp \
	 $(HTARGETDIR)BaseCaptureEndStopSTM.h $(CPPTARGETDIR)BaseCaptureEndStopSTM.cpp \
	 $(HTARGETDIR)BaseGoToPositionSTM.h $(CPPTARGETDIR)BaseGoToPositionSTM.cpp

$(HTARGETDIR)Base%STM.h: $(FSMTEMPLATEDIR)FlatFSM.h.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(HTARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		 -Dpower_2_states=1 \
		 -o $@ -t $< \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(CPPTARGETDIR)Base%STM.cpp: $(FSMTEMPLATEDIR)FlatFSM.cpp.tmpl $(SOURCEDIR)%STM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m $*STM \
		-Dpower_2_states=1 \
		-o $@ -t $< \
		$(SOURCEDIR)$*STM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@
