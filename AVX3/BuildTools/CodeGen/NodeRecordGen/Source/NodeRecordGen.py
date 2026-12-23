"""Generate source code for 'NodeRecord' files from the
    NodeRecord XML Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import NodeRecordModel
import TypesModel
import TypesCodeModel
from TemplateHelpers import Generator


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class NodeRecordGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'NodeRecord' files from the NodeRecord XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] [-d types-dictionary1,types-dictionary2...] file [override]

 -t  sets the template used in generating the output
 -d  optional comma separated list of data types dictionaries
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 file  name of an XML file conforming to the NodeRecord XML Model

Example:
 %(name)s -t ../Templates/File.h.tmpl -o ../Generated/File.h ../SomeDirectory/NodeRecord.xml
""" % {'name': os.path.basename(sys.argv[0])})

def main():
    generator = NodeRecordGenerator()
    args = generator.getopts('d:')

    datadicts = {}
    for datadef in generator.typesfiles:
        datadoc = TypesCodeModel.parse(TypesModel.parse(datadef), extraTypesDicts=datadicts)
        print("Adding Type Dictionary '%s'" % datadoc.codemodel.name)
        datadicts[datadoc.codemodel.name] = TypesCodeModel.getTypesDict(datadoc)
        if '' not in datadicts.keys():
            datadicts[''] = datadicts[datadoc.codemodel.name]
            print("Adding Type Dictionary = '%s'" % datadoc.codemodel.name)

    doc = NodeRecordModel.parse(args[0], typesDictionaries=datadicts)
    search = { 'doc': doc, 'model' : NodeRecordModel }
    generator.write(search)

if __name__ == '__main__':
    main()
