""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the ESCUeth (EIU PCB 117908).
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/HJMemoryStructures/ESCUethEnvironmentHardwareTable.py Definitions/ESCUethEnvironmentHardwareTable.xml

"""
from ...HJHardwareTableStructure import HJHardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class ESCUethEnvironmentHardwareTable(HJHardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the ESCUeth (EIU PCB 117908).
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHL',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON5VERHigh', 'MON5VERLow', 'InternalADCVREF', 'MACAddressHigh',
                     'MACAddressLow',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHL',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON5VERHigh', 'MON5VERLow', 'InternalADCVREF', 'MACAddressHigh',
                     'MACAddressLow',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON5VERHigh', 'MON5VERLow', 'InternalADCVREF', 'MACAddressHigh',
        'MACAddressLow',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON5VERHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VERLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MACAddressHigh'                                  : 0,
        'MACAddressLow'                                   : 0,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

