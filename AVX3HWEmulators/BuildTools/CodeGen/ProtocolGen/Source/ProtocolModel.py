"""The corresponding model to a 'Protocol' XML file. Parses the XML into
    a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + '/../../Common')

from XMLBinder import Node, List, Value, String, OptionalInteger, OptionalFloat, Float, Integer, Boolean as Bool
from TemplateHelpers import make_codename


DEFAULT_PRIORITY = 6


class NamedItem(Node):
    """ Base class for anything that MUST have a name. Auto-magically generates
        a code-friendly name from the supplied name. """
    name = String()

    def _pass1(self):
        # DON'T force capitalization - make us write exactly what we want...
        # We're big boys now, we should be able to get it right...
        self.codename = make_codename(self.name, False)

class NumberedItem(Node):
    """ Base class for anything that has a 'Field Number' - i.e. any field of a
        PGN. Value is normally filled in by PGN processing, but can be overridden
        by XML. """
    fieldno = OptionalInteger()

class NamedNumberedItem(NamedItem, NumberedItem):
    pass

class Extension(Node):
    comment = String()
    publish = String("")

class Fill(NumberedItem):
    width = Integer()
    bigEndian = Bool(False)
    publish = String("True")

class Boolean(NamedNumberedItem):
    type = 'bool'
    description = Value('')
    # NOTE: Fixed and Default Values are interpreted literally (exactly as written)
    # For Boolean fields use 'true' or 'false'
    defaultValue = String('')
    fixedValue = String('')
    converter = String('')
    printFormat = String('')
    publish = String("True")

class Field(NamedNumberedItem):
    type = String()
    width = OptionalInteger(0)
    isParameterPair = Bool(False)
    description = Value('')
    fixedValue = String('')
    converter = String('')
    printFormat = String('')
    # NOTE: Like 'Fixed Value', Default Values are interpreted literally (exactly as written)
    # For Numeric fields it must be in terms of the BaseT value (e.g. for PercentageBipolar of 100% set defaultvalue=20000)
    defaultValue = String('')
    publish = String("True")

class UntypedField(NamedNumberedItem):
    width = Integer()
    description = Value('')
    isParameterPair = Bool(False)
    fixedValue = String('')
    converter = String('')
    printFormat = String('')
    # NOTE: Like 'Fixed Value', Default Values are interpreted literally (exactly as written)
    # For Numeric fields it must be in terms of the BaseT value (e.g. for PercentageBipolar of 100% set defaultvalue=20000)
    defaultValue = String('')
    publish = String("True")

class Blob(NamedNumberedItem):
    count = OptionalInteger()
    capacity = OptionalInteger()
    description = Value('')
    # PENDING - not supporting default value for Blobs
    # If you need it, implement it!
    # defaultValue = String('')
    publish = String("True")

class Array(NamedNumberedItem):
    type = String()
    count = Integer()
    width = OptionalInteger(0)
    description = Value('')
    converter = String('')
    printFormat = String('')
    fixedValue = String('')
    defaultValue = String('')
    publish = String("True")


class PGN(NamedItem):
    #direct attributes
    number = OptionalInteger()
    description = Value('')
    priority = OptionalInteger()
    rate = String("0")

    # Comma-separated list of free-form Node/Unit names - whatever you want to generate really...
    # Only reserved names are "All" and "None"- which mean what they say...
    rxers = String("All")
    txers = String("All")

    #elements
    isFastPacket = Bool(False)
    isMultiFrame = Bool(False)
    hasParameterPairs = Bool(False)
    publish = String("True")

    #complexTypes
    fields = List(Field,[])
    untypedfields = List(UntypedField,[])
    blobs = List(Blob,[])
    booleans = List(Boolean,[])
    fills = List(Fill,[])
    arrays = List(Array,[])
    extensions = List(Extension,[])

    def _pass3(self, context):
        nextnumber = 1
        for field in self._ordered:
            if isinstance(field, NumberedItem):
                if field.fieldno is None:
                    field.fieldno = nextnumber
                nextnumber = field.fieldno + 1


class MSG(NamedItem):
    #direct attributes
    description = Value('')
    fmt = String('')
    #elements

    #complexTypes
    fields = List(Field,[])
    untypedfields = List(UntypedField,[])
    blobs = List(Blob,[])
    booleans = List(Boolean,[])
    fills = List(Fill,[])
    arrays = List(Array,[])

class Sentence(NamedItem):
    #direct attributes
    description = Value('')
    identifier = String('')
    fieldFormat = String('')

    sentenceFields = List( String, [] )

    #elements
    description = Value('')

    #complexTypes
    fields = List(Field,[])
    untypedfields = List(UntypedField,[])
    blobs = List(Blob,[])
    booleans = List(Boolean,[])
    fills = List(Fill,[])
    arrays = List(Array,[])


class Collection(NamedItem):
    pgns = List(PGN,[])
    first = Integer()
    last = OptionalInteger()
    description = Value('')
    priority = Integer(DEFAULT_PRIORITY)
    publish = String("True")

    def _pass3(self, context):
        for pgn in self.pgns:
            if pgn.priority is None:
                pgn.priority = self.priority

class Protocol(NamedItem):
    version = Float()
    patch = String('')
    description = Value('')
    collections = List(Collection,[])
    pgns = List(PGN,[])
    msgs = List(MSG,[])
    sentences = List(Sentence,[])
    schemaLocation = String('')
    # Use this to enforce 8 byte single-frames
    # (some Protocols expect single-frame messages to be padded to 8 bytes)
    enforceFullSingleFrames = Bool(False)
    fill = Integer(1)
    use11bitPGN = Bool(False)

    def _pass3(self, context):
        for pgn in self.pgns:
            if pgn.priority is None:
                pgn.priority = DEFAULT_PRIORITY

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    protocol = Protocol()

def parse(filename, context =None, xsdFilename=None):
    """Parse a Attributes XML document."""
    doc = Document().parse(filename, context, strict=True, xsdFilename=xsdFilename)
    '''
    print("..........................................",type(doc))
    print(type(doc.protocol))
    print(doc._ordered)
    print(doc.protocol._ordered)
    for collection in doc.protocol.collections:
        for pgn in collection.pgns:
            print(pgn._ordered)
            for i in pgn._ordered[1:]:
                print(i.name)
    '''

    return doc


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
