"""Generate source code for 'Protocol' definitions from the Protocol XML Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import ProtocolModel
import ProtocolCodeModel
import TypesModel
import TypesCodeModel
from TemplateHelpers import Generator


DEBUG = True


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class PGNGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'Protocol' definitions from the Protocol XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] [-d types-dictionary1,types-dictionary2...] input

 -t     sets the template used in generating the output
 -d     optional comma separated list of data types dictionaries
 -D     defines a value in the template
 -o     sets the file name to write the output to (if not given, outputs to stdout)
 input  name of a XML file conforming to the Protocol Model

Example:
 %(name)s -t Templates/Protocol.h.tmpl -o ../Generated/Protocol.h -d TypesDefintions/Types.xml ../SomeDirectory/Protocol.xml
""" % {'name': os.path.basename(sys.argv[0])})


def main():
    generator = PGNGenerator()
    args = generator.getopts('d:')

    doc = ProtocolModel.parse(args[0], xsdFilename=sys.path[0] + '/../Schema/Protocol.xsd')

    if(len(generator.typesfiles) > 0):
        # Type(s) Definition files have been supplied...
        datadocs = []
        datadicts = {}
        for datadef in generator.typesfiles:
            datadoc = TypesCodeModel.parse(TypesModel.parse(datadef), extraTypesDicts=datadicts)
            print("Adding Type Dictionary '%s'" % datadoc.codemodel.name)
            datadocs.append(datadoc)
            datadicts[datadoc.codemodel.name] = TypesCodeModel.getTypesDict(datadoc)
            if '' not in datadicts.keys():
                datadicts[''] = datadicts[datadoc.codemodel.name]
                # print("Adding Default Type Dictionary = '%s'" % datadoc.codemodel.name)
        codeModel = ProtocolCodeModel.parse(doc, datadicts)
        search = { 'doc': codeModel, 'model' : ProtocolCodeModel, 'datadocs' : datadocs }
    else:
        codeModel = ProtocolCodeModel.parse(doc)
        search = { 'doc': codeModel, 'model' : ProtocolCodeModel }

    generator.write(search)


if __name__ == '__main__':
    main()
