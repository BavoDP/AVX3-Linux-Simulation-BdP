r"""Various forms of 32-bit CRC generation (iSCSI; STM32)
   The generator functions are designed to have the exact same interface
   as the original CRC-16 ones (in "CWFHLib\Tools\crc16.py")
"""

import array
from fastcrc import crc32

SEED = 0xFFFFFFFF

def crc32stm(data, warn_on_data_length_not_multiple_of_32bits =True, crc =SEED):
    """STM32-based CRC. Uses 0x04C11DB7 for the polynomial.
    This is identical to the MPEG2 standard CRC.

    >>> import array
    >>> data = (0x67, 0x45, 0x23, 0x01)
    >>> test = array.array('B', data)
    >>> print('0x%08X' % crc32stm(test))
    0xC664BEAD

    >>> data = (0x80, 0x00, 0x00, 0x01)
    >>> test = array.array('B', data)
    >>> print('0x%08X' % crc32stm(test))
    0x6523FDD1

    >>> data = B"---Ride the Lightning---"
    >>> test = array.array('B', data)
    >>> print('0x%08X' % crc32stm(test))
    0x16C3AA26

    >>> data = (1, 2, 3, 4, 5, 6)
    >>> test = array.array('B', data)
    >>> print('0x%08X' % crc32stm(test))
    Warning: Calculating CRC-32(STM) over fractional number of 32-bit blocks (6 bytes)
    This CRC is unsuitable for STM32 targets, but is otherwise valid.
    0x59E6D3A5
    """
    if len(data) % 4 != 0:
        if warn_on_data_length_not_multiple_of_32bits:
            print("Warning: Calculating CRC-32(STM) over fractional number of 32-bit blocks (%d bytes)" % len(data))
            print("This CRC is unsuitable for STM32 targets, but is otherwise valid.")

    return crc32.mpeg_2( bytes(data), crc )

def crc32c(data, crc =SEED):
    """iSCSI-based CRC (CRC-32C). Uses 0x1EDC6F41 for the polynomial.
       The difference with the actual iSCSI CRC is that the output is not
       XOR'd with 0xFFFFFFFF. So we need to re-XOR it (and the seed)
       to maintain compatibility with prior behaviour.

    >>> import array
    >>> data = (0x67, 0x45, 0x23, 0x01)
    >>> test = array.array('B', data)
    >>> print('0x%08X' % crc32c(test))
    0x97E639BB

    >>> data = (0x80, 0x00, 0x00, 0x01)
    >>> test = array.array('B', data)
    >>> print('0x%08X' % crc32c(test))
    0x1753FE04

    >>> data = B"---Ride the Lightning---"
    >>> test = array.array('B', data)
    >>> print('0x%08X' % crc32c(test))
    0xBC63F947
    """
    return crc32.iscsi( bytes(data), crc ^ 0xFFFFFFFF ) ^ 0xFFFFFFFF

if __name__ == '__main__':
    import doctest
    doctest.testmod()
