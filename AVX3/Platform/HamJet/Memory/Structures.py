""" Data Structures for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
"""

import sys
import array
import struct
import string
from HamJet.Utils import CRC32
import HamJet.IdentityTypes as Identity
from HamJet.Utils.HJVersion import VersionStage
from HJTypes.Source.Generated.HJTypes import Types as HJTypes

FILL_BYTE = -1
PACK_BYTE = 0
LABEL_LENGTH = 26

class DataStructure(object):
    """ Base class for all complex data structures.
    """
    FILL = FILL_BYTE
    PACK = PACK_BYTE

    @classmethod
    def size(cls, format=None):
        # Calculate struct size using "=" option for byte-order/size/alignment
        # We don't know the byte-order in this class method, but if we use the
        # default option (@) then C alignment rules are enforced, adding in extra padding,
        # which is different behaviour to what happens when the byte order is specified
        # later on with > or <. Using "=" gives the same behaviour for size and alignment
        # as later on when we specify > or <.
        # See https://docs.python.org/3/library/struct.html#byte-order-size-and-alignment
        if format == None:
            fmts = ('='+fmt for fmt in cls.pack_formats.values() if fmt != None)
            return struct.calcsize(max(fmts, key=struct.calcsize))
        return struct.calcsize('='+cls.pack_formats[format])

    def __init__(self, byte_order, address):
        assert byte_order in ['<', '>'], 'Invalid byte order "%s" supplied for %s' % (byte_order, self.__class__.__name__)
        self.byte_order = byte_order
        self.address = address

    def set_defaults(self):
        for field in self.defaults.keys():
            if not hasattr(self, field):
                setattr(self, field, self.defaults[field])
        if not hasattr(self, 'length'):
            setattr(self, 'length', self.size(self.format))

    def set_field(self, name, value):
        assert name in self.settable_fields, 'Invalid field name "%s" supplied for %s, %s is not set' % (name, self.__class__.__name__, name)
        setattr(self, name, value)

    def get_field(self, name):
        return getattr(self, name, None)

    def is_valid_format(self, format):
        return self.format in self.pack_formats \
            and self.pack_formats[self.format] != None \
            and self.unpack_formats[self.format] != None

    def decode(self, data):
        # For now, we ASS-U-ME 'Format' is two 8-bit values at the START of the data.
        # Just note that this is an ASSUMPTION and may change later...

        # Non-backward compatible change notice:
        # Change between major version 0 and 1 affected the type of the format.
        # Version 0 encoded the format as one single type which adds byte order dependence
        # between Major and Minor. Fortunately every usage had the same byte order.
        # Problem is averted by the order in which the format is stored.
        self.formatMinor, self.formatMajor = struct.unpack(self.byte_order + 'BB', data[:2])[:2]
        # Store format in the more common Major-Minor order
        self.format = ( self.formatMajor, self.formatMinor )
        # End of Non-backward compatible change notice

        assert self.is_valid_format(self.format), 'Invalid %s Format set (%d.%d)!' % (self.__class__.__name__, self.format[0], self.format[1])

        unpack_fmt = self.byte_order + self.unpack_formats[self.format]

        sub_data = data[:struct.calcsize(unpack_fmt)]
        values = struct.unpack(unpack_fmt, sub_data)
        for i, field in enumerate(self.unpack_fields[self.format]):
            setattr(self, field, values[i])


class CodeBlockHeader(DataStructure):
    """ Executable-Code-Block Header structure that replaces both BootHeader and
        AppHeader.
    """
    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 0, 4 ) : 'BBHLL BBHH BBH l',
        ( 1, 0 ) : 'BBHLLL BBH BbH HHHH HHHH HHHH HHHH %ds2b L' % (LABEL_LENGTH)
    }
    pack_fields = {
        ( 0, 4 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcLength',
                    'versionPatch', 'versionMajor', 'versionMinor', 'versionBuild',
                    'productFamily', 'defaultHWDescriptor', 'appType',
                    'codeStartOffset' ),
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                    'versionPatch', 'versionMajor', 'versionMinor',
                    'productFamily', 'FILL', 'appType',
                    'environmentCompatibility0', 'environmentCompatibility1', 'environmentCompatibility2', 'environmentCompatibility3',
                    'environmentCompatibility4', 'environmentCompatibility5', 'environmentCompatibility6', 'environmentCompatibility7',
                    'environmentCompatibility8', 'environmentCompatibility9', 'environmentCompatibility10', 'environmentCompatibility11',
                    'environmentCompatibility12', 'environmentCompatibility13', 'environmentCompatibility14', 'environmentCompatibility15',
                    'appPartNumberRaw', 'FILL', 'FILL',
                    'codeStartAddress' )
    }
    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 0, 4 ) : '2xHLL BBHH BBH l',
        ( 1, 0 ) : '2xHLLL BBH BxH HHHH HHHH HHHH HHHH %ds2x L' % (LABEL_LENGTH)
    }
    unpack_fields = {
        ( 0, 4 ) : ( 'length', 'crcValue', 'crcLength',
                     'versionPatch', 'versionMajor', 'versionMinor', 'versionBuild',
                     'productFamily', 'defaultHWDescriptor', 'appType',
                     'codeStartOffset' ),
        ( 1, 0 ) : ( 'length', 'crcValue','crcEndAddress', 'baseAddress',
                     'versionPatch', 'versionMajor', 'versionMinor',
                     'productFamily', 'appType',
                     'environmentCompatibility0', 'environmentCompatibility1', 'environmentCompatibility2', 'environmentCompatibility3',
                     'environmentCompatibility4', 'environmentCompatibility5', 'environmentCompatibility6', 'environmentCompatibility7',
                     'environmentCompatibility8', 'environmentCompatibility9', 'environmentCompatibility10', 'environmentCompatibility11',
                     'environmentCompatibility12', 'environmentCompatibility13', 'environmentCompatibility14', 'environmentCompatibility15',
                     'appPartNumberRaw',
                     'codeStartAddress' )
    }
    settable_fields = (
        'crcValue',
        'format',                                                  # Yes, 'format' IS over-ridable
        'appType', 'defaultHWDescriptor', 'productFamily' )        # PENDING:(WLF:) Are these actually over-ridable???
        # Other fields are NOT over-ridable
    defaults = {
        'appPartNumberRaw'            : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'appType'                     : HJTypes.AppType.Unknown.value,
        'crcValue'                    : 0xFFFFFFFF,
        'environmentCompatibility0'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility1'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility2'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility3'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility4'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility5'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility6'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility7'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility8'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility9'   : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility10'  : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility11'  : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility12'  : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility13'  : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility14'  : HJTypes.EnvironmentDescriptor.Unknown.value,
        'environmentCompatibility15'  : HJTypes.EnvironmentDescriptor.Unknown.value,
        'productFamily'               : HJTypes.ProductFamily.Unknown.value,
        'versionMajor'                : 0xFF,
        'versionMinor'                : 0xFFFF,
        'versionPatch'                : 0xFF,

        'codeStartOffset'             : None,                                                  # PENDING:(WLF:) Deprecated!!!
        'crcLength'                   : None,                                                  # PENDING:(WLF:) Deprecated!!!
        'defaultHWDescriptor'         : HJTypes.EnvironmentDescriptor.Unknown.value,    # PENDING:(NF:) Deprecated!!!
        'versionBuild'                : None,                                                  # PENDING:(NF:) Deprecated!!!
    }

    def __init__(self, byte_order, address=None, data=None, verify=False):
        super(self.__class__, self).__init__(byte_order, address)

        if data:
            self.decode(data, verify)
        else:
            self.format = self.DEFAULT_FORMAT
            self.formatMajor, self.formatMinor = self.format
            self.crcLength = self.size(self.format)
            self.baseAddress = address
            self.crcEndAddress = self.baseAddress + self.size(self.format)
            self.appPartNumber = str(self.defaults['appPartNumberRaw'], 'latin-1').rstrip('\x00')

        self.set_defaults()

    @classmethod
    def create_new(cls, fmt, byte_order, address, version, family, app, envCompatibility, partNumber, codeStartAddress, codeEndAddress):
        header = cls(byte_order, address, data=None, verify=False)
        header.format = fmt
        header.formatMajor, header.formatMinor = header.format
        # this only supports (1, 0) formats
        # if you ever need to create a new (0, 4) format add it here
        # and when there are new formats add it here too
        assert (header.format == (1, 0)), "Unsupported format"
        # header.length is set by 'DataStructure.set_defaults()', which is called by __init__()

        if version is not None:
            header.versionMajor = version.Major
            header.versionMinor = version.Minor
            header.versionPatch = version.Patch
        if family is not None:
            header.productFamily = family.value
        if app is not None:
            header.appType = app.value
        for i, env in enumerate(envCompatibility):
            if env is not None:
                setattr(header, "environmentCompatibility" + str(i), env.value)
        if partNumber is not None:
            header.appPartNumber = partNumber.rstrip('\x00')
        if codeStartAddress is not None:
            header.codeStartAddress = codeStartAddress
        else:
            header.codeStartAddress = 0x00
        if codeEndAddress is not None:
            header.crcEndAddress = codeEndAddress
            header.crcLength = header.crcEndAddress - header.codeStartAddress

        return header

    def set_field(self, name, value):
        cached = self.get_field(name)
        super(self.__class__, self).set_field(name, value)

        # Check for specific behaviours per field
        if name == 'format':
            self.formatMajor, self.formatMinor = self.format
            if self.is_valid_format(self.format):
                self.convert(cached)

    def is_valid(self, data):
        if self.pack_formats[self.format] is None:
            return False
        if self.length != self.__class__.size(self.format):
            return False
        # For now, we ASS-U-ME the CRC runs from byte [8] onwards.
        # Just note that this is an ASSUMPTION and may change later...
        # Also NOTE that for the Code Block Header, the CRC is over the
        # WHOLE CODE IMAGE!!! NOT just the header!!!
        # THIS WILL PROBABLY CAUSE MUCH WAILING AND GNASHING OF TEETH!!!
        if self.crcLength <= 8 and len(data) < self.crcLength:
            return False
        crc_test = CRC32.crc32stm(data[8:self.crcLength])
        return crc_test == self.crcValue

    def convert(self, formerFormat):
        formerFormatMajor, formerFormatMinor = formerFormat
        self.length = self.size(self.format)
        self.crcValue = self.defaults['crcValue']
        # For better or worse assume the new format does not change the crcLength
        # (is an issue only if the new format is of MUCH different size)

        if formerFormat == ( 0, 4 ) and self.format == ( 1, 0 ):
            self.baseAddress = self.address
            self.crcEndAddress = self.baseAddress + self.crcLength
            self.codeStartAddress = self.baseAddress + self.codeStartOffset
            self.environmentCompatibility0 = self.defaultHWDescriptor
            self.appPartNumber = str(self.appPartNumberRaw, 'latin-1').rstrip('\x00')

        elif formerFormat == ( 1, 0 ) and self.format == ( 0, 4 ):
            self.codeStartOffset = self.codeStartAddress - self.baseAddress
            self.defaultHWDescriptor = self.environmentCompatibility0

        elif formerFormat != self.format:
            assert False, 'Unsupported %s conversion from (%d.%d) to (%d.%d)!' \
                % (self.__class__.__name__, formerFormatMajor, formerFormatMinor, self.formatMajor, self.formatMinor)

    def decode(self, data, verify=False):
        super(self.__class__, self).decode(data)

        # Do our best to fix up the CRC addresses for the various formats...
        if self.format == ( 1, 0 ):
            self.crcLength = self.crcEndAddress - self.baseAddress
            self.appPartNumber = str(self.appPartNumberRaw, 'latin-1').rstrip('\x00')

        # PENDING:(WLF:) TODO!!! Also the as-yet-unknown Version bits...

        if verify:
            assert self.is_valid(data), 'Invalid %s data' % self.__class__.__name__

    def encode(self):
        assert len(self.appPartNumber) <= LABEL_LENGTH, 'Package Part Number too long - maximum of %d characters' % LABEL_LENGTH
        self.appPartNumberRaw = bytearray(self.appPartNumber + '\x00' * (LABEL_LENGTH - len(self.appPartNumber)), 'latin-1')

        pack_fmt = self.byte_order + self.pack_formats[self.format]
        # NOTE that Code-Block Header relies on CRC being calculated outside this class!!!
        # Fill it into the 'crcValue' attribute!
        args = [getattr(self, attr) for attr in self.pack_fields[self.format]]
        return struct.pack(pack_fmt, *args)


class PackageRecord(DataStructure):
    """ Package Record Data structure.
    """
    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLL L LHBB %ds2b' % (LABEL_LENGTH)
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                    'appCRC',
                    'versionBuild', 'versionSet', 'versionStage', 'versionPatch',
                    'packagePartNumberRaw', 'FILL', 'FILL' )
    }
    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLL L LHBB %ds2x' % (LABEL_LENGTH)
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'appCRC',
                     'versionBuild', 'versionSet', 'versionStage', 'versionPatch',
                     'packagePartNumberRaw' )
    }
    settable_fields = (
        'appCRC',
        'crcValue',
        'format',                                      # Yes, 'format' IS over-ridable
        'packagePartNumber',
        'versionBuild', 'versionSet', 'versionStage', 'versionPatch'
    )
    defaults = {
        'appCRC'               : 0xFFFFFFFF,
        'crcValue'             : 0xFFFFFFFF,
        'packagePartNumberRaw' : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'versionBuild'         : 0xFFFFFFFF,
        'versionSet'           : 0xFFFF,
        'versionStage'         : 0xFF,
        # NOTE that this is actually the 'PatchNotFitted' value
        'versionPatch'         : 0xFF
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super(self.__class__, self).__init__(byte_order, address)

        if data:
            self.decode(data, verify)
        else:
            self.format = self.DEFAULT_FORMAT
            self.formatMajor, self.formatMinor = self.format
            self.baseAddress = address
            self.crcEndAddress = self.baseAddress + self.size(self.format)
            self.packagePartNumber = str(PackageRecord.defaults['packagePartNumberRaw'], 'latin-1').rstrip('\x00')

        self.set_defaults()

    def set_field(self, name, value):
        cached = self.get_field(name)
        super(self.__class__, self).set_field(name, value)

        # Check for specific behaviours per field
        if name == 'format':
            self.formatMajor, self.formatMinor = self.format
            if self.is_valid_format(self.format):
                self.convert(cached)

    def is_valid(self, data):
        if self.pack_formats[self.format] is None:
            return False
        if self.length != self.__class__.size(self.format):
            return False
        # For now, we ASS-U-ME the CRC runs from byte [8] onwards.
        # Just note that this is an ASSUMPTION and may change later...
        crc_test = CRC32.crc32stm(data[8: self.crcEndAddress - self.baseAddress])
        return crc_test == self.crcValue

    def convert(self, formerFormat):
        # No other formats to convert to yet...
        # Once there is, implement as required...
        assert len(self.pack_formats) == 1, 'DANGER WILL ROBINSON!!! %s.convert() function needs to be implemented!!!' % self.__class__.__name__
        return

    def decode(self, data, verify=False):
        super(self.__class__, self).decode(data)

        self.crcLength = self.crcEndAddress - self.baseAddress
        self.packagePartNumber = str(self.packagePartNumberRaw, 'latin-1').rstrip('\x00')

        if verify:
            assert self.is_valid(data), 'Invalid %s data' % self.__class__.__name__

    def encode(self):
        assert len(self.packagePartNumber) <= LABEL_LENGTH, 'Package Part Number too long - maximum of %d characters' % LABEL_LENGTH
        self.packagePartNumberRaw = bytearray(self.packagePartNumber + '\x00' * (LABEL_LENGTH - len(self.packagePartNumber)), 'latin-1')

        pack_fmt = self.byte_order + self.pack_formats[self.format]
        temp = struct.pack(pack_fmt, *[getattr(self, attr) for attr in self.pack_fields[self.format]])
        # For now, we ASS-U-ME the CRC runs from byte [8] onwards
        # Just note that this is an ASSUMPTION and may change later...
        self.crcValue = CRC32.crc32stm(temp[8 : self.crcEndAddress - self.baseAddress])
        return struct.pack(pack_fmt, *[getattr(self, attr) for attr in self.pack_fields[self.format]])


class EnvironmentIdentityTable(DataStructure):
    """ Environment Identity Table structure.
        Used for identity related items programmed as part of the manufacturing
        process.
    """
    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 0, 2 ) : 'BBHLL LBB HBb %ds%ds%ds%ds 2b' % ((LABEL_LENGTH,) * 4),
        ( 1, 0 ) : 'BBHLLL LBBH HH %ds%ds%ds%ds%ds%ds B 3b' % ((LABEL_LENGTH,) * 6)
    }
    pack_fields = {
        ( 0, 2 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcLength',
                     'unitGUID_raw', 'productFamily', 'hwDescriptor',
                     'productionAppType', 'unitType', 'PACK',
                     'label1Raw', 'label2Raw', 'label3Raw', 'label4Raw',
                     'FILL', 'FILL' ),
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'unitGUID', 'productFamily', 'unitType', 'productionAppType',
                     'bootAppEnvironment', 'loadedAppEnvironment',
                     'unitPartNumberRaw', 'unitSerialNumberRaw', 'unitRevisionRaw',
                     'subAssemblyPartNumberRaw', 'subAssemblySerialNumberRaw', 'subAssemblyRevisionRaw',
                     'unitMaturity',
                     'FILL', 'FILL', 'FILL' )
    }
    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 0, 2 ) : '2xHLL LBB HBx %ds%ds%ds%ds 2x' % ((LABEL_LENGTH,) * 4),
        ( 1, 0 ) : '2xHLLL LBBH HH %ds%ds%ds%ds%ds%ds B 3x' % ((LABEL_LENGTH,) * 6)
    }
    unpack_fields = {
        ( 0, 2 ) : ( 'length', 'crcValue', 'crcLength',
                     'unitGUID28MSBJ', 'productFamily', 'hwDescriptor',
                     'productionAppType', 'unitType',
                     'label1Raw', 'label2Raw', 'label3Raw', 'label4Raw' ),
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'unitGUID', 'productFamily', 'unitType', 'productionAppType',
                     'bootAppEnvironment', 'loadedAppEnvironment',
                     'unitPartNumberRaw', 'unitSerialNumberRaw', 'unitRevisionRaw',
                     'subAssemblyPartNumberRaw', 'subAssemblySerialNumberRaw', 'subAssemblyRevisionRaw',
                     'unitMaturity' )
    }
    settable_fields = (
        'bootAppEnvironment',
        'loadedAppEnvironment',
        'format',                                                                         # Yes, 'format' IS over-ridable
        'productFamily',
        'productionAppType',
        'subAssemblyPartNumber', 'subAssemblySerialNumber', 'subAssemblyRevision',
        'unitGUID', 'unitPartNumber', 'unitRevision', 'unitSerialNumber', 'unitType',
        'unitMaturity',

        'hwDescriptor',                                                                   # PENDING:(NF:) Deprecated!!!
        'label1', 'label2', 'label3', 'label4',                                           # PENDING:(NF:) Deprecated!!!
    )
    defaults = {
        'bootAppEnvironment'         : HJTypes.EnvironmentDescriptor.Unknown.value,
        'crcValue'                   : 0xFFFFFFFF,
        'loadedAppEnvironment'       : HJTypes.EnvironmentDescriptor.Unknown.value,
        'productFamily'              : HJTypes.ProductFamily.Unknown.value,
        'productionAppType'          : HJTypes.AppType.Unknown.value,
        'subAssemblyPartNumberRaw'   : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'subAssemblyRevisionRaw'     : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'subAssemblySerialNumberRaw' : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'unitGUID'                   : 0x0FFFFFFF,
        'unitPartNumberRaw'          : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'unitRevisionRaw'            : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'unitSerialNumberRaw'        : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),
        'unitType'                   : HJTypes.UnitType.Unknown.value,
        'unitMaturity'               : HJTypes.UnitMaturity.Unknown.value,

        'hwDescriptor'               : HJTypes.EnvironmentDescriptor.Unknown.value,               # PENDING:(NF:) Deprecated!!!
        'label1Raw'                  : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),       # PENDING:(NF:) Deprecated!!!
        'label2Raw'                  : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),       # PENDING:(NF:) Deprecated!!!
        'label3Raw'                  : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),       # PENDING:(NF:) Deprecated!!!
        'label4Raw'                  : bytearray('\x00' * LABEL_LENGTH, 'latin-1'),       # PENDING:(NF:) Deprecated!!!
        'unitGUID28MSBJ'             : 0xFFFFFFF0,                                                 # PENDING:(NF:) Deprecated!!!
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super(self.__class__, self).__init__(byte_order, address)

        if data:
            self.decode(data, verify)
        else:
            self.format = self.DEFAULT_FORMAT
            self.formatMajor, self.formatMinor = self.format
            self.crcLength = self.size(self.format)
            self.baseAddress = address
            self.crcEndAddress = self.baseAddress + self.size(self.format)
            self.unitPartNumber = str(self.defaults['unitPartNumberRaw'], 'latin-1').rstrip('\x00')
            self.unitSerialNumber = str(self.defaults['unitSerialNumberRaw'], 'latin-1').rstrip('\x00')
            self.unitRevision = str(self.defaults['unitRevisionRaw'], 'latin-1').rstrip('\x00')
            self.subAssemblyPartNumber = str(self.defaults['subAssemblyPartNumberRaw'], 'latin-1').rstrip('\x00')
            self.subAssemblySerialNumber = str(self.defaults['subAssemblySerialNumberRaw'], 'latin-1').rstrip('\x00')
            self.subAssemblyRevision = str(self.defaults['subAssemblyRevisionRaw'], 'latin-1').rstrip('\x00')

        self.set_defaults()

    def set_field(self, name, value):
        cached = self.get_field(name)
        super(self.__class__, self).set_field(name, value)

        # Check for specific behaviours per field
        if name == 'format':
            self.formatMajor, self.formatMinor = self.format
            if self.is_valid_format(self.format):
                self.convert(cached)

    def is_valid(self, data):
        if self.pack_formats[self.format] is None:
            return False
        if self.length != self.__class__.size(self.format):
            return False
        # For now, we ASS-U-ME the CRC runs from byte [8] onwards.
        # Just note that this is an ASSUMPTION and may change later...
        if self.crcLength <= 8 and len(data) < self.crcLength:
            return False
        crc_test = CRC32.crc32stm(data[8:self.crcLength])
        return crc_test == self.crcValue

    def convert(self, formerFormat):
        formerFormatMajor, formerFormatMinor = formerFormat
        self.length = self.size(self.format)
        self.crcValue = self.defaults['crcValue']
        self.crcLength = self.length

        if formerFormat == ( 0, 4 ) and self.format == ( 1, 0 ):
            self.baseAddress = self.address
            self.crcEndAddress = self.baseAddress + self.crcLength
            self.bootAppEnvironment = self.defaultHWDescriptor
            self.loadedAppEnvironment = self.defaultHWDescriptor

            self.unitPartNumber = str(self.unitPartNumberRaw, 'latin-1').rstrip('\x00')
            self.unitSerialNumber = str(self.unitSerialNumberRaw, 'latin-1').rstrip('\x00')
            self.unitRevision = str(self.unitRevisionRaw, 'latin-1').rstrip('\x00')
            self.subAssemblyPartNumber = str(self.subAssemblyPartNumberRaw, 'latin-1').rstrip('\x00')
            self.subAssemblySerialNumber = str(self.subAssemblySerialNumberRaw, 'latin-1').rstrip('\x00')
            self.subAssemblyRevision = str(self.subAssemblyRevisionRaw, 'latin-1').rstrip('\x00')

        elif formerFormat == ( 1, 0 ) and self.format == ( 0, 4 ):
            self.label1 = str(self.label1Raw, 'latin-1').rstrip('\x00')
            self.label2 = str(self.label2Raw, 'latin-1').rstrip('\x00')
            self.label3 = str(self.label3Raw, 'latin-1').rstrip('\x00')
            self.label4 = str(self.label4Raw, 'latin-1').rstrip('\x00')
        else:
            assert False, 'Unsupported %s conversion from (%d.%d) to (%d.%d)!' % (self.__class__.__name__, formerFormatMajor, formerFormatMinor)

    def decode(self, data, verify=False):
        super(self.__class__, self).decode(data)

        # Do format specific adjustments
        if self.format == ( 0, 2 ):
            self.unitGUID = self.unitGUID28MSBJ >> 4
            self.label1 = str(self.label1Raw, 'latin-1').rstrip('\x00')
            self.label2 = str(self.label2Raw, 'latin-1').rstrip('\x00')
            self.label3 = str(self.label3Raw, 'latin-1').rstrip('\x00')
            self.label4 = str(self.label4Raw, 'latin-1').rstrip('\x00')

        elif self.format == ( 1, 0 ):
            self.crcLength = self.crcEndAddress - self.baseAddress
            self.unitPartNumber = str(self.unitPartNumberRaw, 'latin-1').rstrip('\x00')
            self.unitSerialNumber = str(self.unitSerialNumberRaw, 'latin-1').rstrip('\x00')
            self.unitRevision = str(self.unitRevisionRaw, 'latin-1').rstrip('\x00')
            self.subAssemblyPartNumber = str(self.subAssemblyPartNumberRaw, 'latin-1').rstrip('\x00')
            self.subAssemblySerialNumber = str(self.subAssemblySerialNumberRaw, 'latin-1').rstrip('\x00')
            self.subAssemblyRevision = str(self.subAssemblyRevisionRaw, 'latin-1').rstrip('\x00')

        if verify:
            assert self.is_valid(data), 'Invalid %s data' % self.__class__.__name__

    def encode(self):
        assert self.unitGUID <= ((1 << 28) - 1), 'GUID (0x%08X) too big - must fit in 28 bits' % self.unitGUID

        if self.format == ( 0, 2 ):
            assert len(self.label1) <= LABEL_LENGTH, 'label1 too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.label2) <= LABEL_LENGTH, 'label2 too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.label3) <= LABEL_LENGTH, 'label3 too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.label4) <= LABEL_LENGTH, 'label4 too long - maximum of %d characters' % LABEL_LENGTH

            self.unitGUID28MSBJ = self.unitGUID << 4
            self.label1Raw = bytearray(self.label1 + '\x00' * (LABEL_LENGTH - len(self.label1)), 'latin-1')
            self.label2Raw = bytearray(self.label2 + '\x00' * (LABEL_LENGTH - len(self.label2)), 'latin-1')
            self.label3Raw = bytearray(self.label3 + '\x00' * (LABEL_LENGTH - len(self.label3)), 'latin-1')
            self.label4Raw = bytearray(self.label4 + '\x00' * (LABEL_LENGTH - len(self.label4)), 'latin-1')

        elif self.format == ( 1, 0 ):
            assert len(self.unitPartNumber) <= LABEL_LENGTH, 'Unit Part Number too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.unitSerialNumber) <= LABEL_LENGTH, 'Unit Serial Number too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.unitRevision) <= LABEL_LENGTH, 'Unit Revision too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.subAssemblyPartNumber) <= LABEL_LENGTH, 'Sub Assembly Part Number too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.subAssemblySerialNumber) <= LABEL_LENGTH, 'Sub Assembly Serial Number too long - maximum of %d characters' % LABEL_LENGTH
            assert len(self.subAssemblyRevision) <= LABEL_LENGTH, 'Sub Assembly Revision too long - maximum of %d characters' % LABEL_LENGTH

            self.unitPartNumberRaw = bytearray(self.unitPartNumber + '\x00' * (LABEL_LENGTH - len(self.unitPartNumber)), 'latin-1')
            self.unitSerialNumberRaw = bytearray(self.unitSerialNumber + '\x00' * (LABEL_LENGTH - len(self.unitSerialNumber)), 'latin-1')
            self.unitRevisionRaw = bytearray(self.unitRevision + '\x00' * (LABEL_LENGTH - len(self.unitRevision)), 'latin-1')
            self.subAssemblyPartNumberRaw = bytearray(self.subAssemblyPartNumber + '\x00' * (LABEL_LENGTH - len(self.subAssemblyPartNumber)), 'latin-1')
            self.subAssemblySerialNumberRaw = bytearray(self.subAssemblySerialNumber + '\x00' * (LABEL_LENGTH - len(self.subAssemblySerialNumber)), 'latin-1')
            self.subAssemblyRevisionRaw = bytearray(self.subAssemblyRevision + '\x00' * (LABEL_LENGTH - len(self.subAssemblyRevision)), 'latin-1')

        pack_fmt = self.byte_order + self.pack_formats[self.format]
        temp = struct.pack(pack_fmt, *[getattr(self, attr) for attr in self.pack_fields[self.format]])
        # For now, we ASS-U-ME the CRC runs from byte [8] onwards.
        # Just note that this is an ASSUMPTION and may change later...
        self.crcValue = CRC32.crc32stm(temp[8:self.crcLength])
        return struct.pack(pack_fmt, *[getattr(self, attr) for attr in self.pack_fields[self.format]])

class VersionExtendedData(DataStructure):
    """ Extended Version Data structure.
    """
    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = { ( 1, 0 ) : ('4L')}
    pack_fields = { ( 1, 0 ) : ('versionStage', "nversionStage",
                                'versionBuild', "nversionBuild"
                                )
                  }
    unpack_formats = { ( 1, 0 ) : ('4L')}
    unpack_fields = { ( 1, 0 ) : ('versionStage', "nversionStage",
                                  'versionBuild', "nversionBuild"
                                )
                  }
    settable_fields = (
        'versionBuild',
        'versionStage',
    )
    defaults = {
        'versionBuild'         : 0xFFFFFFFF,
        'versionStage'         : 0xFF,
        'nversionBuild'        : 0x00000000,
        'nversionStage'        : 0x00,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super(self.__class__, self).__init__(byte_order, address)

        if data:
            self.decode(data, verify)
        else:
            self.format = self.DEFAULT_FORMAT
            self.set_defaults()

    @classmethod
    def create_new(cls, byte_order, address, versionBuild, versionStage):
        header = cls(byte_order, address, data=None, verify=False)
        header.set_field("versionBuild", versionBuild)
        header.set_field("versionStage", versionStage)
        return header

    def set_field(self, name, value):
        cached = self.get_field(name)
        super(self.__class__, self).set_field(name, value)

        # Check for specific behaviours per field
        # note: the python ~ operator will cause it to interpret the number as a signed value
        # so we need to force it to 32 bit unsigned using i & 0xffffffff
        if name == 'versionBuild':
            self.nversionBuild = (~value) & 0xffffffff
        if name == 'versionStage':
            self.nversionStage = (~value) & 0xffffffff

    def is_valid(self, data):
        return ((~self.versionBuild) & 0xffffffff == self.nversionBuild) and \
                ((~self.versionStage) & 0xffffffff == self.nversionStage)

    def convert(self, formerFormat):
        # No other formats to convert to yet...
        # Once there is, implement as required...
        assert len(self.pack_formats) == 1, 'DANGER WILL ROBINSON!!! %s.convert() function needs to be implemented!!!' % self.__class__.__name__
        return

    def decode(self, data, verify=False):
        # we do not use the super's decode as we have no format! Always use default
        self.format = self.DEFAULT_FORMAT
        unpack_fmt = self.byte_order + self.unpack_formats[self.format]

        sub_data = data[:struct.calcsize(unpack_fmt)]
        values = struct.unpack(unpack_fmt, sub_data)
        for i, field in enumerate(self.unpack_fields[self.format]):
            setattr(self, field, values[i])

        if verify:
            assert self.is_valid(data), 'Invalid %s data' % self.__class__.__name__

    def encode(self):
        pack_fmt = self.byte_order + self.pack_formats[self.format]
        # For now, we ASS-U-ME the CRC runs from byte [8] onwards
        # Just note that this is an ASSUMPTION and may change later...
        attrs = [getattr(self, attr) for attr in self.pack_fields[self.format]]
        return struct.pack(pack_fmt, *attrs)
