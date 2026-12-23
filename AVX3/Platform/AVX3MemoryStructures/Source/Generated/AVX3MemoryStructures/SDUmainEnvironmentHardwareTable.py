""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the SDUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/SDUmainEnvironmentHardwareTable.py Definitions/SDUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class SDUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the SDUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 1 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHH',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'BEEPIRShunt',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'BEEPIRShunt',
                    # Extension 1.1
                     'BTN1BalancedIlluminationMax', 'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax', 'BTN2BalancedIlluminationMin',
                     'BTN3BalancedIlluminationMax', 'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax', 'BTN4BalancedIlluminationMin',
                     'BTN5BalancedIlluminationMax', 'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax', 'BTN6BalancedIlluminationMin',
                     'BTN7BalancedIlluminationMax', 'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax', 'BTN8BalancedIlluminationMin',
                     'BTN9BalancedIlluminationMax', 'BTN9BalancedIlluminationMin', 'BTN10BalancedIlluminationMax', 'BTN10BalancedIlluminationMin',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHH',
        ( 1, 1 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'BEEPIRShunt',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'BEEPIRShunt',
                    # Extension 1.1
                     'BTN1BalancedIlluminationMax', 'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax', 'BTN2BalancedIlluminationMin',
                     'BTN3BalancedIlluminationMax', 'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax', 'BTN4BalancedIlluminationMin',
                     'BTN5BalancedIlluminationMax', 'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax', 'BTN6BalancedIlluminationMin',
                     'BTN7BalancedIlluminationMax', 'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax', 'BTN8BalancedIlluminationMin',
                     'BTN9BalancedIlluminationMax', 'BTN9BalancedIlluminationMin', 'BTN10BalancedIlluminationMax', 'BTN10BalancedIlluminationMin',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
        'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
        'BTNPressedThreshold', 'BEEPIRShunt',
        # Extension 1.1
        'BTN1BalancedIlluminationMax', 'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax', 'BTN2BalancedIlluminationMin',
        'BTN3BalancedIlluminationMax', 'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax', 'BTN4BalancedIlluminationMin',
        'BTN5BalancedIlluminationMax', 'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax', 'BTN6BalancedIlluminationMin',
        'BTN7BalancedIlluminationMax', 'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax', 'BTN8BalancedIlluminationMin',
        'BTN9BalancedIlluminationMax', 'BTN9BalancedIlluminationMin', 'BTN10BalancedIlluminationMax', 'BTN10BalancedIlluminationMin',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VSRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VSRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'BTNNotPressedThreshold'                          : HJTypes.Voltage.Values.Error.value,
        'BTNPressedThreshold'                             : HJTypes.Voltage.Values.Error.value,
        'BEEPIRShunt'                                     : HJTypes.ResistanceVeryLow.Values.Error.value,
        # Extension 1.1
        'BTN1BalancedIlluminationMax'                     : 0xFFFF,
        'BTN1BalancedIlluminationMin'                     : 0,
        'BTN2BalancedIlluminationMax'                     : 0xFFFF,
        'BTN2BalancedIlluminationMin'                     : 0,
        'BTN3BalancedIlluminationMax'                     : 0xFFFF,
        'BTN3BalancedIlluminationMin'                     : 0,
        'BTN4BalancedIlluminationMax'                     : 0xFFFF,
        'BTN4BalancedIlluminationMin'                     : 0,
        'BTN5BalancedIlluminationMax'                     : 0xFFFF,
        'BTN5BalancedIlluminationMin'                     : 0,
        'BTN6BalancedIlluminationMax'                     : 0xFFFF,
        'BTN6BalancedIlluminationMin'                     : 0,
        'BTN7BalancedIlluminationMax'                     : 0xFFFF,
        'BTN7BalancedIlluminationMin'                     : 0,
        'BTN8BalancedIlluminationMax'                     : 0xFFFF,
        'BTN8BalancedIlluminationMin'                     : 0,
        'BTN9BalancedIlluminationMax'                     : 0xFFFF,
        'BTN9BalancedIlluminationMin'                     : 0,
        'BTN10BalancedIlluminationMax'                    : 0xFFFF,
        'BTN10BalancedIlluminationMin'                    : 0,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

