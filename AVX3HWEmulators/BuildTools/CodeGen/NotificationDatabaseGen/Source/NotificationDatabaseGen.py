"""Generate source code for 'NotificationDatabase' files from the
    NotificationDatabase XML Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import NotificationDatabaseModel
import TypesModel
import TypesCodeModel
from TemplateHelpers import Generator, make_codename


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class NotificationDatabaseGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'NotificationDatabase' files from the NotificationDatabase XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] [-d types-dictionary] file

 -t  sets the template used in generating the output
 -d  optional data types dictionary. If specified, will assume a type named "NotificationID" maps to notification names,
     and will use this to check the validity of names and enforce an ordering.
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 file  name of an XML file conforming to the NotificationDatabase XML Model

Example:
 %(name)s -t ../Templates/File.h.tmpl -o ../Generated/File.h -d ../SomeDirectory/Types.xml ../SomeDirectory/NotificationDatabase.xml
""" % {'name': os.path.basename(sys.argv[0])})

def main():
    generator = NotificationDatabaseGenerator()
    args = generator.getopts(extras='d:')

    types_doc = None
    if len(generator.typesfiles) == 1:
        # Type definition file has been supplied...
        types_def = generator.typesfiles[0]
        types_doc = TypesCodeModel.parse(TypesModel.parse(types_def))
    elif len(generator.typesfiles) > 0:
        raise ValueError("Only one types definition file is allowed, but %d were specified." % len(generator.typesfiles))
    else:
        # Everything is awesome
        pass

    doc = NotificationDatabaseModel.parse(args[0], types_doc=types_doc)
    search = { 'doc': doc, 'model' : NotificationDatabaseModel }
    generator.write(search)

if __name__ == '__main__':
    main()
