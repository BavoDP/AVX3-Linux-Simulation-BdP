#
# Do all the Common "Propulsion Control" Code Generation required for the project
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


FSM: $(HTARGETDIR)BaseMeasureEndStopsSTM.h $(CPPTARGETDIR)BaseMeasureEndStopsSTM.cpp \
	 $(HTARGETDIR)BaseMeasureIDeadbandSTM.h $(CPPTARGETDIR)BaseMeasureIDeadbandSTM.cpp \
	 $(HTARGETDIR)BasePropulsionLineModeSTM.h $(CPPTARGETDIR)BasePropulsionLineModeSTM.cpp \
	 $(HTARGETDIR)BaseGearboxSTM.h $(CPPTARGETDIR)BaseGearboxSTM.cpp \
	 $(HTARGETDIR)BaseParallelHybridPowerModeSTM.h $(CPPTARGETDIR)BaseParallelHybridPowerModeSTM.cpp \
	 $(HTARGETDIR)BaseExternalHybridPowerModeSTM.h $(CPPTARGETDIR)BaseExternalHybridPowerModeSTM.cpp \
	 $(HTARGETDIR)BaseShaftBrakeSTM.h $(CPPTARGETDIR)BaseShaftBrakeSTM.cpp \
	 $(HTARGETDIR)BaseFFSInterfaceSTM.h $(CPPTARGETDIR)BaseFFSInterfaceSTM.cpp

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

# This one needs some additional #includes...
$(CPPTARGETDIR)BaseFFSInterfaceSTM.cpp: $(FSMTEMPLATEDIR)FlatFSM.cpp.tmpl $(SOURCEDIR)FFSInterfaceSTM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m FFSInterfaceSTM \
		-Dpower_2_states=1 \
		-Dadditional_includes=PropulsionOutputController.h,GearboxManager.h,FFSController.h \
		-o $@ -t $< \
		$(SOURCEDIR)FFSInterfaceSTM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@
