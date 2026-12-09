r""" A CWF Hamilton style Version. Used for representing anything abstract such
    as software and protocols.
    See:
        "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Source Code Organisation\Deliverables\Software Versioning.pdf"
    For historical reasons, see:
        "http://hamctl/trac/wiki/bA2Versioning" and
        "http://hamctl/trac/wiki/SoftwareRevisionFormat".

    PENDING: This is hand-duplication of the C++ code in the Identity library.
    This should really be SWIG'ed from the C++ - but we don't have time at the
    moment...
"""
# NOTE:  use Python 3.x built-in enum class instead of
# our ./Enum.py class.
from enum import Enum
import re


class VersionStage(Enum):
    Release = 0
    ReleaseCandidate = 1
    Beta = 2
    InDevelopment = 3
    Unknown = 0xF

def _stageAbbreviation(stage):
    if stage == VersionStage.Release:
        return ''
    elif stage == VersionStage.ReleaseCandidate:
        return '-RC'
    elif stage == VersionStage.Beta:
        return '-BETA'
    elif stage == VersionStage.InDevelopment:
        return '-DEV'
    else:
        return '-???'


class Version(object):
    r""" Generic CWFH Version class. See:
            "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Source Code Organisation\Deliverables\Software Versioning.pdf"
        The code here should match that in Services\Identity - Version.h\cpp

        The format for a generic version is:
            Major.Minor.Build.Patch[-Stage]
        Examples: 1.0.0.0-DEV or 1.300.12345678.42-RC or 1.0.1234.0
        Notes:
            - 'Build' is always '0' for items built on a Development machine.
                Only the Build Server supplies meaningful Build numbers.
            - '-Stage' is omitted for "Release"

        >>> ver = Version(1, 0, 0, 0, VersionStage.InDevelopment)
        >>> ver.ToString()
        '1.0.0.0-DEV'
        >>> ver.Minor = 300
        >>> ver.ToString()
        '1.300.0.0-DEV'
        >>> ver.Patch = 42
        >>> ver.ToString()
        '1.300.0.42-DEV'
        >>> ver.Build = 123456
        >>> ver.ToString()
        '1.300.123456.42-DEV'
        >>> ver.IsExperimental()
        True
        >>> ver.IsDevelopmental()
        True
        >>> ver.Stage = VersionStage.Release
        >>> ver.ToString()
        '1.300.123456.42'
        >>> ver.IsExperimental()
        False
        >>> ver.IsDevelopmental()
        False
        >>> Version.FieldsToString(ver.Major, ver.Minor, ver.Build, ver.Patch, ver.Stage)
        '1.300.123456.42'
        >>> ver.Stage = VersionStage.Beta
        >>> ver.ToString()
        '1.300.123456.42-BETA'
        >>> Version.FieldsToString(ver.Major, ver.Minor, ver.Build, ver.Patch, ver.Stage)
        '1.300.123456.42-BETA'
        >>> ver.IsExperimental()
        True
        >>> ver.IsDevelopmental()
        False
        >>> ver.Major = Version.MaxMajor
        >>> ver.Minor = Version.MaxMinor
        >>> ver.Build = Version.MaxBuild
        >>> ver.Patch = Version.MaxPatch
        >>> ver.ToString()
        '255.65535.999999999.255-BETA'
    """
    MaxMajor = 255
    MaxMinor = 65535
    MaxBuild = 999999999
    MaxPatch = 255
    # Marks this as being the first release in a series.
    NoPatch = 0

    MaxString = '255.65535.999999999.255-BETA'


    def __init__(self, major =0, minor =0, build =0, patch =0, stage =VersionStage.InDevelopment):
        """ Create a new Version with the specified values.

            >>> ver = Version(1, 0, 0, 0, VersionStage.InDevelopment)
            >>> ver.ToString()
            '1.0.0.0-DEV'
            >>> ver = Version(1, 0, None, 0, None)
            >>> ver.ToString()
            '1.0.x.0-???'
            >>> ver = Version(1, 12, 123, None, 'Beta')
            >>> ver.ToString()
            '1.12.123.x-BETA'
            >>> ver = Version(1, None, 12, 123, 1)
            >>> ver.ToString()
            '1.x.12.123-RC'
            >>> ver = Version(1, 12, 123, None, 'Release')
            >>> ver.ToString()
            '1.12.123.x'
            >>> ver = Version(1, 12, 45678, 123, 0)
            >>> ver.ToString()
            '1.12.45678.123'
            >>> ver = Version(1, 0, None, 0, 0xF)
            >>> ver.ToString()
            '1.0.x.0-???'
            >>> ver = Version(1, 0, None, 0, 7)
            >>> ver.ToString()
            '1.0.x.0-???'
            >>> ver = Version(1, 0, None, 0, 'NotAStage')
            >>> ver.ToString()
            '1.0.x.0-???'
        """
        self.Major = min(int(major), Version.MaxMajor) if major is not None else None
        self.Minor = min(int(minor), Version.MaxMinor) if minor is not None else None
        self.Build = min(int(build), Version.MaxBuild) if build is not None else None
        self.Patch = min(int(patch), Version.MaxPatch) if patch is not None else None
        if stage is None or isinstance(stage, VersionStage):
            self.Stage = stage
        elif isinstance(stage, int):
            try:
                self.Stage = VersionStage(stage)
            except:
                self.Stage = VersionStage.Unknown
        elif isinstance(stage, str):
            try:
                self.Stage = VersionStage[stage]
            except:
                self.Stage = VersionStage.Unknown
        else:
            self.Stage = None

    def __str__(self):
        fields = []
        for attr in dir(self):
            if not attr.startswith('_'):
                fields.append('%s=%s' % (attr, getattr(self, attr)))
        return self.__class__.__name__ + '(' + ', '.join(fields) + ')'


    def IsExperimental(self):
        """ Returns true if this is an Experimental version (not to be released
            to external customers). """
        return (self.Stage != VersionStage.Release)

    def IsDevelopmental(self):
        """ Returns true if this is a Development version (highly unstable). """
        return (self.Stage == VersionStage.InDevelopment)

    def ToString(self):
        """ Return the string representation of this Version. """
        return '%s.%s.%s.%s%s' % (
            self.Major if self.Major is not None else 'x',
            self.Minor if self.Minor is not None else 'x',
            self.Build if self.Build is not None else 'x',
            self.Patch if self.Patch is not None else 'x',
            _stageAbbreviation(self.Stage))

    @staticmethod
    def FieldsToString(major, minor, build, patch, stage):
        """ Return the string representation of a set of Version fields. """
        ver = Version(major, minor, build, patch, stage)
        return ver.ToString()

    @staticmethod
    def TryParse(text):
        """ Try to create a Version from the string representation.

            >>> ver = Version.TryParse('2.69.0.0-DEV')
            >>> ver.ToString()
            '2.69.0.0-DEV'
            >>> ver = Version.TryParse('2.1024.12345678.255-RC')
            >>> ver.ToString()
            '2.1024.12345678.255-RC'
            >>> ver = Version.TryParse('2.300.12345.0')
            >>> ver.ToString()
            '2.300.12345.0'
            >>> ver.IsExperimental()
            False
            >>> ver = Version.TryParse('255.65535.999999999.255-BETA')
            >>> ver.ToString()
            '255.65535.999999999.255-BETA'
            >>> ver = Version.TryParse('256.655355.1999999999.2550-BETA')
            >>> ver.ToString()
            '255.65535.999999999.255-BETA'
            >>> ver = Version.TryParse('0.0.0')
            >>> print(ver)
            None
            >>> ver = Version.TryParse('1.0.0.0-BUTA')
            >>> print(ver)
            None
            >>> ver = Version.TryParse('1.a.42.67-RC')
            >>> print(ver)
            None
        """
        if len(text) < 7:
            return None
        match = re.match(r'(\d+)\.(\d+)\.(\d+)\.(\d+)(-\w+)?', text)
        if match:
            major, minor, build, patch, stageAbbreviation = match.groups()
            if stageAbbreviation is None:
                stage = VersionStage.Release
            elif stageAbbreviation == _stageAbbreviation(VersionStage.ReleaseCandidate):
                stage = VersionStage.ReleaseCandidate
            elif stageAbbreviation == _stageAbbreviation(VersionStage.Beta):
                stage = VersionStage.Beta
            elif stageAbbreviation == _stageAbbreviation(VersionStage.InDevelopment):
                stage = VersionStage.InDevelopment
            else:
                return None
            # This will automagically limit things to their Max value...
            return Version(major, minor, build, patch, stage)
        return None


class PackageVersion(object):
    r""" CWFH Package Version class. See:
            "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Source Code Organisation\Deliverables\Software Versioning.pdf"
        The code here should match that in Services\Identity - Version.h\cpp

        The format for a package version is:
            Set.Build[-Stage]
        Examples: 1.0-DEV or 300.12345678-RC or 1.1234
        Notes:
            - 'Build' is always '0' for items built on a Development machine.
                Only the Build Server supplies meaningful Build numbers.
            - '-Stage' is omitted for "Release"

        >>> ver = PackageVersion(1, 0, VersionStage.InDevelopment)
        >>> ver.ToString()
        '1.0-DEV'
        >>> ver.Set = 300
        >>> ver.ToString()
        '300.0-DEV'
        >>> ver.Build = 123456
        >>> ver.ToString()
        '300.123456-DEV'
        >>> ver.IsExperimental()
        True
        >>> ver.IsDevelopmental()
        True
        >>> ver.Stage = VersionStage.Release
        >>> ver.ToString()
        '300.123456'
        >>> ver.IsExperimental()
        False
        >>> ver.IsDevelopmental()
        False
        >>> PackageVersion.FieldsToString(ver.Set, ver.Build, ver.Stage)
        '300.123456'
        >>> ver.Stage = VersionStage.Beta
        >>> ver.ToString()
        '300.123456-BETA'
        >>> PackageVersion.FieldsToString(ver.Set, ver.Build, ver.Stage)
        '300.123456-BETA'
        >>> ver.IsExperimental()
        True
        >>> ver.IsDevelopmental()
        False
        >>> ver.Set = PackageVersion.MaxSet
        >>> ver.Build = PackageVersion.MaxBuild
        >>> ver.ToString()
        '65535.999999999-BETA'

        >>> ver = PackageVersion(1, 0, VersionStage.InDevelopment, 0)
        >>> ver.ToString()
        '1.0.0-DEV'
        >>> ver.Set = 300
        >>> ver.ToString()
        '300.0.0-DEV'
        >>> ver.Build = 123456
        >>> ver.Patch = 123
        >>> ver.ToString()
        '300.123456.123-DEV'
        >>> ver.IsExperimental()
        True
        >>> ver.IsDevelopmental()
        True
        >>> ver.Stage = VersionStage.Release
        >>> ver.ToString()
        '300.123456.123'
        >>> ver.IsExperimental()
        False
        >>> ver.IsDevelopmental()
        False
        >>> ver.Patch = PackageVersion.PatchNotFitted
        >>> ver.ToString()
        '300.123456'
        >>> PackageVersion.FieldsToString(ver.Set, ver.Build, ver.Stage, ver.Patch)
        '300.123456'
        >>> ver.Patch = None
        >>> ver.ToString()
        '300.123456'
        >>> PackageVersion.FieldsToString(ver.Set, ver.Build, ver.Stage, ver.Patch)
        '300.123456'
        >>> ver.Patch = 123
        >>> ver.Stage = VersionStage.Beta
        >>> ver.ToString()
        '300.123456.123-BETA'
        >>> PackageVersion.FieldsToString(ver.Set, ver.Build, ver.Stage, ver.Patch)
        '300.123456.123-BETA'
        >>> ver.IsExperimental()
        True
        >>> ver.IsDevelopmental()
        False
        >>> ver.Set = PackageVersion.MaxSet
        >>> ver.Build = PackageVersion.MaxBuild
        >>> ver.Patch = PackageVersion.MaxPatch
        >>> ver.ToString()
        '65535.999999999.254-BETA'
    """
    MaxSet = 65535
    MaxBuild = 999999999
    MaxPatch = 254
    # Marks this as being the first release in a series.
    NoPatch = 0
    # Marks this as not supporting Patch Numbers
    PatchNotFitted = 255

    MaxString = '65535.999999999.254-BETA'


    def __init__(self, set =0, build =0, stage =VersionStage.InDevelopment, patch =PatchNotFitted):
        """ Create a new PackageVersion with the specified values.

            >>> ver = PackageVersion(1, 0)
            >>> ver.ToString()
            '1.0-DEV'
            >>> ver = PackageVersion(1, None, None)
            >>> ver.ToString()
            '1.x-???'
            >>> ver = PackageVersion(12, 123, 'Beta')
            >>> ver.ToString()
            '12.123-BETA'
            >>> ver = PackageVersion(12, 123, 1)
            >>> ver.ToString()
            '12.123-RC'

            >>> ver = PackageVersion(1, 0, patch = 0)
            >>> ver.ToString()
            '1.0.0-DEV'
            >>> ver = PackageVersion(1, None, None, 1)
            >>> ver.ToString()
            '1.x.1-???'
            >>> ver = PackageVersion(12, 123, 'Beta', 123)
            >>> ver.ToString()
            '12.123.123-BETA'
            >>> ver = PackageVersion(12, 123, 1, 123)
            >>> ver.ToString()
            '12.123.123-RC'
        """
        self.Set = min(int(set), PackageVersion.MaxSet) if set is not None else None
        self.Build = min(int(build), Version.MaxBuild) if build is not None else None
        self.Patch = PackageVersion.PatchNotFitted if patch is None or int(patch) == PackageVersion.PatchNotFitted else min(int(patch), PackageVersion.MaxPatch)
        if stage is None or isinstance(stage, VersionStage):
            self.Stage = stage
        elif isinstance(stage, int):
            self.Stage = VersionStage(stage)
        elif isinstance(stage, str):
            self.Stage = VersionStage[stage]
        else:
            self.Stage = None

    def __str__(self):
        fields = []
        for attr in dir(self):
            if not attr.startswith('_'):
                fields.append('%s=%s' % (attr, getattr(self, attr)))
        return self.__class__.__name__ + '(' + ', '.join(fields) + ')'


    def IsExperimental(self):
        """ Returns true if this is an Experimental version of a package (not to
            be released to external customers). """
        return (self.Stage != VersionStage.Release)

    def IsDevelopmental(self):
        """ Returns true if this is a Development version of a package (highly
            unstable). """
        return (self.Stage == VersionStage.InDevelopment)

    def ToString(self):
        """ Return the string representation of this PackageVersion. """
        return '%s.%s%s%s' % (
            self.Set if self.Set is not None else 'x',
            self.Build if self.Build is not None else 'x',
            ('.' + str(self.Patch)) if self.Patch is not None and self.Patch != PackageVersion.PatchNotFitted else '',
            _stageAbbreviation(self.Stage))


    @staticmethod
    def FieldsToString(set, build, stage, patch =None):
        """ Return the string representation of a set of PackageVersion fields. """
        ver = PackageVersion(set, build, stage, patch)
        return ver.ToString()

    @staticmethod
    def TryParse(text):
        """ Try to create a PackageVersion from the string representation.

            >>> ver = PackageVersion.TryParse('2.0-DEV')
            >>> ver.ToString()
            '2.0-DEV'
            >>> ver = PackageVersion.TryParse('1024.12345678-RC')
            >>> ver.ToString()
            '1024.12345678-RC'
            >>> ver = PackageVersion.TryParse('300.12345')
            >>> ver.ToString()
            '300.12345'
            >>> ver.IsExperimental()
            False
            >>> ver = PackageVersion.TryParse('65535.999999999-BETA')
            >>> ver.ToString()
            '65535.999999999-BETA'
            >>> ver = PackageVersion.TryParse('655355.1999999999-BETA')
            >>> ver.ToString()
            '65535.999999999-BETA'
            >>> ver = PackageVersion.TryParse('0.')
            >>> print(ver)
            None
            >>> ver = PackageVersion.TryParse('1.0-BUTA')
            >>> print(ver)
            None
            >>> ver = PackageVersion.TryParse('1.a-RC')
            >>> print(ver)
            None

            >>> ver = PackageVersion.TryParse('2.0.0-DEV')
            >>> ver.ToString()
            '2.0.0-DEV'
            >>> ver = PackageVersion.TryParse('1024.12345678.89-RC')
            >>> ver.ToString()
            '1024.12345678.89-RC'
            >>> ver = PackageVersion.TryParse('300.12345.67')
            >>> ver.ToString()
            '300.12345.67'
            >>> ver.IsExperimental()
            False
            >>> ver = PackageVersion.TryParse('65535.999999999.254-BETA')
            >>> ver.ToString()
            '65535.999999999.254-BETA'
            >>> ver = PackageVersion.TryParse('655355.1999999999.300-BETA')
            >>> ver.ToString()
            '65535.999999999.254-BETA'
            >>> ver = PackageVersion.TryParse('655355.1999999999.255-BETA')
            >>> ver.ToString()
            '65535.999999999-BETA'
            >>> ver = PackageVersion.TryParse('1.0.a-RC')
            >>> print(ver)
            None
        """
        if len(text) < 3:
            return None
        match = re.match(r'(\d+)\.(\d+)\.*(\d+)?-*(\w+)?', text)
        if match:
            set, build, patch, stageAbbreviation = match.groups()
            if stageAbbreviation is None:
                stage = VersionStage.Release
            elif '-' + stageAbbreviation == _stageAbbreviation(VersionStage.ReleaseCandidate):
                stage = VersionStage.ReleaseCandidate
            elif '-' + stageAbbreviation == _stageAbbreviation(VersionStage.Beta):
                stage = VersionStage.Beta
            elif '-' + stageAbbreviation == _stageAbbreviation(VersionStage.InDevelopment):
                stage = VersionStage.InDevelopment
            else:
                return None
            # This will automagically limit things to their Max value...
            return PackageVersion(set, build, stage, patch)
        return None


def ManuallyReadVersionXML(path):
    """ Used by Python modules run as scripts (from the command line or under
        Windows/PyScripter/etc) to attempt to find and decode their applicable
        'Version-Thing.xml'
        This is not an exact science and is prone to errors - that's what you
        get for running things as scripts instead of py2exe'd executables... """
    temp = {'major' : 0, 'minor' : 0, 'patch' : 0}
    try:
        for line in open(path).readlines():
            for item in temp.keys():
                match = re.match(r'\s*<%s>(\d+)</%s>' % (item, item), line)
                if match:
                    temp[item] = int(match.group(1))
    except:
        pass
    return ('%d.%d.0.%d-DEV' % (temp['major'], temp['minor'], temp['patch']))


if __name__ == '__main__':
    import doctest
    doctest.master = None
    doctest.testmod()
