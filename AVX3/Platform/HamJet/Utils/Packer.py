# NOTE: Check the C# and C++ implementations when there is a functional change or a bug fix.
class Packer:
    """
    A class for packing data into a byte buffer at the bit level.
    """

    def __init__(self, capacity: int):
        """
        Initializes the Packer.
        Args:
            capacity: The maximum number of bytes the buffer can hold.
        """
        if not isinstance(capacity, int) or capacity <= 0:
            raise ValueError("Capacity must be a positive integer.")

        self._buffer = bytearray(capacity)
        self._capacity = capacity
        # Current position in BITS
        self._index = 0

    def add(self, data: int, nbits: int):
        """
        Packs an integer value into the buffer using a specific number of bits.
        This is the core bit-packing method.

        Same as TestAdd from TestPacker.cpp:
        >>> p = Packer(20)
        >>> p.add(0x55, 8)
        >>> hex(p._buffer[0])
        '0x55'

        Same as TestAddUint16 from TestPacker.cpp:
        >>> p = Packer(20)
        >>> p.add(0x55aa, 16)
        >>> hex(p._buffer[1])
        '0x55'
        >>> hex(p._buffer[0])
        '0xaa'
        >>> p.add(0x33, 8)
        >>> p.add(0xabba, 16)
        >>> hex(p._buffer[2])
        '0x33'
        >>> hex(p._buffer[3])
        '0xba'
        >>> hex(p._buffer[4])
        '0xab'

        Same as TestAddNibble from TestPacker.cpp:
        >>> p = Packer(20)
        >>> p.add(0x1234, 16)
        >>> p.add(0xf7, 4)
        >>> hex(p._buffer[0])
        '0x34'
        >>> hex(p._buffer[1])
        '0x12'
        >>> hex(p._buffer[2])
        '0x7'
        >>> p.add(0xf3, 4)
        >>> hex(p._buffer[2])
        '0x37'

        Same as TestSpan from TestPacker.cpp (data spanning bytes):
        >>> p = Packer(20)
        >>> p.add(0xf7, 4)
        >>> hex(p._buffer[0])
        '0x7'
        >>> p.add(0x1234, 16)
        >>> hex(p._buffer[0])
        '0x47'
        >>> hex(p._buffer[1])
        '0x23'
        >>> hex(p._buffer[2])
        '0x1'

        Same as TestAddLong from TestPacker.cpp (non-standard bit lengths):
        >>> p = Packer(20)
        >>> p.add(0xaa1234, 24)
        >>> p.size
        3
        >>> hex(p._buffer[0])
        '0x34'
        >>> hex(p._buffer[1])
        '0x12'
        >>> hex(p._buffer[2])
        '0xaa'
        >>> p.add(0x567890abcdef01, 56)
        >>> p.size
        10
        >>> hex(p._buffer[3])
        '0x1'
        >>> hex(p._buffer[4])
        '0xef'
        >>> hex(p._buffer[5])
        '0xcd'
        >>> hex(p._buffer[6])
        '0xab'
        >>> hex(p._buffer[7])
        '0x90'
        >>> hex(p._buffer[8])
        '0x78'
        >>> hex(p._buffer[9])
        '0x56'
        """
        assert nbits > 0, "Number of bits to add must be positive."

        # Convert current buffer to int
        value = int.from_bytes(self._buffer, 'little')

        # Mask the incoming data to nbits, then insert it at the current index
        mask = (1 << nbits) - 1
        value |= (data & mask) << self._index

        # Write back into buffer
        self._buffer[:] = value.to_bytes(self._capacity, 'little')

        self._index += nbits

    def add_range(self, data: bytes):
        """
        Copies a range of bytes directly into the buffer.
        The packer must be byte-aligned before calling this.

        Same as TestAddRange from TestPacker.cpp:
        >>> p = Packer(20)
        >>> data = 'Bugger!\\0'
        >>> data_bytes = data.encode("ascii")
        >>> p.add_range(data_bytes)
        >>> p.get_bytes()
        b'Bugger!\\x00'

        Tests assertion for non-byte-aligned access:
        >>> p = Packer(20)
        >>> p.add(0, 5)
        >>> p.add_range(b'fail')
        Traceback (most recent call last):
        ...
        AssertionError: Packer must be byte-aligned to add a range.

        Tests for buffer overflow:
        >>> p = Packer(5)
        >>> p.add_range(b'this is too long')
        Traceback (most recent call last):
        ...
        IndexError: Packer buffer overflow. Packing to 16 bytes. Capacity is 5 bytes.
        """
        assert self._index % 8 == 0, "Packer must be byte-aligned to add a range."

        start_byte = self._index // 8
        count = len(data)

        if start_byte + count > self._capacity:
            raise IndexError(f"Packer buffer overflow. Packing to {start_byte + count} bytes. Capacity is {self._capacity} bytes.")

        self._buffer[start_byte : start_byte + count] = data
        self._index += count * 8

    def skip(self, nbits: int):
        """
        Skips a number of bits, filling them with 1s.
        Same as TestSkip from TestPacker.cpp:
        >>> p = Packer(20)
        >>> p.add(0x12, 4)
        >>> p.skip(8)
        >>> p.add(0x37, 4)
        >>> hex(p._buffer[0])
        '0xf2'
        >>> hex(p._buffer[1])
        '0x7f'
        >>> p.add(0x2a, 4)
        >>> p.skip(40)
        >>> p.add(0x2b, 4)
        >>> p.get_bytes()
        b'\\xf2\\x7f\\xfa\\xff\\xff\\xff\\xff\\xbf'
        """

        if nbits <= 0:
            return
        # Create a mask of `nbits` ones: (1 << nbits) - 1
        mask = (1 << nbits) - 1
        self.add(mask, nbits)

    def skip_to_boundary(self):
        """
        Aligns the packer to the next full byte boundary, filling with 1s.

        Same as TestSkipToBoundary from TestPacker.cpp:
        >>> p = Packer(20)
        >>> p.add(0, 3)
        >>> p.skip_to_boundary()
        >>> p.add(0, 9)
        >>> p.skip_to_boundary()
        >>> p.size
        3
        >>> hex(p._buffer[0])
        '0xf8'
        >>> hex(p._buffer[1])
        '0x0'
        >>> hex(p._buffer[2])
        '0xfe'

        Same as TestSkipToBoundary2 from TestPacker.cpp (already aligned):
        >>> p = Packer(20)
        >>> p.add(0x55, 8)
        >>> p.skip_to_boundary()
        >>> p.add(0xaa, 8)
        >>> p.skip_to_boundary()
        >>> p.size
        2
        >>> p.get_bytes()
        b'U\\xaa'
        """
        bits_to_align = (8 - (self._index % 8)) % 8
        if bits_to_align > 0:
            self.skip(bits_to_align)

    def rewind(self):
        """Resets the packer's position to the beginning of the buffer."""
        self._index = 0

    @property
    def size(self) -> int:
        """
        Returns the current size of the packed data in bytes, rounded up.
        Same as Test Size from TestPacker.cpp:
        >>> p = Packer(20)
        >>> p.size
        0
        >>> p.skip(1)
        >>> p.size
        1
        >>> p.skip(7)
        >>> p.size
        1
        >>> p.skip(1)
        >>> p.size
        2
        """
        return (self._index + 7) // 8

    def get_bytes(self) -> bytes:
        """Returns the packed data as a 'bytes' object."""
        return bytes(self._buffer[:self.size])

if __name__ == "__main__":
    import doctest
    doctest.testmod()