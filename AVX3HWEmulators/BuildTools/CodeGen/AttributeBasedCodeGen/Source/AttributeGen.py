"""Generate a XML summary of all the Attributes ('@attribute') from doxygen-
    generated XML for a project."""

import sys

sys.path.append(sys.path[0] + '/../../Common')

import DoxyModel
from TemplateHelpers import Generator


DEBUG = True


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class AttributeGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate a XML summary of all the Attributes ('@attribute') from doxygen-generated XML for a project.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] input ...

 -t  sets the template used in generating the output
 -D  defines a value in the template
 -o  sets the file name to write the output to
 input ...  a list of doxygen-generated XML files - may include wildcards

Example:
 %(name)s -t Templates/Attributes.tmpl.xml -o ../Generated/Attributes.xml ../Generated/Doxygen/class*.xml
""" % {'name': os.path.basename(sys.argv[0])})


def main():
    generator = AttributeGenerator()
    args = generator.getopts()

    doc = DoxyModel.parse(args[0:])

    if DEBUG:
        for kind in doc.attributes:
            for attr in doc.attributes[kind]:
                print(attr)

    search = { 'doc': doc, 'model' : DoxyModel }

    generator.write(search, only_on_change=True)


if __name__ == '__main__':
    main()
