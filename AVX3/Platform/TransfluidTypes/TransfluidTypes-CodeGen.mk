#
# Do all the Code Generation required for the project
#

TOPDIR ?= ../../
TARGETDIR ?= .
HEADERTARGETDIR ?= $(TARGETDIR)/Interface/TransfluidTypes/
CPPTARGETDIR ?= $(TARGETDIR)/Source/Generated/
CSTARGETDIR ?= $(TARGETDIR)/Source/Generated/
PYTHONTARGETDIR ?= $(TARGETDIR)/Source/Generated/TransfluidTypes/

CODEGENDIR = $(TOPDIR)BuildTools/CodeGen/
TYPEGENDIR = $(CODEGENDIR)TypesGen/
TYPEGEN = $(TYPEGENDIR)Source/TypesGen.py
TEMPLATESDIR = $(TYPEGENDIR)Templates/
TYPESSCHEMA = $(TYPEGENDIR)/Schema/Types.xsd

TYPESXMLDIR = Definitions/
DEPS = $(TYPESXMLDIR)Types.xml

# Version
VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-TransfluidTypes.xml
BUILD_NUMBER ?= 0

PYTHON ?= python.exe

all: Cpp Csharp Python
Cpp : $(HEADERTARGETDIR)Types.h $(CPPTARGETDIR)Types.cpp
Csharp : $(HEADERTARGETDIR)Types.cs $(CSTARGETDIR)VersionNumber.cs
Python : $(PYTHONTARGETDIR)Types.py

$(HEADERTARGETDIR)Types.h : $(DEPS) $(TEMPLATESDIR)Types.h.tmpl
	echo "Making $@"
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.h.tmpl -o $(HEADERTARGETDIR)Types.h -s $(TYPESSCHEMA) $(DEPS)

$(CPPTARGETDIR)Types.cpp : $(DEPS) $(TEMPLATESDIR)Types.cpp.tmpl
	echo "Making $@"
	mkdir -p $(CPPTARGETDIR)
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.cpp.tmpl -o $(CPPTARGETDIR)Types.cpp -s $(TYPESSCHEMA) $(DEPS)

$(HEADERTARGETDIR)Types.cs : $(DEPS) $(TEMPLATESDIR)Types.cs.tmpl
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.cs.tmpl -o $(HEADERTARGETDIR)Types.cs -s $(TYPESSCHEMA) $(DEPS)

$(PYTHONTARGETDIR)Types.py: $(TEMPLATESDIR)Types.py.tmpl $(DEPS)
	echo "Making $@"
	mkdir -p $(PYTHONTARGETDIR)
	echo > $(PYTHONTARGETDIR)__init__.py
	$(PYTHON) $(TYPEGEN) -t $(TEMPLATESDIR)Types.py.tmpl -o $@ -s $(TYPESSCHEMA) $(DEPS)

# Generate the DLL's 'Version Number' C# source
#
$(CSTARGETDIR)VersionNumber.cs: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl
	echo "Making $@"
	mkdir -p $(CSTARGETDIR)
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.cs.tmpl -o $(CSTARGETDIR)VersionNumber.cs \
		$(VERSIONXMLFILES)

clean:
	rm -rf $(CPPTARGETDIR)
	rm -rf $(CSTARGETDIR)

