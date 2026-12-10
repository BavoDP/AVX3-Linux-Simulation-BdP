#
# Do all the Code Generation required for the project
#

TOPDIR ?= ../../
TARGETDIR ?= .
HEADERTARGETDIR ?= $(TARGETDIR)/Interface/DanfossECSTypes/
CPPTARGETDIR ?= $(TARGETDIR)/Source/Generated/
CSTARGETDIR ?= $(TARGETDIR)/Source/Generated/
PYTHONTARGETDIR ?= $(TARGETDIR)/Source/Generated/DanfossECSTypes/

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
TYPEGENDIR = $(CODEGENDIR)TypesGen/
TYPEGEN = $(TYPEGENDIR)Source/TypesGen.py
TEMPLATESDIR = $(TYPEGENDIR)Templates/
TYPESSCHEMA = $(TYPEGENDIR)/Schema/Types.xsd

HJDICTIONARYXMLDIR = $(TOPDIR)Platform/HJTypes/Definitions/

TYPESXMLDIR = Definitions/
DEPS = $(TYPESXMLDIR)Types.xml

EXTRATYPESXMLFILES = $(HJDICTIONARYXMLDIR)Types.xml

# Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-DanfossECSTypes.xml
BUILD_NUMBER ?= 0

PYTHON ?= python.exe

all: Cpp Csharp Python
Cpp : $(HEADERTARGETDIR)Types.h $(CPPTARGETDIR)Types.cpp
Csharp : $(HEADERTARGETDIR)Types.cs $(CSTARGETDIR)VersionNumber.cs
Python : $(PYTHONTARGETDIR)Types.py

$(HEADERTARGETDIR)Types.h : $(DEPS) $(TEMPLATESDIR)Types.h.tmpl $(EXTRATYPESXMLFILES)
	echo "Making $@"
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.h.tmpl -o $(HEADERTARGETDIR)Types.h -s $(TYPESSCHEMA) -d `echo $(EXTRATYPESXMLFILES) | sed 's/ /,/g'` $(DEPS)

$(CPPTARGETDIR)Types.cpp : $(DEPS) $(TEMPLATESDIR)Types.cpp.tmpl $(EXTRATYPESXMLFILES)
	echo "Making $@"
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.cpp.tmpl -o $(CPPTARGETDIR)Types.cpp -s $(TYPESSCHEMA) -d `echo $(EXTRATYPESXMLFILES) | sed 's/ /,/g'` $(DEPS)

$(HEADERTARGETDIR)Types.cs: $(DEPS) $(TEMPLATESDIR)Types.cs.tmpl $(EXTRATYPESXMLFILES)
	echo "Making $@"
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.cs.tmpl -o $(HEADERTARGETDIR)Types.cs -s $(TYPESSCHEMA) -d `echo $(EXTRATYPESXMLFILES) | sed 's/ /,/g'` $(DEPS)

$(PYTHONTARGETDIR)Types.py: $(TEMPLATESDIR)Types.py.tmpl $(DEPS) $(EXTRATYPESXMLFILES)
	echo "Making $@"
	mkdir -p $(PYTHONTARGETDIR)
	echo > $(PYTHONTARGETDIR)__init__.py
	echo > $(PYTHONTARGETDIR)../__init__.py
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.py.tmpl -o $@ -s $(TYPESSCHEMA)  -d `echo $(EXTRATYPESXMLFILES) | sed 's/ /,/g'` $(DEPS)

# Generate the DLL's 'Version Number' Source File
#
$(CSTARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(CSTARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

# clean:
# 	rm -rf $(TARGETDIR)


