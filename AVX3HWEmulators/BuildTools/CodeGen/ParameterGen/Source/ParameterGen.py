"""Generate source code for 'Parameter' definitions from the Parameter XML Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')
sys.path.append(sys.path[0] + '/../../ProtocolGen/Source')

import ParameterModel
import ParameterCodeModel
import ProtocolModel
import ProtocolCodeModel
import TypesModel
import TypesCodeModel
from TemplateHelpers import Generator


DEBUG = True


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class ParameterGenerator(Generator):
    appType = None

    def _unknown_extra(self, opt, arg):
        if opt == '-a':
            self.appType = arg
        else:
            super()._unknown_extra(self, opt, arg)

    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'Parameter' definitions from the Parameter XML Model.

Usage:
 %(name)s  [-a apptype] -t template-name [-Dname=value ...] [-o output-name] [-d types-dictionary1,types-dictionary2...] [-p protocolfile]  input

 -t     sets the template used in generating the output
 -d     optional comma separated list of data types dictionaries
 -p     sets the Protocol PG definitions file
 -D     defines a value in the template
 -o     sets the file name to write the output to (if not given, outputs to stdout)
 -a     AppType to generate parameters for
 input  name of a XML file conforming to the Parameter Model

Example:
 %(name)s -a ACUControl -t Templates/Parameter.h.tmpl -o ../Generated/Parameter.h -d TypesDefintions/Types.xml -p ../Platform/AVX3Protocol/Definitions/Protocol.xml  NodeParameterPGs.xml
""" % {'name': os.path.basename(sys.argv[0])})


def main():
    generator = ParameterGenerator()
    args = generator.getopts('d:p:a:')

    doc = ParameterModel.parse(args[0])

    datadocs = []
    datadicts = {}
    if(len(generator.typesfiles) > 0):
        # Type(s) Definition files have been supplied...
        for datadef in generator.typesfiles:
            datadoc = TypesCodeModel.parse(TypesModel.parse(datadef), extraTypesDicts=datadicts)
            print("Adding Type Dictionary '%s'" % datadoc.codemodel.name)
            datadocs.append(datadoc)
            datadicts[datadoc.codemodel.name] = TypesCodeModel.getTypesDict(datadoc)
            if '' not in datadicts.keys():
                datadicts[''] = datadicts[datadoc.codemodel.name]
                print("Adding Default Type Dictionary = '%s'" % datadoc.codemodel.name)
    else:
        print("No types definitions supplied")

    pgdocs = []
    if(len(generator.pgfiles) > 0):
        # PG Definition files have been supplied...
        for pgdef in generator.pgfiles:
            pgdoc = ProtocolCodeModel.parse(ProtocolModel.parse(pgdef), datadicts)
            print("Adding Protocol document '%s'" % pgdoc.codemodel.name)
            pgdocs.append(pgdoc)
    else:
        print("No PG definitions supplied")

    # Filter the "System Parameters" collection out of any of our protocol document(s), and just pass those PGs to the ParameterCodeModel
    protocolPGs = [pgn for doc in pgdocs for col in doc.codemodel.collections if col.name == "System Parameters" for pgn in col.pgns]

    codeModel = ParameterCodeModel.parse(doc, generator.appType, datadicts, protocolPGs[:-1])
    search = { 'doc': codeModel, 'model' : ParameterCodeModel, 'datadocs' : datadocs }

    generator.write(search)


if __name__ == '__main__':
    main()
