"""ITU-TSS CRC 16 bit"""
SEED = 0xFFFF

def itucrc16(data, crc):
    for byte in data:
        tmp = (crc >> 8) ^ byte;
        crc <<= 8;
        quick = tmp ^ (tmp >> 4);
        crc ^= quick;
        quick <<= 5;
        crc ^= quick;
        quick <<= 7;
        crc ^= quick;

        crc &= 0xFFFF

    return crc

def pppcrc16(data, crc):
    for byte in data:
        temp = crc ^ byte
        crc >>= 8
        quick = (((temp ^ ((temp << 4) & 0xFFFF)))<<8) & 0xFFFF
        crc ^= quick
        quick >>= 5
        crc ^= quick
        quick >>= 7
        crc ^= quick

        crc &= 0xFFFF

    return crc

def ctlcrc16(data, crc = SEED):
    """CTL ITU-TSS based CRC.  Uses 0x1021 for the polynomial."""
    for byte in data:
        c2 = (crc ^ (crc << 4)) & 0xF000
        c15d12 = crc & 0xF000

        crc <<= 8
        crc |= byte

        crc ^= c2
        c2 >>= 7
        crc ^= c2
        c2 >>= 5
        crc ^= c2

        c15d12 >>= 3
        crc ^= c15d12
        c15d12 >>= 5
        crc ^= c15d12

        crc &= 0xFFFF

    return crc

def test():
    assert itucrc16("123456789", SEED) == 0x29B1
    assert itucrc16("Doing this for the VDI", SEED) == 0x2C67
    assert itucrc16("CWF Hamilton & Co", SEED) == 0x2D98
