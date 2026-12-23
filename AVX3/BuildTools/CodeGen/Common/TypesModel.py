"""The corresponding model to a 'Types' XML file. Parses the XML into
    a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + '/../../Common')

from XMLBinder import Node, List, Value, String, OptionalInteger, OptionalFloat, Float, Integer, Boolean
from TemplateHelpers import make_codename
from TypeHelpers import get_type

# NOTE: Unlike a normal Python class, the class-level attributes in this file
# (e.g. `name = String()`, `entrys = List(Entry, [])`) are NOT shared default values.
# They are XMLBinder declarations that describe the XML schema: Node._parse() scans the
# class for Primitive/List/Value members and sets the parsed value on each instance.
# Do not move them into __init__ - the binder would no longer find them and the XML
# would stop being bound. See TypesCodeModel.py for the plain data classes, which
# initialise their instance variables in __init__.

class NamedItem(Node):
    name = String()

    def _pass1(self):
        # DON'T force capitalization - make us write exactly what we want...
        # We're big boys now, we should be able to get it right...
        self.codename = make_codename(self.name, False)

class Comment(Node):
    comment = Value("")

# IMPORTANT: The inrange attribute must not be used for Numeric type Value entries.
class Entry(NamedItem):
    value = OptionalInteger()
    comment = String("")
    description = String("")
    valid = Boolean(True)
    inrange = Boolean(True)
    abbreviation = String("")

# Enumerated Types
class Enum(NamedItem):
    # No, that isn't how you spell entries.
    # Yes, it does have to be that way - there's some hidden magic in the XMLBinder
    # that maps "entrys" to a collection of "entry" elements in the xml.
    # If you changed this to "entries", you'd need to change all the Types.xml files to
    # use <entrie> tags instead of <entry> tags.
    entrys = List(Entry, [])
    datatype = String()
    width = OptionalInteger(None)
    comment = Value("")
    default = String()
    bigEndian = Boolean(False)

    def _pass2(self, context):
        if self.default is not None and self.default != "" and not self.default.isdigit():
            self.default = make_codename( self.default, False )
        if self.width == None:
            this_type = get_type( self.datatype, {} )
            self.width = this_type['width']
            self.datatype = this_type['type']

# Numeric Types
class Type(NamedItem):
    datatype = String()
    value = String('')
    units = String('')
    unitsASCII = String('')
    prefixSpaceToUnits = Boolean(True)
    encoding = String('')
    resolution = String('')
    range = String('')
    nominalRange = String('')
    comment = Value("")
    entrys = List(Entry, [])
    width = OptionalInteger(None)
    offset = Float(0.0)
    safe = Boolean(False)
    default = String()
    bigEndian = Boolean(False)

    def _pass2(self, context):
        if self.unitsASCII == '':
            # No ASCII units specified - check whether we can use Units
            if all(ord(char) < 0x7F for char in self.units):
                self.unitsASCII = self.units
            else:
                raise ValueError("'unitsASCII' was not specified for '{}' but "
                        "units contains non-ASCII characters ({})".format( \
                        self.name, self.units))
        if self.default is not None and self.default != "" and not self.default.isdigit():
            self.default = make_codename( self.default, False )
        if self.width == None:
            this_type = get_type( self.datatype, {} )
            self.width = this_type['width']
            self.datatype = this_type['type']

# Structured Types
class Field(NamedItem):
    type = String()
    bigEndian = Boolean(False)

class StructEntry(NamedItem):
    value = String()

class Struct(NamedItem):
    comment = String('')
    fields = List(Field, [])
    entrys = List(StructEntry, [])
    reflection = Boolean(False)
    aggregate = Boolean(False)

class Dictionary(NamedItem):
    version = Float()
    patch = String('')
    comment = Value("")
    types = List(Type, [])
    enums = List(Enum, [])
    structs = List(Struct, [])


class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    dictionary = Dictionary()

def parse(filename, context=None, xsdFilename=None):
    """Parse a Attributes XML document."""
    return Document().parse(filename, context, strict=False, xsdFilename=xsdFilename)


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()

