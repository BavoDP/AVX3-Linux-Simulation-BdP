"""Generate source code for 'Version' definitions from the Version Model and the Version XML(s) for a project."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import VersionModel
from TemplateHelpers import Generator


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class VersionGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for ALL types of Version.* files from the Version XML Model.

Usage:
 %(name)s -t template-name [-Dname=value ...] [-o output-name] input ...

 -t  sets the template used in generating the output
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 input  name of XML file(s) conforming to the Version Model

Input files after the first one will have their 'Component Stage' merged into the first input file.
It is expected that the first one is the 'Group' or 'Package' version.

Example:
 %(name)s -t ../Templates/VersionNumber.h.tmpl -o ../Generated/VersionNumber.h ../SomeDirectory/Version-Group.xml ../SomeDirectory/Component/Version-Component.xml
""" % {'name': os.path.basename(sys.argv[0])})


def merge_stage(main_doc, other_doc):
    if other_doc.version.component is None:
        return

    if main_doc.version.group is not None:
        # Group - check for 'Highest' Stage (lowest number)
        if main_doc.version.component is None \
                or main_doc.version.component.StageNum > other_doc.version.component.StageNum:
            main_doc.version.component = other_doc.version.component
    elif main_doc.version.package is not None:
        # Package - check for 'Lowest' Stage (highest number)
        if main_doc.version.component is None \
                or main_doc.version.component.StageNum > other_doc.version.component.StageNum:
            main_doc.version.component = other_doc.version.component
    else:
        main_doc.version.component = other_doc.version.component


def main():
    generator = VersionGenerator()
    args = generator.getopts()

    # The Build No. is not part of the XML model - it is passed in as a Define.
    # Check it is there and valid - if it's not there OR is there but not a valid 'int',
    # then default to '0'...
    try:
        build_no_test = int(generator.defines['BUILD_NUMBER'])
    except Exception:
        generator.defines['BUILD_NUMBER'] = '0'
        build_no_test = 0
    assert 0 <= build_no_test and build_no_test <= 0xFFFFFFFF, 'BUILD_NUMBER out-of-range. Must be 0 <=> 4294967295'

    doc = VersionModel.parse(args[0])
    for file in args[1:]:
        other_doc = VersionModel.parse(file)
        merge_stage(doc, other_doc)

    search = { 'doc' : doc, 'model' : VersionModel,
                'defines' : generator.defines }
    generator.write(search)

if __name__ == '__main__':
    main()
