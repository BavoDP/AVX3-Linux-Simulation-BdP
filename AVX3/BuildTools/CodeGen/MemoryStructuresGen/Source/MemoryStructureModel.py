"""
    The corresponding model to a MemoryStructure XML file.
    Parses the XML into a nice friendly model for pushing through a template.

    Context given to _pass2 and _pass3 are extra type definitions. It is used
    to get detailed type information required for field alignment.

    Fields are always bit aligned to their own type, hence a int8 is 8 bit
    aligned, int16 is 16 bit aligned and int32 is 32 bit aligned.

    All sections are end aligned (defaulted to 32 bit).
"""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, List, Value, String, OptionalFloat, OptionalInteger, Integer, Enum, DottedInteger, Boolean, ModelValidationException
from TemplateHelpers import make_codename
from TypeHelpers import get_type
from StandardTypes import Types as StandardTypes


def PadFields(unpaddedfields, bitcount = 0, padindex = 1, endalignment = 32):
    fields = []
    endpadding = None

    """Pad the fields"""
    for field in unpaddedfields:
        misalignment = bitcount % field.basetypedetails['width']

        if misalignment != 0:
            assert misalignment % 8 == 0, "cannot pad non multiples of 8 bit gaps, %d" % misalignment
            padcount = int((field.basetypedetails['width'] - misalignment) / 8)
            pad = Pad(padindex, padcount, "to align next field")
            fields.append(pad)
            bitcount += (pad.typedetails['width'] * pad.count)
            padindex += 1

        fields.append(field)
        bitcount += (field.basetypedetails['width'] * field.count)

    """Pad for section alignment"""
    if endalignment != 0:
        misalignment = bitcount % endalignment

        if misalignment != 0:
            endpadding = Pad(padindex, int((endalignment - misalignment) / 8), "for section alignment")
            bitcount += (endpadding.typedetails['width'] * endpadding.count)
            padindex += 1

    return fields, endpadding, bitcount, padindex


class NamedNode(Node):
    """ Base class for anything that MUST have a name. Auto-magically generates
        a code-friendly name from the supplied name. """
    name = String()

    def _pass1(self):
        # Make the name useful in code - but don't force Capitalization (to allow 'xJU' etc). We shouldn't need to rely on that...
        self.codename = make_codename(self.name, False)

class UnitConfig(Node):
    unittype = String()
    simdefault = String()

class Field(NamedNode):
    type = String()
    count = Integer(1)
    description = String('')
    comment = Value('')
    configuration = String("")
    # This is the 'Table Default' - If the type is a Standard Type - it will instead default to '0'
    default = String("Values.Error")
    # 'simdefault' will default to '0' if not specified
    simdefault = String("0")
    simcomment = Value('')
    unitconfigs = List(UnitConfig, [])

    def _pass1(self):
        super(Field, self)._pass1()

        # Decipher the H/W Config into useful strings
        if self.configuration != "":
            self.configurationclass, self.configurationname = self.configuration.split(',')

        # Check the Table Default value - if this is a Standard Type and the default is not a valid representation of an int() - default to '0'
        if self.type in StandardTypes:
            try:
                int( self.default, 0 )
                pass
            except ValueError:
                self.default = "0"

    def _pass2(self, context):
        super(Field, self)._pass2(context)

        self.typedetails = get_type(self.type, context)
        assert self.typedetails != None, "Unknown data type '%s' for Field '%s'" % (self.type, self.name)

        # Reduce down to the most basic type we can find - until we can't go any baser...
        self.basetypedetails = self.typedetails
        while 'datatype' in self.basetypedetails:
            self.basetypedetails = get_type(self.basetypedetails['datatype'], context)

class Fill(Node):
    """ Fills provide a means to manually insert padding for aesthetics.
        NOTE that Document parsing will correctly pad ALL fields and structures automagically - there is NO NEED to manually pad anything.
        This is just in case you want to...
    """
    count = Integer(1)
    name = String('')
    description = String('')

    def _pass1(self):
        self.type = "uint8_t"
        self.typedetails = get_type(self.type, None)
        self.basetypedetails = self.typedetails
        if self.description == '':
            self.description = "Manually added padding"
        self.comment = ''

    def _pass2(self, context):
        # Do this in Pass 2 - AFTER the default FILL names have been filled-in (pun not intended) by the parent MemoryStructure in Pass 1
        self.codename= make_codename(self.name)

class Pad:
    """ Pads are generated as required during the Document parsing. These are not expected to be in the XML itself.
    """
    def __init__(self, index, count, descriptionsuffix = ""):
        self.count = count
        self.name = 'PAD%d' % index
        self.codename= make_codename(self.name)
        self.type = "uint8_t"
        self.typedetails = get_type(self.type, None)
        self.basetypedetails = self.typedetails
        self.description = "Generated padding %s" % descriptionsuffix
        self.comment = ''

class Extension(Node):
    version = Integer()
    comment = Value('')
    fields = List(Field, [])
    fills = List(Fill, [])

class Format:
    major = Integer()
    minor = Integer()

    def __init__(self, major, minor):
        self.major = major
        self.minor = minor

class MemoryStructure(NamedNode):
    version = Integer()
    namespace = String()
    header = String()
    linkersymbol = String()
    comment = Value()
    warning = Value()
    fields = List(Field, [])
    fills = List(Fill, [])
    extensions = List(Extension, [])
    hasUnitConfigs = False

    def _pass1(self):
        super(MemoryStructure, self)._pass1()

        """Update the format from the version, the minor can be updated from extensions"""
        self.format = Format(self.version, 0)

        for field in self.fields:
            if len(field.unitconfigs) > 0:
                self.hasUnitConfigs = True

        fillCount = 0
        for fill in self.fills:
            if fill.name == '':
                fill.name = 'FILL%d' % fillCount
                fillCount = fillCount + 1

        """Validate the extensions (ordering, duplicates and missing)"""
        for i, extension in enumerate(self.extensions, start=1):
            assert extension.version == i, "Extensions MUST start at version 1 and be in continuous ascending order"
            self.format.minor = extension.version
            for field in extension.fields:
                if len(field.unitconfigs) > 0:
                    self.hasUnitConfigs = True
            for fill in extension.fills:
                if fill.name == '':
                    fill.name = 'FILL%d' % fillCount
                    fillCount = fillCount + 1


    def _pass3(self, context):
        """We must drive the padding from the top level as extensions don't know
           about each other"""

        """Pad the fields"""
        self.unpaddedfields = [f for f in self._ordered if (isinstance( f, Field ) or isinstance( f, Fill ))]
        self.fields, self.fieldsendpadding, self.bitcount, self.padindex = PadFields(self.unpaddedfields)
        self.endpadding = self.fieldsendpadding

        """Pad the extensions"""
        for extension in self.extensions:
            extension.unpaddedfields = [f for f in extension._ordered if (isinstance( f, Field ) or isinstance( f, Fill ))]
            extension.fields, extension.endpadding, self.bitcount, self.padindex = PadFields(extension.unpaddedfields, self.bitcount, self.padindex)
            self.endpadding = extension.endpadding

        """Each section of fields are end padded so no need to end pad this structure"""

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    memorystructure = MemoryStructure()


def parse(filename, context =None):
    """Parse a 'Memory Structure' XML document."""
    doc = Document().parse(filename, context, strict=False)

    return doc


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
