"""The corresponding model to a 'Parameter' XML file. Parses the XML into
    a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + '/../../Common')

from XMLBinder import Node, List, Value, String, OptionalInteger, OptionalFloat, Float, OptionalDottedInteger, Integer, Boolean as Bool, Enum
from TemplateHelpers import make_codename

# If not specified will default to 'Global'
# Potential Future additions :- PerStation, PerAdvancedController, PerExternalControlInterface
possibleScope = ["Global", "PerNode", "PerPropulsionLine", "PerOperatingPosition", "PerElectricalSystemInterface", "PerElectricalSystem", "PerDPInterface", "PerExternalControlInterface", "PerBowThrusterInterface"]

# These match HJTypes::ParameterInstance - If not specified will default to 'None'
possibleInstance = ["None", "Steering", "Reverse", "YawUsingSteeringSwayUsingJetOnly", "YawUsingDifferentialSwayUsingJetOnly",
                    "YawUsingDifferentialAndSteeringSwayUsingJetOnly", "YawUsingSteeringSwayUsingJetAndBowThruster",
                    "YawUsingDifferentialSwayUsingJetAndBowThruster", "YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster",
                    "Surge", "Sway", "Yaw", "Primary", "Secondary", "Generation", "All-Speed Boost", "High-Speed Boost"]

class Include(Node):
    path = String()

class PG(Node):
    #direct attributes
    name = String('')
    scope = Enum(possibleScope, "Global")
    instance = Enum(possibleInstance, "None")
    SystemFunction = String('')
    function = String('')
    FirstPackage = OptionalDottedInteger('0.0')
    LastPackage = OptionalDottedInteger('99.9')
    ExcludedPackages = OptionalDottedInteger(None)
    check = String('')

class ParameterSet(Node):
    nodeType = String('')
    includes = List(Include,[])
    pgs = List(PG,[])

class Package(Node):
    parameterSets = List(ParameterSet,[])

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    package = Package()

def parse(filename, context =None):
    """Parse a Attributes XML document."""
    doc = Document().parse(filename, context, strict=True)
    return doc


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder
    filename = sys.argv[1]
    print("Processing:", filename)
    doc = parse(filename)
    print("Parsed!")
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
