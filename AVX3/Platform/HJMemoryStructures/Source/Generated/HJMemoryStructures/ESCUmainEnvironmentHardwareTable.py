""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the ESCUmain (EIU PCB 117908).
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/HJMemoryStructures/ESCUmainEnvironmentHardwareTable.py Definitions/ESCUmainEnvironmentHardwareTable.xml

"""
from ...HJHardwareTableStructure import HJHardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class ESCUmainEnvironmentHardwareTable(HJHardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the ESCUmain (EIU PCB 117908).
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHH bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON3V3ERHigh', 'MON3V3ERLow', 'InternalADCVREF',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHH xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON3V3ERHigh', 'MON3V3ERLow', 'InternalADCVREF',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
        'MON3V3ERHigh', 'MON3V3ERLow', 'InternalADCVREF',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3ERHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3ERLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

