"""The corresponding model to a 'Version' XML file.
    Parses the XML into a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, Value, Enum, OptionalDottedInteger, ModelValidationException

possible_stages = ["Release", "ReleaseCandidate", "Beta", "InDevelopment"]
stage_presentation = {
    possible_stages[0] : '',
    possible_stages[1] : '-RC',
    possible_stages[2] : '-BETA',
    possible_stages[3] : '-DEV',
    }

def Validate(name, value, max):
    if value < 0 or max < value:
        raise ModelValidationException('%s value (%d) out of range. Must be 0 <=> %d' % name, value, max)


class Component(Node):
    description = Value("")
    stage = Enum(possible_stages)

    def _pass1(self):
        self.StageSuffix = stage_presentation[self.stage]
        self.StageNum = possible_stages.index(self.stage)

class Group(Node):
    description = Value("")
    major = Value()
    minor = Value()
    patch = Value()
    defaultPackage = OptionalDottedInteger()

    def _pass1(self):
        self.MajorNum = int(self.major, 0)
        Validate('major', self.MajorNum, 255)
        self.MinorNum = int(self.minor, 0)
        Validate('minor', self.MinorNum, 65535)
        self.PatchNum = int(self.patch, 0)
        Validate('patch', self.PatchNum, 255)
        if self.defaultPackage is not None:
            # Package 'Set' is 16-bit
            Validate('defaultPackage[0]', self.defaultPackage[0], 65535)
            # Package 'Patch' is 8-bit (and we're allowed to set it to 'Not Fitted')
            Validate('defaultPackage[1]', self.defaultPackage[1], 255)

class Package(Node):
    description = Value("")
    set = Value()
    patch = Value("")

    def _pass1(self):
        self.SetNum = int(self.set, 0)
        Validate('set', self.SetNum, 65535)
        self.PatchNum = int(self.patch, 0) if self.patch is not None and self.patch.strip() else None
        if self.PatchNum is not None:
            Validate('patch', self.PatchNum, 254)

class VersionInfo(Node):
    companyName = Value("CWF Hamilton & Co. Ltd")
    fileDescription = Value("")
    internalName = Value("")
    copyrightPeriod = Value()
    originalFileName = Value("")
    productName = Value()

    def _pass2(self, context):
        self.LegalCopyright = f"Copyright {self.companyName} © {self.copyrightPeriod}"

        if self.originalFileName == "":
            self.originalFileName = f"{self.productName}.exe".replace(" ", "")

        if self.internalName == "":
            self.internalName = f"{self.productName}".replace(" ", "")


class Version(Node):
    description = Value("")
    component = Component(optional = True)
    group = Group(optional = True)
    package = Package(optional = True)
    versionInfo = VersionInfo(optional = True)

    def _pass1(self):
        if self.component is None and self.group is None and self.package is None:
            raise ModelValidationException('No valid Version parts. What the hell are you doing?!?!?')
        if self.group is not None and self.package is not None:
            raise ModelValidationException('Cannot combine Group and Package Versions in one file - must be one or the other.')


class Document(Node):
    """The containing document. Use this to parse a 'Version' file."""
    #: The top level tree
    version = Version()


def parse(filename, context =None):
    """Parse a 'Version' XML document."""
    doc = Document().parse(filename, context, strict=True, xsdFilename=sys.path[0] + '/../Schema/Version.xsd')
    return doc


def main():
    """When run as a script, pretty-print the parsed document(s)."""
    import pprint
    import XMLBinder as Binder
    import getopt

    args, files = getopt.getopt(sys.argv[1:], 'D:o:t:')
    for file in files:
        doc = parse(file)
        pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
