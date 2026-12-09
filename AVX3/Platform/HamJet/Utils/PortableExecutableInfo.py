""" Functions for obtaining information about Portable Executable (PE/COFF) binary files.
    Requires 'pefile' python module - install with 'C:/Python34/Scripts>pip.exe install pefile'
"""

import os
import pefile

def get_image_size(filename):
    if not os.path.exists(filename):
        raise FileNotFoundError(filename)

    try:
        portableExeFileInfo = pefile.PE(filename, fast_load=True)
    except pefile.PEFormatError:    
        raise AssertionError('File "%s" does not appear to be a PE/COFF File' % filename)

    return portableExeFileInfo.OPTIONAL_HEADER.SizeOfImage


def get_section_offset(filename, section_name):
    if not os.path.exists(filename):
        raise FileNotFoundError(filename)

    offset = None
    size = None

    try:
        portableExeFileInfo = pefile.PE(filename, fast_load=True)
    except pefile.PEFormatError:    
        raise AssertionError('File "%s" does not appear to be a PE/COFF File' % filename)

    for section in portableExeFileInfo.sections:
        nameString = str(section.Name, encoding='utf-8').rstrip('\0')
        if nameString == section_name:
            offset = section.PointerToRawData
            size = section.SizeOfRawData
            break

    return offset, size

