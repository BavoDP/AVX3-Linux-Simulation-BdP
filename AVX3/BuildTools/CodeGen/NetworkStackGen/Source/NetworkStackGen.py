"""Generate source code for 'NetworkStack' files from the
    NetworkStack XML Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import NetworkStackModel
from TemplateHelpers import Generator


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class NetworkStackGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'NetworkStack' files from the NetworkStack XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] file [override]

 -t  sets the template used in generating the output
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 file  name of an XML file conforming to the NetworkStack XML Model

Example:
 %(name)s -t ../Templates/File.h.tmpl -o ../Generated/File.h ../SomeDirectory/NetworkStack.xml
""" % {'name': os.path.basename(sys.argv[0])})

def main():
    generator = NetworkStackGenerator()
    args = generator.getopts()

    doc = NetworkStackModel.parse(args[0])
    search = { 'doc': doc, 'model' : NetworkStackModel }
    generator.write(search)

if __name__ == '__main__':
    main()
