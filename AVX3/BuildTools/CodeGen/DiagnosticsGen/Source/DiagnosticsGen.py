"""Generate source code for 'Diagnostics' files from the
    Diagnostics XML Model."""

import sys
import getopt
import copy

sys.path.append(sys.path[0] + '/../../Common')

import DiagnosticsModel, DiagnosticsCodeModel
from TemplateHelpers import Generator
import TypesModel
import TypesCodeModel

# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class DiagnosticsGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'Diagnostics' files from the Diagnostics XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] [-d types-dictionary1,types-dictionary2...] file [additional_file]

 -t  sets the template used in generating the output
 -d  optional comma separated list of data types dictionaries
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 file  name of an XML file conforming to the Diagnostics XML Model

Example:
 %(name)s -t ../Templates/File.h.tmpl -o ../Generated/File.h -d TypesDefintions/Types.xml Diagnostics.xml CommonDiagnostics.xml
""" % {'name': os.path.basename(sys.argv[0])})

def main():
    generator = DiagnosticsGenerator()
    args = generator.getopts(extras='d:')

    # Parse the main (first) diagnostics file
    doc = DiagnosticsModel.parse(args[0])

    # Parse any additional diagnostics file and merge with the main doc.
    # Only items where the 'relevancy' field string contains the name of main
    # diagnostics will be merged.
    # Also note that includes are NOT merged - the main doc must specify ALL of
    # them.
    for additional_file in args[1:]:
        print("Adding "+additional_file)
        additional_doc = DiagnosticsModel.parse(additional_file)
        merge(doc, additional_doc)

    if(len(generator.typesfiles) > 0):
        # Type(s) Definition files have been supplied...
        datadocs = []
        datadicts = {}
        for datadef in generator.typesfiles:
            datadoc = TypesCodeModel.parse(TypesModel.parse(datadef), extraTypesDicts=datadicts)
            datadocs.append(datadoc)
            datadicts[datadoc.codemodel.name] = TypesCodeModel.getTypesDict(datadoc)
            if '' not in datadicts.keys():
                datadicts[''] = datadicts[datadoc.codemodel.name]
        codeModel = DiagnosticsCodeModel.parse(doc, datadicts)
        search = { 'doc': codeModel, 'model' : DiagnosticsCodeModel, 'datadocs' : datadocs }
    else:
        codeModel = DiagnosticsCodeModel.parse(doc)
        search = { 'doc': codeModel, 'model' : DiagnosticsCodeModel }

    generator.write(search)

# Merge one Diagnostics document with an additional Diagnostics document.
# Only items where the 'relevancy' field string contains the name of main
# diagnostics will be merged.
# Also note that includes are NOT merged - the main doc must specify ALL of them.
def merge(main_doc, additional_doc):
    main_diagnostics = main_doc.diagnostics
    additional_diagnostics = additional_doc.diagnostics
    main_name = main_diagnostics.name
    new_collections = []
    for c in additional_diagnostics.collections:
        mergeCollections(main_diagnostics, c, main_name)
    for t in additional_diagnostics.templates:
        addTemplate(main_diagnostics.templates, t)

def mergeCollections(main_node, collection, main_name):
    main_collection = None
    for c in main_node.collections:
        if c.name == collection.name:
            main_collection = c
            break
    if main_collection == None:
        # Collection didn't already exist
        # Add a new empty collection and continue merging
        # We have to do it like this rather than just add the new collection in place
        # because we need to filter based on relevancy
        main_collection = copy.copy(collection)
        main_collection.items = []
        main_collection.collections = []
        main_node.collections.append(main_collection)
    # Add items
    addItemsToCollection(main_collection, collection.items, main_name)
    # Merge any sub-collections
    for c in collection.collections:
        mergeCollections(main_collection, c, main_name)

def addTemplate(main_templates, template):
    # Don't add the template if there's already one with the same name
    matching_templates = [t for t in main_templates if t.name == template.name ]
    if not len(matching_templates):
        main_templates.append(template)

# Merge items from additional_collection to main_collection
def addItemsToCollection(main_collection, items, main_name):
    filtered_items = [item for item in items if (main_name in item.relevancy.split(',') or item.relevancy.lower()=='all')]
    main_collection_item_names = [i.name for i in main_collection.items]
    for item in filtered_items:
        if not item.name in main_collection_item_names:
            main_collection.items.append(item)

if __name__ == '__main__':
    main()
