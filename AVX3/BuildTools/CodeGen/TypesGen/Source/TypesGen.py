"""Generate source code for 'Types' definitions from the Types Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import TypesModel
import TypesCodeModel
from TemplateHelpers import Generator


DEBUG = True


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class TypesGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'Types' definitions from the Types Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name]  [-d types-dictionary1,types-dictionary2...] input ...

 -t  sets the template used in generating the output
 -d  optional comma separated list of additional data types dictionaries, which may
     be provided to allow use of types from other dictionaries in structs in this dictionary.
     Additional dictionaries specified must not use types from other dictionaries themselves.
 -D  defines a value in the template
 -o  sets the file name to write the output to
 file  name of an XML file conforming to the Types Model

Example:
 %(name)s -t Templates/Types.cpp.tmpl -o ../Generated/Types.cpp Types.xml
""" % {'name': os.path.basename(sys.argv[0])})


def main():
    generator = TypesGenerator()
    args = generator.getopts('d:')

    assert len(args) == 1, 'A single input file is required'

    datadocs = []
    datadicts = {}
    for datadef in generator.typesfiles:
        datadoc = TypesCodeModel.parse(TypesModel.parse(datadef, xsdFilename=generator.xsd))
        print("Adding Type Dictionary '%s'" % datadoc.codemodel.name)
        datadocs.append(datadoc)
        datadicts[datadoc.codemodel.name] = TypesCodeModel.getTypesDict(datadoc)

    doc = TypesModel.parse(args[0], xsdFilename=generator.xsd)
    codeModel = TypesCodeModel.parse(doc, datadicts)

    search = { 'doc': codeModel, 'model' : TypesCodeModel, 'datadocs' : datadocs }

    generator.write(search)


if __name__ == '__main__':
    main()
