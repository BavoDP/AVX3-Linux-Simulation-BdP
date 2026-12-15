#
# Do all the Code Generation required for the HJNetworkComms-CSharp project
#

TOPDIR = ../../
TARGETDIR = Source/Interoperability/Csharp/Generated/

CODEGENDIR ?= $(TOPDIR)BuildTools/CodeGen/
TRIGGERGENDIR = $(CODEGENDIR)AttributeBasedCodeGen/
TRIGGERGENSOURCEDIR = $(TRIGGERGENDIR)Source/
TRIGGERGENTEMPLATEDIR = $(TRIGGERGENDIR)Templates/

GENRESTYLER = $(CODEGENDIR)GenRestyler/Source/GenRestyle.py

PYTHON ?= python

# Triggers src
TRIGGERS =  PeriodicTriggers.cpp
TRIGGERS += FunctionTriggers.cpp

TRIGGERTIMESTAMPS := $(foreach file,$(TRIGGERS),$(TARGETDIR)$(file).trigger.ts)


all: $(TARGETDIR)Attributes.xml $(TRIGGERTIMESTAMPS)
	mkdir -p $(TARGETDIR)

# The real code is generated as a side-effect of updating the timestamp (%.ts) file
# We expect a Template file to exist based on the name of the generated file (%.tmpl)
#
$(TARGETDIR)%.trigger.ts: $(TRIGGERGENTEMPLATEDIR)%.tmpl $(TARGETDIR)Attributes.xml
	echo Generating $*
	$(PYTHON) $(TRIGGERGENSOURCEDIR)$(if $(findstring Periodic, $<),PeriodicTriggerGen.py,TriggerGen.py) -t $< -o $(TARGETDIR)$* $(TARGETDIR)Attributes.xml
	touch $@

# Run Doxygen over all the code if any .h files have changed (added, removed, modified)
# then use that to create a summary in Attributes.xml.
# Remove the old Doxygen output to handle cases where files were removed.
#
$(TARGETDIR)Attributes.xml: FORCE
	mkdir -p $(TARGETDIR)
	/usr/bin/find $(TOPDIR) -type f -name "*.h" | xargs /usr/bin/stat --format="%n %Z %Y %s" | /usr/bin/sort | md5sum > $(TARGETDIR)md5check
	# delete Attributes.xml if the template is more recent
	if [ -e $@ -a $(TRIGGERGENTEMPLATEDIR)Attributes.xml.tmpl -nt $@ ] ; then       \
		rm $@                                                                          ;\
	fi
	# Delete Attributes.xml if the Doxyfile is more recent
	if [ -e $@ -a Doxyfile -nt $@ ] ; then                                              \
		rm $@                                                                          ;\
	fi
	# check if we need to rebuild.xml
	if [ ! -e $@ ] || ! cmp -s $(TARGETDIR)md5check $(TARGETDIR)Attributes.md5 ; then   \
		echo Need to build Attributes.xml - running doxygen                            ;\
		cp $(TARGETDIR)md5check $(TARGETDIR)Attributes.md5                             ;\
		rm -rf $(TARGETDIR)Doxygen/*                                                   ;\
		doxygen                                                                        ;\
		echo Building Attributes.xml                                                   ;\
		$(PYTHON) $(TRIGGERGENSOURCEDIR)AttributeGen.py -t $(TRIGGERGENTEMPLATEDIR)Attributes.xml.tmpl -o $@ "$(TARGETDIR)Doxygen/class*.xml" "$(TARGETDIR)Doxygen/namespace*.xml" ;\
		cp $(TARGETDIR)md5check $(TARGETDIR)Attributes.md5                             ;\
	fi

clean:
	rm -rf $(TARGETDIR)

FORCE:
