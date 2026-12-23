"""Generate source code for 'ErrorAndNotifications' files from the
    ErrorAndNotifications XML Model."""

import sys
import getopt
import copy

sys.path.append(sys.path[0] + '/../../Common')
sys.path.append(sys.path[0] + '/../../NotificationDatabaseGen/Source')

import ErrorAndNotificationsModel
import ErrorAndNotificationsCodeModel
import NotificationDatabaseModel
from TemplateHelpers import Generator
import TypesModel
import TypesCodeModel

# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class ErrorAndNotificationsGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'ErrorAndNotifications' files from the Diagnostics XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] [-d types-dictionary1,types-dictionary2...] file [additional_file]

 -t  sets the template used in generating the output
 -d  optional comma separated list of data types dictionaries
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 file  name of an XML file conforming to the ErrorAndNotifications XML Model

Example:
 %(name)s -t ../Templates/File.h.tmpl -o ../Generated/File.h -d TypesDefinitions/Types.xml ErrorAndNotifications.xml
""" % {'name': os.path.basename(sys.argv[0])})

def main():
    generator = ErrorAndNotificationsGenerator()
    args = generator.getopts(extras='d:')

    doc = ErrorAndNotificationsModel.parse(args[0])

    notifications = None
    if len(args) > 1:
        notifications = NotificationDatabaseModel.parse(args[1])

    if(len(generator.typesfiles) > 0):
        # Type(s) Definition files have been supplied...
        types_docs = {}
        types_dicts = {}
        for types_def in generator.typesfiles:
            types_doc = TypesCodeModel.parse(TypesModel.parse(types_def), extraTypesDicts=types_dicts)
            types_docs[types_doc.codemodel.name] = types_doc
            types_dicts[types_doc.codemodel.name] = TypesCodeModel.getTypesDict(types_doc)
            if '' not in types_dicts.keys():
                # Take the first types definition we see as the "default" which doesn't need to
                # have the namespace qualified in the xml
                types_dicts[''] = types_dicts[types_doc.codemodel.name]
                types_docs[''] = types_doc
        code_model = ErrorAndNotificationsCodeModel.parse(doc, types_dicts, types_docs, notifications)
        search = { 'code_model': code_model, 'model' : ErrorAndNotificationsCodeModel, 'types_docs' : types_docs }
    else:
        code_model = ErrorAndNotificationsCodeModel.parse(doc)
        search = { 'code_model': code_model, 'model' : ErrorAndNotificationsCodeModel }

    generator.write(search)

if __name__ == '__main__':
    main()
