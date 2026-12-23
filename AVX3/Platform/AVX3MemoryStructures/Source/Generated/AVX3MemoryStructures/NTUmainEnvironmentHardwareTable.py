""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the NTUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/NTUmainEnvironmentHardwareTable.py Definitions/NTUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class NTUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the NTUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'InternalADCVREF', 'MONSTNIN48VRShunt', 'MONSTNOUT48VRShunt', 'MONSTNOUT5VRHigh',
                     'MONSTNOUT5VRLow', 'MONSTNOUT5VRShunt',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'InternalADCVREF', 'MONSTNIN48VRShunt', 'MONSTNOUT48VRShunt', 'MONSTNOUT5VRHigh',
                     'MONSTNOUT5VRLow', 'MONSTNOUT5VRShunt',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
        'InternalADCVREF', 'MONSTNIN48VRShunt', 'MONSTNOUT48VRShunt', 'MONSTNOUT5VRHigh',
        'MONSTNOUT5VRLow', 'MONSTNOUT5VRShunt',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MONSTNIN48VRShunt'                               : HJTypes.ResistanceSuperLow.Values.Error.value,
        'MONSTNOUT48VRShunt'                              : HJTypes.ResistanceSuperLow.Values.Error.value,
        'MONSTNOUT5VRHigh'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSTNOUT5VRLow'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSTNOUT5VRShunt'                               : HJTypes.ResistanceSuperLow.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

