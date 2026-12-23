"""binary file writing and reading. Use for .imx and .tgz files"""
import array

class MemReader(object):
    """Reads a binary format file into a buffer

    @ivar mem:     Contains the data after the read.
    """
    def __init__(self, offset=0, length=1048576, fill=0xFF):
        """ Init a new MemReader instance. `offset` is the first offset
            to start caring about, or None to use the first address in
            the binary file. `length` is the maximum number of data bytes
            you can have after given offset. """
        self.offset = offset
        self.highest = 0
        self.mem = array.array('B', bytes(B'\xFF') * length)

    def read(self, file):
        self.mem = None
        # file must be readable and seekable
        # file must be opened with 'b'
        if hasattr(file, 'read') and hasattr(file, 'seek'):
            self.file = file
            self.file.seek(self.offset)
            # this list comprehension is important: it will turn
            # the byte literal b'\x00\x00PACKAGE IN' to
            # [0, 0, 80, 65, 67, 75, 65, 71, 69, 32, 73, 78]
            # which matches what you get with the ihex reader
            self.mem = array.array('B', [b for b in file.read()])
            print("Loaded ", round(len(self.mem) / (1024 * 1024), 2), "MB")
            file.close()
        if self.mem is None:
            self.highest = 0
        else:
            self.highest = len(self.mem) - 1

    def write(self, data, offset=0):
        """ Write the bytes from `data` into the buffer, starting at `offset`
            The buffer will be extended if necessary. """
        self.mem[offset:offset+len(data)] = array.array('B', data)
        if self.highest < offset+len(data):
            self.highest = offset+len(data)

    def __repr__(self, classname='MemReader'):
        size = 0
        if self.mem is not None:
            size = len(self.mem)
        return '%s<offset=0x%X, highest=%d, len(mem)=%d>' % \
            (classname, self.offset, self.highest, size)

    __str__ = __repr__

def write(out, address, data):
    """ Write out a blob of data in binary format to a file.

    @param out:     The file or stream to write to.
    @param address: The base address to write the data at.
    @param data:    A blob that will produce a valid iterable of bytes from bytearray(data).
    """
    out.seek(address)
    out.write(data)
    out.close()


class MemWriter(object):
    """ Writes a binary file from memory to a file. """

    def __init__(self, reader=None):
        """ Init a new MemWriter object. Use this either from a MemReader
            object you've already read in, or leave reader=None to create
            an empty MemReader(). """
        if reader is None:
            reader = MemReader()
        self.reader = reader

    def write(self, file):
        """ Write contents of this MemWriter to given file-like object.
            file must be opened with 'b'
        """
        write(file, self.reader.offset, self.reader.mem.tobytes())

    def __repr__(self):
        return self.reader.__str__('MemWriter')

    __str__ = __repr__


if __name__ == '__main__':
    import doctest
    doctest.testmod()
    # Example usage: may be used for testing this class
    pattern = b"PACKAGE INFO RECORD\n"
    zeros = b'\x00'*(1024 - len(pattern))
    pattern += zeros

    fp = open(".\\test\\man_uboot.imx", 'rb')
    r = MemReader()
    r.read(fp)
    fp.close()

    start = bytearray(r.mem).find(pattern)
    if start == -1:
        print("not found")
    else:
        of = open(".\\test\\man_uboot_copy.imx", "wb")
        w = MemWriter(r)
        i = 0
        for c in b"INFO RECORD WAS HERE":
            w.reader.mem[start + i] = c
            i += 1
        w.write(of)
        of.close()