"""The corresponding model to a 'Diagnostics' XML file.
    Parses the XML into a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, List, Value, String, OptionalInteger, Integer, Enum, DottedInteger, Boolean
from StandardTypes import Types
from TemplateHelpers import make_codename


possibleAccess = ["readonly", "readwrite"]
possibleDiagnosticKind = ["value", "level", "text", "source", "groupedsource", "manualsource", "xcpesource"]


class NamedItem(Node):
    """ Base class for anything that MUST have a name. Auto-magicaly generates
        a code-friendly name from the supplied name. """
    name = String()

    def _pass1(self):
        self.codename = make_codename(self.name)


class Include(Node):
    """ Describes a path to a file that must be #include'd in order to locate a
        Diagnostic in the embedded code. """
    path = String()

class Item(Node):
    """ Describes a single diagnostic """
    # User visible name.  Defaults to the code
    name = String('')
    # Optional description
    description = String('')
    # Label to be used for displaying the item
    # Defaults to name
    label = String('')
    # Diagnostic Code for the diagnostic
    code = String()
    # Kind of diagnostic: value, level, etc
    kind = Enum(possibleDiagnosticKind)
    # Whether or not to display as 'range' (Value / Level / Source Diagnostic Range)
    asRange = Boolean(False)
    # Location to find the diagnostic in the embedded code.
    # May be 'nullptr' or empty (""). In the former case an empty 'case' label will be generated for handling it in embedded code,
    # although Field Support code WILL still be generated for requesting it.
    # In the latter case it is omitted from embedded code altogether.
    # This is how we 'retire' deprecated Diagnostics where we still need Field Support to be able to request them from old system code.
    location = Value()
    # Type for the value of the diagnostic (as REPORTED)
    type = String()
    # Type for the value of the diagnostic (in System Code)
    nativeType = String("")
    # Which top-level diagnostics definition this item is relevant to
    # Useful when using a common xml file to apply to multiple diagnostics
    relevancy = String("all")
    # Access level - Default to "readonly"
    access = Enum(possibleAccess, "readonly")
    # Should this diagnostic be retrieved in the background?
    doBackgroundRetrieval = Boolean(False)
    # Priority, with "0" = highest priority
    priority = Integer(-1)

    # If specified on the <Item/> element, the parentLocation specifies the name of a function which, when called,
    # returns a pointer to an object. Each item's <location/> specifies a function on the object which returns the
    # diagnostic, i.e. diagnostic = ${parentLocation}->${item.location}(), if ${parentLocation} != nullptr.
    # Generally locationPrefix is not specified when this is present.
    parentLocation = Value("")

    # If set to true, a DiagnosticInstance field populated.
    # This instance to be passed as an argument to the location function when fetching the diagnostic
    # in cpp code. This field only works when parentLocation is also specified.
    isInstanceBased = Boolean(False)

    def _pass1(self):
        if self.name == '':
            self.name = self.code
        if self.label == '':
            self.label = self.name
        self.codename = make_codename(self.name)
        if self.doBackgroundRetrieval:
            if self.priority < 0:
                raise AttributeError("'priority' must be set to >=0 when 'dobackgroundRetrieval'='true'")

    def _pass2(self, context):
        self.code = make_codename(self.code)

class Template(NamedItem):
    """ A template for a collection of items """
    items = List(Item, [])

class Content(Node):
    """ Describes some content for a collection defined by a template """

    # Required field. Specifies the name of a <template/>, from which to generate the collection of diagnostics.
    template = String()

    # If specified on the <content/> element, the locationPrefix will be prepended to each item's location using a
    # string concatenation.
    locationPrefix = Value("")

    codePrefix = String("")
    labelPrefix = String("")

    # If specified on the <content/> element, the parentLocation specifies the name of a function which, when called,
    # returns a pointer to an object. Each item's <location/> specifies a function on the object which returns the
    # diagnostic, i.e. diagnostic = ${parentLocation}->${item.location}(), if ${parentLocation} != nullptr.
    # Generally locationPrefix is not specified when this is present.
    parentLocation = Value("")

    # If set to true, each diagnostic on the template will be requested with the DiagnosticInstance field populated.
    # This also causes the instance to be passed as an argument to the location function when fetching the diagnostic
    # in cpp code. This field only works when parentLocation is also specified.
    isInstanceBased = Boolean(False)

class Collection(NamedItem):
    """ A collection of related diagnostic items """
    description = String("")
    label = String("")
    contents = List(Content, [])
    items = List(Item, [])
    # String used as the first parameter to List rather than the class itself
    # in order to allow nested lists (see XMLBinder.py)
    collections = List('Collection', [])

    def _pass1(self):
        NamedItem._pass1(self)
        for contents in self.contents:
            if contents.codePrefix == '':
                contents.codePrefix = make_codename(self.name)
        if self.label == "":
            self.label = self.name

class Diagnostics(NamedItem):
    """ Describes a set of diagnostics, organised into collections """
    description = Value("")
    collections = List(Collection, [])
    includes = List(Include, [])
    templates = List(Template, [])
    hasDanfossECSSourceDiagnostics = Boolean(False)
    hasCorvusESSSourceDiagnostics = Boolean(False)
    hasHJECSSourceDiagnostics = Boolean(False)

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    diagnostics = Diagnostics()
    types = Types

def parse(filename, context =None):
    """Parse a 'Diagnostics' XML document."""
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
