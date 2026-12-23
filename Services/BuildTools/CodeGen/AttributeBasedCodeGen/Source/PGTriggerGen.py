"""Generate source code for 'Trigger' functions from the Attribute summary XML."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import AttributeModel
import PGTriggerCodeModel
from TemplateHelpers import Generator


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class TriggerGenerator(Generator):
    def usage(self):
        import os

        print("""%(name)s - Generate source code for 'Trigger' functions from the Attribute summary XML.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] input ...

 -t  sets the template used in generating the output
 -D  defines a value in the template
 -o  sets the file name to write the output to
 file  name of an XML file conforming to the Attribute Model

Example:
 %(name)s -t Templates/HJPGTrigger.tmpl.cpp -o ../Generated/MainHandlePG.cpp ../Generated/Attributes.xml
""" % {'name': os.path.basename(sys.argv[0])})


def main():
    generator = TriggerGenerator()
    args = generator.getopts()

    assert len(args) == 1, 'A single input file is required'

    doc = AttributeModel.parse(args[0])
    code_doc = PGTriggerCodeModel.parse(doc)

    search = {'doc': code_doc, 'model': AttributeModel, 'code_model': PGTriggerCodeModel}

    generator.write(search)


if __name__ == '__main__':
    main()
