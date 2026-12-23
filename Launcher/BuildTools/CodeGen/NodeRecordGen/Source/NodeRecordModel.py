"""The corresponding model to a NodeRecord XML file.
    Parses the XML into a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, List, Value, String, OptionalInteger, Integer, Enum, DottedInteger, Boolean, ModelValidationException
from TemplateHelpers import make_codename
from TypeHelpers import get_type
from StandardTypes import Types

# These match HJTypes::ParameterInstance - If not specified will default to 'None'
possibleInstance = ["None", "Steering", "Reverse", "SteeringAndReverse",
                    "Surge", "Sway", "Yaw",
                    "Primary", "Secondary",
                    "Generation", "All-Speed Boost", "High-Speed Boost"]

possibleoptions = ["", "IsFitted", "IsAllowed"]
customTypes = {}

class NamedItem(Node):
    """ Base class for anything that MUST have a name. Auto-magically generates
        a code-friendly name from the supplied name. """
    name = String()

    def _pass1(self):
        self.codename = make_codename(self.name)

class Field(NamedItem):
    description = Value("")
    type = String()
    width = OptionalInteger(None)
    isSigned = Boolean(False)
    pg = String("")
    field = String("")
    instance = Enum(possibleInstance, "None")
    index = OptionalInteger(None)

    def _pass1(self):
        super()._pass1()

        if self.pg != "" and self.field == "":
            self.field = self.name

        this_type = get_type( self.type, customTypes )
        if this_type == None:
            self.csType = self.type
            self.cppType = self.type
        else:
            if self.width == None:
                self.width = this_type['width']
            self.csType = this_type['csType']
            self.cppType = this_type['type']
            self.isSigned = this_type['signed']
            self.kind = this_type['kind']

class RecordItem(NamedItem):
    description = Value("")
    count = OptionalInteger()
    alwaysPackToFull = Boolean(False)
    option = Enum(possibleoptions, "")
    countWidth = Integer(4)

class Data(RecordItem):
    fields = List(Field,[])

class Section(RecordItem):
    datas = List(Data,[])

class Section10(Section):
    pass

class Section9(Section):
    sections = List(Section10,[])

class Section8(Section):
    sections = List(Section9,[])

class Section7(Section):
    sections = List(Section8,[])

class Section6(Section):
    sections = List(Section7,[])

class Section5(Section):
    sections = List(Section6,[])

class Section4(Section):
    sections = List(Section5,[])

class Section3(Section):
    sections = List(Section4,[])

class Section2(Section):
    sections = List(Section3,[])

class Section1(Section):
    sections = List(Section2,[])

class Section0(Section):
    sections = List(Section1,[])

class NodeRecord(NamedItem):
    description = String("")
    version = Integer()
    sections = List(Section0,[])

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    noderecord = NodeRecord()
    types = Types


def parse(filename, context=None, typesDictionaries={}):
    """Parse a 'NodeRecord' XML document."""
    global customTypes
    customTypes = typesDictionaries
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
