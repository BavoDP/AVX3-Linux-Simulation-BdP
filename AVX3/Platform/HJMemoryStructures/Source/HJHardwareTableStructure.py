""" Base Data Structure for HJMemoryStructures Hardware Table Memory Structures.
"""

import struct
from HamJet.Memory.Structures import DataStructure
from HamJet.Utils import CRC32


class HJHardwareTableStructure(DataStructure):
    def __init__(self, byte_order, address, data, verify):
        super().__init__(byte_order, address)
        if data:
            self.decode(data, verify)
        else:
            self.format = self.DEFAULT_FORMAT
            self.formatMajor, self.formatMinor = self.format
            self.baseAddress = address
            self.crcEndAddress = self.baseAddress + self.size(self.format)
        self.set_defaults()


    def set_field(self, name, value):
        cached = self.get_field(name)
        super().set_field(name, value)
        # Check for specific behaviours per field
        if name == 'format':
            self.formatMajor, self.formatMinor = self.format
            if self.is_valid_format(self.format) and self.format != cached:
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
        self.length = self.size(self.format)
        self.crcValue = self.defaults['crcValue']
        self.crcEndAddress = self.baseAddress + self.size(self.format)
        # PENDING:(WLF:) AFAIK - this should be all good - it Should-Just-Work(TM) - at least in 90% of cases...
        # AFAIK we have NEVER used this for H/W Tables - And if we ever do, we will need to come up with a very clever way of generating it...
        # PENDING:(WLF:) The BIUmain had a special version of this - HTF WOULD WE GENERATE THIS???


    def decode(self, data, verify=False):
        super().decode(data)

        self.crcLength = self.crcEndAddress - self.baseAddress
        if verify:
            assert self.is_valid(data), 'Invalid %s data' % self.__class__.__name__


    def encode(self):
        pack_fmt = self.byte_order + self.pack_formats[self.format]
        # Check pack_formats are correctly aligned.
        # self.size(format) returns the size of fmt without fixing any alignment issues.
        # Calling struct.calcsize(pack_format) directly without a byte-order/alignment specified
        # defaults to the "@" option which will add pad bytes to properly align the struct
        # following the C compiler rules - i.e. that bytes can start at any address,
        # 2-byte shorts can only start on even addresses etc, which is the same as
        # what we need in embedded land. If these two are different, additional pad bytes must be added.
        assert (self.size(self.format) == struct.calcsize(self.pack_formats[self.format])), \
            "Alignment error in pack_format {}".format(self.pack_formats[self.format])

        temp = struct.pack(pack_fmt, *[getattr(self, attr) for attr in self.pack_fields[self.format]])
        # For now, we ASS-U-ME the CRC runs from byte [8] onwards
        # Just note that this is an ASSUMPTION and may change later...
        self.crcValue = CRC32.crc32stm(temp[8 : self.crcEndAddress - self.baseAddress])
        return struct.pack(pack_fmt, *[getattr(self, attr) for attr in self.pack_fields[self.format]])

