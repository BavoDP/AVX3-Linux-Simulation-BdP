""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the XIUxi.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/XIUxiEnvironmentHardwareTable.py Definitions/XIUxiEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class XIUxiEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the XIUxi.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHH bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON5VABRHigh', 'MON5VABRLow', 'MON5VXRHigh', 'MON5VXRLow',
                     'ILLUMINATIONREFRShunt', 'ILLUMINATIONAINRShunt', 'ILLUMINATIONAINRHigh', 'ILLUMINATIONAINRLow',
                     'InternalADCVREF',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHH xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON5VABRHigh', 'MON5VABRLow', 'MON5VXRHigh', 'MON5VXRLow',
                     'ILLUMINATIONREFRShunt', 'ILLUMINATIONAINRShunt', 'ILLUMINATIONAINRHigh', 'ILLUMINATIONAINRLow',
                     'InternalADCVREF',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON5VABRHigh', 'MON5VABRLow', 'MON5VXRHigh', 'MON5VXRLow',
        'ILLUMINATIONREFRShunt', 'ILLUMINATIONAINRShunt', 'ILLUMINATIONAINRHigh', 'ILLUMINATIONAINRLow',
        'InternalADCVREF',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON5VABRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VABRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VXRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VXRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'ILLUMINATIONREFRShunt'                           : HJTypes.ResistanceSuperLow.Values.Error.value,
        'ILLUMINATIONAINRShunt'                           : HJTypes.ResistanceSuperLow.Values.Error.value,
        'ILLUMINATIONAINRHigh'                            : HJTypes.ResistanceHigh.Values.Error.value,
        'ILLUMINATIONAINRLow'                             : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

