APP_NAME = ApplicationCRCer

TOPDIR ?= ../../
GENTARGETDIR ?= Source/Generated/
CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
OUT_DIR=../../Output/Release
PYTHON_INCLUDES=Source;../../Platform;C:/Program Files (x86)/Windows Kits/10/Redist/ucrt/DLLs/x86
PYTHON ?= python.exe

VERSIONGENDIR = $(CODEGENDIR)VersionGen/
VERSIONGENSOURCEDIR = $(VERSIONGENDIR)Source/
VERSIONGENTEMPLATEDIR = $(VERSIONGENDIR)Templates/
VERSIONXMLFILES = Version-$(APP_NAME).xml
BUILD_NUMBER ?= 0

HJTYPESDIR = $(TOPDIR)Platform/HJTypes/
AVX3TYPESDIR = $(TOPDIR)Platform/AVX3Types/


all: clean $(GENTARGETDIR)VersionNumber.py $(OUT_DIR)/$(APP_NAME).exe

clean:
	rm -rf $(GENTARGETDIR)
	rm -rf $(OUT_DIR)/$(APP_NAME)*
	rm -rf $(AVX3TYPESDIR)Source/Generated
	rm -rf $(HJTYPESDIR)Source/Generated


$(APP_NAME): $(OUT_DIR)/$(APP_NAME).exe

$(OUT_DIR)/$(APP_NAME).exe: Source/*.py $(GENTARGETDIR)VersionNumber.py ../../Platform/*.py ../../Platform/HamJet/*.py ../../Platform/HamJet/Memory/*.py ../../Platform/HamJet/Utils/*.py $(HJTYPESDIR)Source/Generated/HJTypes/Types.py $(AVX3TYPESDIR)Source/Generated/AVX3Types/Types.py $(GENTARGETDIR)VersionInfo.txt $(GENTARGETDIR)ExeManifest.xml
	cmd.exe /c "set PYTHONPATH=$(PYTHON_INCLUDES) && pyinstaller --clean --distpath $(OUT_DIR) $(APP_NAME).spec"

$(GENTARGETDIR)VersionNumber.py: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)VersionNumber.py.tmpl
	mkdir -p $(GENTARGETDIR)
	echo > $(GENTARGETDIR)__init__.py
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)VersionNumber.py.tmpl -o $(GENTARGETDIR)VersionNumber.py \
		$(VERSIONXMLFILES)

$(GENTARGETDIR)VersionInfo.txt: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)ExeVersionInfo.txt.tmpl
	mkdir -p $(GENTARGETDIR)
	echo > $(GENTARGETDIR)__init__.py
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-D BUILD_NUMBER=$(BUILD_NUMBER) \
		-t $(VERSIONGENTEMPLATEDIR)ExeVersionInfo.txt.tmpl -o $(GENTARGETDIR)ExeVersionInfo.txt \
		$(VERSIONXMLFILES)

$(GENTARGETDIR)ExeManifest.xml: $(VERSIONXMLFILES) $(VERSIONGENTEMPLATEDIR)ExeManifest.xml.tmpl
	mkdir -p $(GENTARGETDIR)
	echo > $(GENTARGETDIR)__init__.py
	$(PYTHON) $(VERSIONGENSOURCEDIR)VersionGen.py \
		-t $(VERSIONGENTEMPLATEDIR)ExeManifest.xml.tmpl -o $(GENTARGETDIR)ExeManifest.xml \
		$(VERSIONXMLFILES)

$(HJTYPESDIR)Source/Generated/HJTypes/Types.py: $(HJTYPESDIR)HJTypes-CodeGen.mk $(HJTYPESDIR)Definitions/Types.xml
	make -C $(HJTYPESDIR) -f HJTypes-CodeGen.mk Python

$(AVX3TYPESDIR)Source/Generated/AVX3Types/Types.py: $(AVX3TYPESDIR)AVX3Types-CodeGen.mk $(AVX3TYPESDIR)Definitions/Types.xml
	make -C $(AVX3TYPESDIR) -f AVX3Types-CodeGen.mk Python
