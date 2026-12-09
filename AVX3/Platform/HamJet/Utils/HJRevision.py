""" A CWF Hamilton style Revision. Used for representing anything physical such
    as drawings, PCBs, and assemblies.
    See "http://hamctl/trac/wiki/bA2Versioning" and
        "http://hamctl/trac/wiki/NotesOnRevisions".

    PENDING: This is hand-duplication of the C++ code in the bA2 Core library
    (under 'System'). This really belongs in a C++ CWFHLib, which would get
    SWIGed to C# and Python - but we don't have time at the moment...
"""

class Revision(object):
    """ Generic CWFH Revision class. See 'http://hamctl/trac/wiki/bA2Versioning'.
        The code here should match that in bA2 'Core/bA2/System/Revision.h\cpp'

        '0' is used for a pre-release product. 'A' is the first released
        drawing. This tracks up to 'Z' and then to 'AA'. The rework is a
        patch level after the drawing release.

        For Amendment encoding, the high byte is the amendment encoded where
        0 = '0', 1 = 'A', 27 = 'AA', 28 = 'AB', etc. The top bit is reserved
        and must be zero.
        The lower byte is the patch level, 0 = '0', 1 = '1', etc. The top three
        bits of this byte are reserved and must be zero.

        >>> rev = Revision(0, 0)
        >>> rev.ToString()
        '0'
        >>> rev = Revision(1, 0)
        >>> rev.ToString()
        'A'
        >>> rev = Revision(1, 1)
        >>> rev.ToString()
        'A1'
        >>> rev = Revision(27, 17)
        >>> rev.ToString()
        'AA17'
        >>> Revision.TryParse('0', rev)
        True
        >>> rev.Code
        0
        >>> rev.ReworkLevel
        0
        >>> rev.ToString()
        '0'
        >>> Revision.TryParse('B', rev)
        True
        >>> rev.Code
        2
        >>> rev.ReworkLevel
        0
        >>> rev.ToString()
        'B'
        >>> Revision.TryParse('Z', rev)
        True
        >>> rev.Code
        26
        >>> rev.ReworkLevel
        0
        >>> rev.ToString()
        'Z'
        >>> Revision.TryParse('AA', rev)
        True
        >>> rev.Code
        27
        >>> rev.ReworkLevel
        0
        >>> rev.ToString()
        'AA'
        >>> Revision.TryParse('AZ', rev)
        True
        >>> rev.Code
        52
        >>> rev.ReworkLevel
        0
        >>> rev.ToString()
        'AZ'
        >>> Revision.TryParse('BA', rev)
        True
        >>> rev.Code
        53
        >>> rev.ReworkLevel
        0
        >>> rev.ToString()
        'BA'
        >>> Revision.TryParse('AB12', rev)
        True
        >>> rev.Code
        28
        >>> rev.ReworkLevel
        12
        >>> rev.ToString()
        'AB12'
        >>> Revision.TryParse('ZZ', rev)
        False
        >>> Revision.TryParse('00', rev)
        False
        >>> Revision.TryParse('A69', rev)
        True
        >>> Revision.TryParse('AB123', rev)
        True
        >>> Revision.TryParse('IZ123', rev)
        False
        >>> Revision.TryParse('AB345', rev)
        False
        >>> Revision.TryParse('AB123456', rev)
        False
    """

    UnreleasedLetter = '0'
    NoCode = 0
    NoRework = 0

    MaxString = 'IU255'


    def __init__(self, code =NoCode, rework_level =NoRework):
        self.Code = code
        self.ReworkLevel = rework_level

    def __str__(self):
        fields = []
        for attr in dir(self):
            if not attr.startswith('_'):
                fields.append('%s=%s' % (attr, getattr(self, attr)))
        return self.__class__.__name__ + '(' + ', '.join(fields) + ')'


    def Combined(self):
        if self.Code == self.NoCode:
            result = self.NoCode << 8
        else:
            result = ((code % 26) + ord('A') - 1) << 8
            if self.Code > 26:
                result |= ((code / 26) + ord('A') - 1) << 16
        return result | self.rework_level

    def ToString(self):
        if self.Code == self.NoCode:
            buff = self.UnreleasedLetter
        else:
            buff = ''
            if self.Code > 26:
                buff += chr(int((self.Code - 1) / 26) + ord('A') - 1)
            buff += chr(((self.Code - 1) % 26) + ord('A'))
            if self.ReworkLevel != self.NoRework:
                buff += '%d' % self.ReworkLevel
        return buff

    @staticmethod
    def TryParse(string, rev):
        assert isinstance(rev, Revision), '%r is not an instance of Revision' % rev
        if string is None or string == '':
            return False
        if string[0] == Revision.UnreleasedLetter:
            if len(string) > 1:
                return False
            rev.Code = Revision.NoCode
            rev.ReworkLevel = Revision.NoRework
            return True

        if string[0] < 'A' or 'Z' < string[0]:
            return False
        temp_code = ord(string[0]) - ord('A') + 1
        stringcopy = string[1:]
        if stringcopy != '' and ('A' <= stringcopy[0] and stringcopy[0] <= 'Z'):
            temp_code *= 26
            temp_code += ord(stringcopy[0]) - ord('A') + 1
            stringcopy = stringcopy[1:]
        if temp_code > 0xFF:
            return False

        temp_rewk = 0
        while stringcopy != '' and temp_rewk <= 255:
            if stringcopy[0] < '0' or '9' < stringcopy[0]:
                return False
            temp_rewk *= 10
            temp_rewk += ord(stringcopy[0]) - ord('0')
            stringcopy = stringcopy[1:]
        if temp_rewk > 255:
            return False

        rev.Code = temp_code
        rev.ReworkLevel = temp_rewk
        return True

    @staticmethod
    def FieldsToString(code, rework_level):
        rev = Revision(code, rework_level)
        return rev.ToString()


if __name__ == '__main__':
    import doctest
    doctest.master = None
    doctest.testmod()
