""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the GPIUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/GPIUmainEnvironmentHardwareTable.py Definitions/GPIUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class GPIUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the GPIUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHH bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh',
                     'MON5VRLow', 'MON3V3MRHigh', 'MON3V3MRLow', 'AIOMonitorADCVREF',
                     'AIOMON14V7RHigh', 'AIOMON14V7RLow', 'AIN1RShunt', 'AIN2RShunt',
                     'AIOMonitorRShunt',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHH xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh',
                     'MON5VRLow', 'MON3V3MRHigh', 'MON3V3MRLow', 'AIOMonitorADCVREF',
                     'AIOMON14V7RHigh', 'AIOMON14V7RLow', 'AIN1RShunt', 'AIN2RShunt',
                     'AIOMonitorRShunt',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'InternalADCVREF', 'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh',
        'MON5VRLow', 'MON3V3MRHigh', 'MON3V3MRLow', 'AIOMonitorADCVREF',
        'AIOMON14V7RHigh', 'AIOMON14V7RLow', 'AIN1RShunt', 'AIN2RShunt',
        'AIOMonitorRShunt',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3MRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3MRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'AIOMonitorADCVREF'                               : HJTypes.Voltage.Values.Error.value,
        'AIOMON14V7RHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'AIOMON14V7RLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'AIN1RShunt'                                      : HJTypes.ResistanceVeryLow.Values.Error.value,
        'AIN2RShunt'                                      : HJTypes.ResistanceVeryLow.Values.Error.value,
        'AIOMonitorRShunt'                                : HJTypes.ResistanceVeryLow.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

