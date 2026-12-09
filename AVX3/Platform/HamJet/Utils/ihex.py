""" Intel hex file reading and writing. """

import sys
import string
import array
import struct
from functools import reduce

class Reader:
    def read(self, lines):
        if hasattr(lines, 'readlines'):
            # Read in the lines if it's a file-like object.
            lines = lines.readlines()

        lines = list(map(str.strip, lines))
        extended = 0

        for line in lines:
            if not line.startswith(':') or len(line) < 10:
                raise Exception('Invalid line "%s"' % line)

            count = line[1:1+2]
            address = line[3:3+4]
            typ = line[7:7+2]
            body = line[9:-2]
            chk = line[-2:]

            if typ == '01':
                # Termination, fine
                self.on_end()
            elif typ == '03':
                # Start address record. Set "instruction pointer".
                assert len(body) == 8
                self.cs = int(body[:4], 16)
                self.ip = int(body[4:], 16)
            elif typ == '05':
                # Extended 32-bit start address record. Set "instruction pointer".
                assert len(body) == 8
                self.eip = int(body, 16)
            elif typ == '02':
                # Segment style extended address record
                assert len(body) == 4, 'Invalid extended segment address in %s' % line
                extended = int(body, 16) * 16
            elif typ == '04':
                # HEX386 linear address record
                assert len(body) == 4, 'Invalid extended linear address in %s' % line
                extended = 0x10000 * int(body, 16)
            elif typ == '00':
                addr = int(address, 16) + extended
                data = reduce(lambda x, y: x + y, [chr(int(body[x:x+2], 16)) for x in range(0, len(body), 2)])
                self.on_data(addr, data)
            else:
                raise Exception('Unsupported type %s' % typ)

    def on_data(self, addr, data):
        print('%6.6X %s' % (addr, repr(data)))

    def on_end(self):
        pass


class MemReader(Reader):
    """Reads an Intel Hex format file into a buffer

    @ivar mem:     Contains the data after the read.
    @ivar highest: The highest address seen while reading.  The buffer
     will be longer than this.
    """
    def __init__(self, offset=0, length=1048576, fill=0xFF):
        """ Init a new MemReader instance. `offset` is the first offset
            to start caring about, or None to use the first address in
            the hex file. `length` is the maximum number of data bytes
            you can have after given offset. """
        self.offset = offset
        self.highest = 0
        self.mem = array.array('B', bytes(B'\xFF') * length)

    def on_data(self, addr, data):
        if self.offset is None:
            self.offset = addr
        if addr >= self.offset:
            addr -= self.offset

            required_length = addr + len(data)
            mem_length = len(self.mem)
            if required_length > mem_length:
                # mem buffer is too small, try extending it
                self.mem.extend( array.array('B', bytes(B'\xFF') * ( required_length - mem_length ) ) )

            for ch in data:
                self.mem[addr] = ord(ch)
                addr += 1

            self.highest = max(addr, self.highest)

    def write(self, data, offset=0):
        """ Write the bytes from `data` into the buffer, starting at `offset`
            The buffer will be extended if necessary. """
        self.mem[offset:offset+len(data)] = array.array('B', data)
        if self.highest < offset+len(data):
            self.highest = offset+len(data)

    def __repr__(self, classname='MemReader'):
        return '%s<offset=0x%X, highest=%d, len(mem)=%d>' % \
            (classname, self.offset, self.highest, len(self.mem))

    __str__ = __repr__


def write(out, address, data, maxlen = 32, typ = 0):
    """ Write out a blob of data in Intel Hex format to a file. Only supports
        16-bit addresses.

    @param out:     The file or stream to write to.
    @param address: The base address to write the data at.
    @param data:    A string containing the data to write.
    @param maxlen:  The number of bytes per line to write.
    """
    for i in range(0, len(data), maxlen):
        chunk = data[i:i+maxlen]
        assert len(chunk) <= maxlen
        assert address + i + len(chunk) <= 0x10000, 'address=%d, i=%d, len(chunk)=%d' % \
            (address, i, len(chunk))

        bytes = reduce(lambda x, y: x + y, ['%2.2X' % x for x in chunk])

        chk = len(chunk) + ((address + i) >> 8) + ((address + i) & 0xFF) + typ

        for j in range(0, len(bytes), 2):
            chk += int(bytes[j:j+2], 16)

        out.write(':%2.2X%4.4X%2.2X%s%2.2X\n' % (len(chunk), address + i, typ, bytes, (-chk) & 0xFF))


class MemWriter(object):
    """ Writes an Intel Hex file from memory to a file. """

    def __init__(self, reader=None, maxlen=16):
        """ Init a new MemWriter object. Use this either from a MemReader
            object you've already read in, or leave reader=None to create
            an empty MemReader(). """
        if reader is None:
            reader = MemReader()
        self.reader = reader
        self.maxlen = maxlen

    def write_extended_addr(self, file, addr_high):
        data = bytes( ((addr_high >> 8), (addr_high & 0xFF)) )
        write(file, 0, data, typ=4)

    def write_eof(self, file):
        file.write(':00000001FF\n')

    def write_ip(self, file):
        if hasattr(self.reader, 'ip'):
            data = bytes( ((self.reader.cs >> 8), (self.reader.cs & 0xFF),
                        (self.reader.ip >> 8), (self.reader.ip & 0xFF)) )
            write(file, 0, data, typ=3)
        elif hasattr(self.reader, 'eip'):
            data = bytes( ((self.reader.eip >> 24), ((self.reader.eip >> 16) & 0xFF),
                        ((self.reader.eip >> 8) & 0xFF), (self.reader.eip & 0xFF)) )
            write(file, 0, data, typ=5)

    def write(self, file):
        """ Write contents of this MemWriter to given file-like object. """
        addr = self.reader.offset
        last_addr_high = -1
        start = 0

        self.write_ip(file)

        while start < self.reader.highest:
            end = (self.reader.offset + start + 0x10000) & 0xFFFF0000
            end = min(end, self.reader.offset + self.reader.highest)
            end -= self.reader.offset
            chunk = self.reader.mem[start:end].tobytes()

            addr_high = addr >> 16

            if addr_high and last_addr_high != addr_high:
                self.write_extended_addr(file, addr_high)
                last_addr_high = addr_high

            write(file, addr & 0xFFFF, chunk, maxlen=self.maxlen)

            start += len(chunk)
            addr += len(chunk)

        self.write_eof(file)

    def __repr__(self):
        return self.reader.__str__('MemWriter')

    __str__ = __repr__


if __name__ == '__main__':
    import doctest
    doctest.testmod()
