# NOTE: Check the C# and C++ implementations when there is a functional change or a bug fix.
class Unpacker:
    """
    A class for reading data from a byte buffer at the bit level.

    This class deserializes data that was serialized by the Packer class.
    """

    def __init__(self, data: bytes):
        """
        Initializes the Unpacker with the byte data to be read.
        """
        # Make sure data is bytearray
        if not isinstance(data, (bytes, bytearray)):
            data = bytearray(data)

        self._data = data
        # Length in bytes
        self._length = len(data)
        # Current position in BITS
        self._index = 0

    def get(self, nbits: int) -> int:
        """
        Unpacks an integer value from the buffer using a specific number of bits.
        This is the core bit-unpacking method.

        Same as TestBasic from TestUnpacker.cpp:
        >>> data = bytes([1, 2, 3, 4, 5])
        >>> un = Unpacker(data)
        >>> un.get(8)
        1
        >>> un.get(8)
        2
        >>> un.get(8)
        3
        >>> un.get(8)
        4
        >>> un.get(8)
        5

        Same as TestOdd from TestUnpacker.cpp:
        >>> data = bytes([1, 2, 3, 4, 5, 0, 7])
        >>> un = Unpacker(data)
        >>> un.get(3)
        1
        >>> un.get(5)
        0
        >>> un.get(11)
        770
        >>> un.get(8)
        128
        >>> un.get(4)
        0
        >>> un.get(15)
        10
        >>> un.get(10)
        28

        Same as TestOptimal from TestUnpacker.cpp:
        >>> data = bytes([1, 2, 3, 4, 5, 6, 7, 8, 9, 10])
        >>> un = Unpacker(data)
        >>> hex(un.get(8))
        '0x1'
        >>> hex(un.get(16))
        '0x302'
        >>> hex(un.get(24))
        '0x60504'
        >>> hex(un.get(32))
        '0xa090807'

        Same as TestShifted from TestUnpacker.cpp:
        >>> data = bytes([0x12, 0x34, 0x56, 0x78])
        >>> un = Unpacker(data)
        >>> hex(un.get(4))
        '0x2'
        >>> hex(un.get(4))
        '0x1'
        >>> hex(un.get(4))
        '0x4'
        >>> hex(un.get(8))
        '0x63'
        >>> hex(un.get(8))
        '0x85'
        >>> un.rewind()
        >>> hex(un.get(4))
        '0x2'
        >>> hex(un.get(16))
        '0x6341'

        Same as TestLongVarious/TestLong64 from TestUnpacker.cpp:
        >>> data = bytes([0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0])
        >>> un = Unpacker(data)
        >>> hex(un.get(48))
        '0xbc9a78563412'
        >>> un.rewind()
        >>> hex(un.get(64))
        '0xf0debc9a78563412'

        Tests for out-of-bounds read:
        >>> data = bytes([0x55, 0xAA, 0x00])
        >>> un = Unpacker(data)
        >>> hex(un.get(16))
        '0xaa55'
        >>> un.get(9)
        Traceback (most recent call last):
        ...
        IndexError: Not enough bits left in buffer to read. Unpacking to 25 bits. Capacity is 24 bits.
        """
        assert nbits > 0, "Number of bits to get must be positive."
        if self._index + nbits > self._length * 8:
            raise IndexError(f"Not enough bits left in buffer to read. Unpacking to {self._index + nbits} bits. Capacity is {self._length * 8} bits.")

        # Combine all bytes into one big integer
        value = int.from_bytes(self._data, 'little')
        # Shift right to discard earlier bits, mask out the rest
        start = self._index
        self._index += nbits
        return (value >> start) & ((1 << nbits) - 1)

    def get_range(self, count: int) -> bytes:
        """
        Reads a range of bytes directly from the buffer.
        The unpacker must be byte-aligned before calling this.

        Same as TestRange from TestUnpacker.cpp:
        >>> data = b'Bugger!\\0'
        >>> un = Unpacker(data)
        >>> un.get_range(8)
        b'Bugger!\\x00'
        """
        assert self._index % 8 == 0, "Unpacker must be byte-aligned to get a range."

        start_byte = self._index // 8
        if start_byte + count > self._length:
            raise IndexError(f"Not enough bytes left in buffer to read range. Unpacking to {start_byte + count} bytes. Capacity is {self._length} bytes.")

        end_byte = start_byte + count
        result = self._data[start_byte:end_byte]
        self._index += count * 8
        return result

    def skip(self, nbits: int):
        """Skips a specified number of bits."""
        if self._index + nbits > self._length * 8:
            raise IndexError("Cannot skip past the end of the buffer.")
        self._index += nbits

    def skip_to_boundary(self):
        """
        Aligns the unpacker to the next full byte boundary.

        Same as TestSkipToBoundary from TestUnpacker.cpp:
        >>> data = bytes([0xF8, 0x00, 0xFE])
        >>> un = Unpacker(data)
        >>> hex(un.get(3))
        '0x0'
        >>> un.skip_to_boundary()
        >>> hex(un.get(8))
        '0x0'
        >>> un.skip_to_boundary() # Already aligned, should not move
        >>> hex(un.get(8))
        '0xfe'
        """
        next_index = ((self._index + 7) // 8) * 8
        if next_index > self._length * 8:
            # Go to the end if skipping passes it
            self._index = self._length * 8
        else:
            self._index = next_index

    def rewind(self):
        """
        Resets the unpacker's position to the beginning of the buffer.

        Same as TestRewind from TestUnpacker.cpp:
        >>> data = bytes([1, 2, 3, 4, 5])
        >>> un = Unpacker(data)
        >>> hex(un.get(8))
        '0x1'
        >>> hex(un.get(16))
        '0x302'
        >>> un.rewind()
        >>> hex(un.get(24))
        '0x30201'
        """
        self._index = 0

    @property
    def remaining_bytes(self) -> int:
        """
        Returns the number of full bytes remaining to be read.

        Same as TestRemaining from TestUnpacker.cpp:
        >>> data = bytes([0x12, 0x34, 0x56, 0x78])
        >>> un = Unpacker(data)
        >>> un.remaining_bytes
        4
        >>> un.skip(9)
        >>> un.remaining_bytes
        3
        """
        return self._length - (self._index // 8)

    @property
    def remaining_bits(self) -> int:
        """
        Returns the total number of bits remaining to be read.

        Same as TestRemaining from TestUnpacker.cpp:
        >>> data = bytes([0x12, 0x34, 0x56, 0x78])
        >>> un = Unpacker(data)
        >>> un.remaining_bits
        32
        >>> un.skip(8)
        >>> un.remaining_bits
        24
        >>> un.skip(16)
        >>> un.remaining_bits
        8
        >>> un.skip(3)
        >>> un.remaining_bits
        5
        """
        return (self._length * 8) - self._index

    def peek_bytes(self) -> memoryview:
        """
        Returns a memoryview of the data from the current position to the end,
        without advancing the index. The unpacker must be byte-aligned.

        Same as TestPeek from TestUnpacker.cpp:
        >>> data = bytes([0x12, 0x34, 0x56, 0x78])
        >>> un = Unpacker(data)
        >>> un.peek_bytes().tobytes()
        b'\\x124Vx'
        >>> un.skip(8)
        >>> un.peek_bytes().tobytes()
        b'4Vx'
        >>> un.skip(16)
        >>> un.peek_bytes().tobytes()
        b'x'
        """
        assert self._index % 8 == 0, "Unpacker must be byte-aligned to peek."
        start_byte = self._index // 8
        return memoryview(self._data)[start_byte:]

if __name__ == "__main__":
    import doctest
    doctest.testmod()