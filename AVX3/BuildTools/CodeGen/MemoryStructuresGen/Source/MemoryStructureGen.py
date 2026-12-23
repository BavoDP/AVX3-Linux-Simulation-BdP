"""Generate source code for 'Memory Structure' files from the
    Memory Structure XML Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

from TemplateHelpers import Generator
import MemoryStructureModel
import TypesModel
import TypesCodeModel


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class MemoryStructureGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'Memory Structure' files from the Memory Structure XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] [-d types-dictionary1,types-dictionary2...] file

 -t  sets the template used in generating the output
 -d  optional comma separated list of data types dictionaries
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 file  name of an XML file conforming to the Memory Structure XML Model

Example:
 %(name)s -t ../Templates/File.h.tmpl -o ../Generated/File.h -d TypesDefintions/Types.xml ../SomeDirectory/MemoryStructure.xml
""" % {'name': os.path.basename(sys.argv[0])})

def main():
    generator = MemoryStructureGenerator()
    args = generator.getopts(extras='d:')

    datadocs = []
    datadicts = {}

    if len(generator.typesfiles) > 0:
        # Type(s) Definition files have been supplied...

        for datadef in generator.typesfiles:
            datadoc = TypesCodeModel.parse(TypesModel.parse(datadef), extraTypesDicts=datadicts)
            datadocs.append(datadoc)
            datadicts[datadoc.codemodel.name] = TypesCodeModel.getTypesDict(datadoc)
            if '' not in datadicts.keys():
                datadicts[''] = datadicts[datadoc.codemodel.name]

    doc = MemoryStructureModel.parse(args[0], datadicts)

    search = { 'doc' : doc,
               'model' : MemoryStructureModel,
               'datadocs' : datadocs }

    generator.write(search)

if __name__ == '__main__':
    main()
