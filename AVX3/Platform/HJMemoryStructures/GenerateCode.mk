#
# Do all the Code Generation required for the HJMemoryStructures component.
#

TOPDIR = ../../
TARGETDIR = Source/Generated/
HEADERTARGETDIR = Interface/HJMemoryStructures/
PYTARGETDIR = $(TARGETDIR)HJMemoryStructures/

BASECODEGENDIR ?= ../../BuildTools/CodeGen/

# Memory Structure Generation
GENDIR = $(BASECODEGENDIR)MemoryStructuresGen/
GENSOURCEDIR = $(GENDIR)Source/
GENTEMPLATEDIR = Templates/
GENXMLDIR = Definitions/

# Types XML Files
HJTYPESXMLDIR = ../../Platform/HJTypes/Definitions/
TYPESXMLFILES = $(HJTYPESXMLDIR)Types.xml

PYTHON ?= python.exe

all: TARGETS
	mkdir -p $(TARGETDIR)

MICRONAMES = \
	ESCUmain \
	ESCUeth

HEADERTARGETS = $(addprefix $(HEADERTARGETDIR), $(addsuffix EnvironmentHardwareTable.h, $(MICRONAMES)))
WIN32CPPTARGETS = $(addprefix $(TARGETDIR)Win32, $(addsuffix EnvironmentHardwareTable.cpp, $(MICRONAMES)))
RACTLCPPTARGETS = $(addprefix $(TARGETDIR)RACTL, $(addsuffix EnvironmentHardwareTable.cpp, $(MICRONAMES)))
PYTARGETS = $(addprefix $(PYTARGETDIR), $(addsuffix EnvironmentHardwareTable.py, $(MICRONAMES)))

TARGETS: $(HEADERTARGETS) $(WIN32CPPTARGETS) $(RACTLCPPTARGETS) $(PYTARGETS)

$(HEADERTARGETS): $(HEADERTARGETDIR)%.h: $(GENXMLDIR)%.xml $(GENTEMPLATEDIR)MemoryStructure.h.tmpl $(GENSOURCEDIR)MemoryStructureGen.py
	echo "Making $@"
	mkdir -p $(HEADERTARGETDIR)
	$(PYTHON) $(GENSOURCEDIR)MemoryStructureGen.py -t $(GENTEMPLATEDIR)MemoryStructure.h.tmpl -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` -o $@ $(GENXMLDIR)$(basename $(notdir $<)).xml

$(WIN32CPPTARGETS): $(TARGETDIR)Win32%.cpp: $(GENXMLDIR)%.xml $(GENTEMPLATEDIR)Win32MemoryStructure.cpp.tmpl $(GENSOURCEDIR)MemoryStructureGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(GENSOURCEDIR)MemoryStructureGen.py -t $(GENTEMPLATEDIR)Win32MemoryStructure.cpp.tmpl -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` -o $@ $(GENXMLDIR)$(basename $(notdir $<)).xml

$(RACTLCPPTARGETS): $(TARGETDIR)RACTL%.cpp: $(GENXMLDIR)%.xml $(GENTEMPLATEDIR)RACTLMemoryStructure.cpp.tmpl $(GENSOURCEDIR)MemoryStructureGen.py
	echo "Making $@"
	mkdir -p $(TARGETDIR)
	$(PYTHON) $(GENSOURCEDIR)MemoryStructureGen.py -t $(GENTEMPLATEDIR)RACTLMemoryStructure.cpp.tmpl -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` -o $@ $(GENXMLDIR)$(basename $(notdir $<)).xml

$(PYTARGETS): $(PYTARGETDIR)%.py: $(GENXMLDIR)%.xml $(GENTEMPLATEDIR)MemoryStructure.py.tmpl $(GENSOURCEDIR)MemoryStructureGen.py
	echo "Making $@"
	mkdir -p $(PYTARGETDIR)
	echo > $(PYTARGETDIR)__init__.py
	echo > $(PYTARGETDIR)../__init__.py
	$(PYTHON) $(GENSOURCEDIR)MemoryStructureGen.py -t $(GENTEMPLATEDIR)MemoryStructure.py.tmpl -d `echo $(TYPESXMLFILES) | sed 's/ /,/g'` -o $@ $(GENXMLDIR)$(basename $(notdir $<)).xml

clean:
	rm -rf $(TARGETDIR)

FORCE:
