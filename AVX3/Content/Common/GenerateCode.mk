#
# Do all the Common Code Generation required for AVX3
#

TOPDIR = ../../
SOURCEDIR = Source/
CPPTARGETDIR = Source/Generated/
HTARGETDIR = Interface/

PYTHON ?= python.exe
DOXYGEN ?= doxygen.exe

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

# FSM (Finite State Machine)
FSMGENDIR = $(CODEGENDIR)FSMGen/
FSMGENSOURCEDIR = $(FSMGENDIR)Source/
FSMTEMPLATEDIR = $(FSMGENDIR)Templates/

# NOTIFICATION (Notification Database)
NOTIFICATIONGENDIR = $(CODEGENDIR)NotificationDatabaseGen/
NOTIFICATIONGENSOURCEDIR = $(NOTIFICATIONGENDIR)Source/
NOTIFICATIONTEMPLATEDIR = Templates/
NOTIFICATIONXMLFILE = $(TOPDIR)Platform/AVX3NotificationDefinitions/NotificationDatabase.xml

# Types XML Files
AVX3TYPESXMLDIR = $(TOPDIR)Platform/AVX3Types/Definitions/
AVX3TYPESXMLFILE = $(AVX3TYPESXMLDIR)Types.xml

# 'Common' Node App Version
# Used for the default Package Record to allow default packages to be specified
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = ../Version-AVX3.xml
BUILD_NUMBER ?= 0


all: FSM NOTIFICATION Version

FSM: $(HTARGETDIR)BaseOperatingConditionSTM.h  $(CPPTARGETDIR)BaseOperatingConditionSTM.cpp $(HTARGETDIR)BaseLeadershipSTM.h  $(CPPTARGETDIR)BaseLeadershipSTM.cpp $(HTARGETDIR)BaseGearboxDemandSTM.h $(CPPTARGETDIR)BaseGearboxDemandSTM.cpp  $(HTARGETDIR)BaseAutomaticGearboxDemandSTM.h $(CPPTARGETDIR)BaseAutomaticGearboxDemandSTM.cpp

NOTIFICATION: $(CPPTARGETDIR)NotificationDatabase.cpp $(CPPTARGETDIR)SounderNotificationDatabase.cpp $(CPPTARGETDIR)SummaryNotificationDatabase.cpp

Version: $(CPPTARGETDIR)CommonVersionNumber.h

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


$(CPPTARGETDIR)BaseOperatingConditionSTM.cpp: $(FSMTEMPLATEDIR)FlatFSM.cpp.tmpl $(SOURCEDIR)OperatingConditionSTM.mdxml $(FSMGENSOURCEDIR)FSMGen.py
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(FSMGENSOURCEDIR)FSMGen.py -m OperatingConditionSTM \
		-Dpower_2_states=1 \
		-Dadditional_includes=HJNetworkComms/NetworkService.h,FaultMonitor.h,LeadershipManager.h,MembershipManager.h,HJHAL/HAL.h,HJTypes/Types.h,Node.h \
		-Dadditional_namespaces=HamJet::Comms::Network,HamJet::Drivers \
		-o $@ -t $< \
		$(SOURCEDIR)OperatingConditionSTM.mdxml
	$(PYTHON) $(GENRESTYLER) $@ $@

$(CPPTARGETDIR)NotificationDatabase.cpp: $(NOTIFICATIONTEMPLATEDIR)NotificationDatabase.cpp.tmpl $(NOTIFICATIONXMLFILE) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py -o $@ -t $< -d $(AVX3TYPESXMLFILE) $(NOTIFICATIONXMLFILE)
	$(PYTHON) $(GENRESTYLER) $@ $@

$(CPPTARGETDIR)SounderNotificationDatabase.cpp: $(NOTIFICATIONTEMPLATEDIR)SounderNotificationDatabase.cpp.tmpl $(NOTIFICATIONXMLFILE) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py -o $@ -t $< -d $(AVX3TYPESXMLFILE) $(NOTIFICATIONXMLFILE)
	$(PYTHON) $(GENRESTYLER) $@ $@

$(CPPTARGETDIR)SummaryNotificationDatabase.cpp: $(NOTIFICATIONTEMPLATEDIR)SummaryNotificationDatabase.cpp.tmpl $(NOTIFICATIONXMLFILE) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(NOTIFICATIONGENSOURCEDIR)NotificationDatabaseGen.py -o $@ -t $< -d $(AVX3TYPESXMLFILE) $(NOTIFICATIONXMLFILE)
	$(PYTHON) $(GENRESTYLER) $@ $@

# Generate the Common 'Version Number' header
# Used for the default Package Record to allow default packages to be specified
$(CPPTARGETDIR)CommonVersionNumber.h: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.h.tmpl -o $(CPPTARGETDIR)CommonVersionNumber.h \
		$(VERSIONXMLFILES)


clean:
	rm -rf $(CPPTARGETDIR)
	rm -rf $(HTARGETDIR)

FORCE:
