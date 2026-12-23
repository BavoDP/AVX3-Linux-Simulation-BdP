""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the BIUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/BIUmainEnvironmentHardwareTable.py Definitions/BIUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class BIUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the BIUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 2 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHH bb',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHH bbHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
        ( 1, 2 ) : 'BBHLLLHHHHHHHHH bbHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VEXTRHigh', 'MON5VEXTRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VEXTRHigh', 'MON5VEXTRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'FILL', 'FILL',
                    # Extension 1.1
                     'BTN1BalancedIlluminationMax', 'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax', 'BTN2BalancedIlluminationMin',
                     'BTN3BalancedIlluminationMax', 'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax', 'BTN4BalancedIlluminationMin',
                     'BTN5BalancedIlluminationMax', 'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax', 'BTN6BalancedIlluminationMin',
                     'BTN7BalancedIlluminationMax', 'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax', 'BTN8BalancedIlluminationMin',
                     'LAMP1BalancedIlluminationMax', 'LAMP1BalancedIlluminationMin', 'LAMP2BalancedIlluminationMax', 'LAMP2BalancedIlluminationMin',
                     'LAMP3BalancedIlluminationMax', 'LAMP3BalancedIlluminationMin', 'LAMP4BalancedIlluminationMax', 'LAMP4BalancedIlluminationMin',
                     'LAMP5BalancedIlluminationMax', 'LAMP5BalancedIlluminationMin', 'LAMP6BalancedIlluminationMax', 'LAMP6BalancedIlluminationMin',
                     'LAMP7BalancedIlluminationMax', 'LAMP7BalancedIlluminationMin', 'TRACKBAR1BalancedIlluminationMax', 'TRACKBAR1BalancedIlluminationMin',
                     'TRACKBAR2BalancedIlluminationMax', 'TRACKBAR2BalancedIlluminationMin', 'TRACKBAR3BalancedIlluminationMax', 'TRACKBAR3BalancedIlluminationMin',
                     'TRACKBAR4BalancedIlluminationMax', 'TRACKBAR4BalancedIlluminationMin',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
        ( 1, 2 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VEXTRHigh', 'MON5VEXTRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'FILL', 'FILL', 'BTN1BalancedIlluminationMax',
                     'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax', 'BTN2BalancedIlluminationMin', 'BTN3BalancedIlluminationMax',
                     'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax', 'BTN4BalancedIlluminationMin', 'BTN5BalancedIlluminationMax',
                     'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax', 'BTN6BalancedIlluminationMin', 'BTN7BalancedIlluminationMax',
                     'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax', 'BTN8BalancedIlluminationMin', 'LAMP1BalancedIlluminationMax',
                     'LAMP1BalancedIlluminationMin', 'LAMP2BalancedIlluminationMax', 'LAMP2BalancedIlluminationMin', 'LAMP3BalancedIlluminationMax',
                     'LAMP3BalancedIlluminationMin', 'LAMP4BalancedIlluminationMax', 'LAMP4BalancedIlluminationMin', 'LAMP5BalancedIlluminationMax',
                     'LAMP5BalancedIlluminationMin', 'LAMP6BalancedIlluminationMax', 'LAMP6BalancedIlluminationMin', 'LAMP7BalancedIlluminationMax',
                     'LAMP7BalancedIlluminationMin', 'TRACKBAR1BalancedIlluminationMax', 'TRACKBAR1BalancedIlluminationMin', 'TRACKBAR2BalancedIlluminationMax',
                     'TRACKBAR2BalancedIlluminationMin', 'TRACKBAR3BalancedIlluminationMax', 'TRACKBAR3BalancedIlluminationMin', 'TRACKBAR4BalancedIlluminationMax',
                     'TRACKBAR4BalancedIlluminationMin',
                    # Extension 1.2
                     'BTN1ABalancedIlluminationMax', 'BTN1ABalancedIlluminationMin', 'BTN1BBalancedIlluminationMax', 'BTN1BBalancedIlluminationMin',
                     'BTN2ABalancedIlluminationMax', 'BTN2ABalancedIlluminationMin', 'BTN2BBalancedIlluminationMax', 'BTN2BBalancedIlluminationMin',
                     'BTN3ABalancedIlluminationMax', 'BTN3ABalancedIlluminationMin', 'BTN3BBalancedIlluminationMax', 'BTN3BBalancedIlluminationMin',
                     'BTN4ABalancedIlluminationMax', 'BTN4ABalancedIlluminationMin', 'BTN4BBalancedIlluminationMax', 'BTN4BBalancedIlluminationMin',
                     'BTN5ABalancedIlluminationMax', 'BTN5ABalancedIlluminationMin', 'BTN5BBalancedIlluminationMax', 'BTN5BBalancedIlluminationMin',
                     'BTN6ABalancedIlluminationMax', 'BTN6ABalancedIlluminationMin', 'BTN6BBalancedIlluminationMax', 'BTN6BBalancedIlluminationMin',
                     'BTN7ABalancedIlluminationMax', 'BTN7ABalancedIlluminationMin', 'BTN7BBalancedIlluminationMax', 'BTN7BBalancedIlluminationMin',
                     'BTN8ABalancedIlluminationMax', 'BTN8ABalancedIlluminationMin', 'BTN8BBalancedIlluminationMax', 'BTN8BBalancedIlluminationMin',
                     'LAMP1ABalancedIlluminationMax', 'LAMP1ABalancedIlluminationMin', 'LAMP1BBalancedIlluminationMax', 'LAMP1BBalancedIlluminationMin',
                     'LAMP3ABalancedIlluminationMax', 'LAMP3ABalancedIlluminationMin', 'LAMP3BBalancedIlluminationMax', 'LAMP3BBalancedIlluminationMin',
                     'LAMP4ABalancedIlluminationMax', 'LAMP4ABalancedIlluminationMin', 'LAMP4BBalancedIlluminationMax', 'LAMP4BBalancedIlluminationMin',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHH xx',
        ( 1, 1 ) : '2xHLLLHHHHHHHHH xxHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
        ( 1, 2 ) : '2xHLLLHHHHHHHHH xxHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VEXTRHigh', 'MON5VEXTRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VEXTRHigh', 'MON5VEXTRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold',
                    # Extension 1.1
                     'BTN1BalancedIlluminationMax', 'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax', 'BTN2BalancedIlluminationMin',
                     'BTN3BalancedIlluminationMax', 'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax', 'BTN4BalancedIlluminationMin',
                     'BTN5BalancedIlluminationMax', 'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax', 'BTN6BalancedIlluminationMin',
                     'BTN7BalancedIlluminationMax', 'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax', 'BTN8BalancedIlluminationMin',
                     'LAMP1BalancedIlluminationMax', 'LAMP1BalancedIlluminationMin', 'LAMP2BalancedIlluminationMax', 'LAMP2BalancedIlluminationMin',
                     'LAMP3BalancedIlluminationMax', 'LAMP3BalancedIlluminationMin', 'LAMP4BalancedIlluminationMax', 'LAMP4BalancedIlluminationMin',
                     'LAMP5BalancedIlluminationMax', 'LAMP5BalancedIlluminationMin', 'LAMP6BalancedIlluminationMax', 'LAMP6BalancedIlluminationMin',
                     'LAMP7BalancedIlluminationMax', 'LAMP7BalancedIlluminationMin', 'TRACKBAR1BalancedIlluminationMax', 'TRACKBAR1BalancedIlluminationMin',
                     'TRACKBAR2BalancedIlluminationMax', 'TRACKBAR2BalancedIlluminationMin', 'TRACKBAR3BalancedIlluminationMax', 'TRACKBAR3BalancedIlluminationMin',
                     'TRACKBAR4BalancedIlluminationMax', 'TRACKBAR4BalancedIlluminationMin',
                   ),
        ( 1, 2 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON5VEXTRHigh', 'MON5VEXTRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'BTN1BalancedIlluminationMax', 'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax',
                     'BTN2BalancedIlluminationMin', 'BTN3BalancedIlluminationMax', 'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax',
                     'BTN4BalancedIlluminationMin', 'BTN5BalancedIlluminationMax', 'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax',
                     'BTN6BalancedIlluminationMin', 'BTN7BalancedIlluminationMax', 'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax',
                     'BTN8BalancedIlluminationMin', 'LAMP1BalancedIlluminationMax', 'LAMP1BalancedIlluminationMin', 'LAMP2BalancedIlluminationMax',
                     'LAMP2BalancedIlluminationMin', 'LAMP3BalancedIlluminationMax', 'LAMP3BalancedIlluminationMin', 'LAMP4BalancedIlluminationMax',
                     'LAMP4BalancedIlluminationMin', 'LAMP5BalancedIlluminationMax', 'LAMP5BalancedIlluminationMin', 'LAMP6BalancedIlluminationMax',
                     'LAMP6BalancedIlluminationMin', 'LAMP7BalancedIlluminationMax', 'LAMP7BalancedIlluminationMin', 'TRACKBAR1BalancedIlluminationMax',
                     'TRACKBAR1BalancedIlluminationMin', 'TRACKBAR2BalancedIlluminationMax', 'TRACKBAR2BalancedIlluminationMin', 'TRACKBAR3BalancedIlluminationMax',
                     'TRACKBAR3BalancedIlluminationMin', 'TRACKBAR4BalancedIlluminationMax', 'TRACKBAR4BalancedIlluminationMin',
                    # Extension 1.2
                     'BTN1ABalancedIlluminationMax', 'BTN1ABalancedIlluminationMin', 'BTN1BBalancedIlluminationMax', 'BTN1BBalancedIlluminationMin',
                     'BTN2ABalancedIlluminationMax', 'BTN2ABalancedIlluminationMin', 'BTN2BBalancedIlluminationMax', 'BTN2BBalancedIlluminationMin',
                     'BTN3ABalancedIlluminationMax', 'BTN3ABalancedIlluminationMin', 'BTN3BBalancedIlluminationMax', 'BTN3BBalancedIlluminationMin',
                     'BTN4ABalancedIlluminationMax', 'BTN4ABalancedIlluminationMin', 'BTN4BBalancedIlluminationMax', 'BTN4BBalancedIlluminationMin',
                     'BTN5ABalancedIlluminationMax', 'BTN5ABalancedIlluminationMin', 'BTN5BBalancedIlluminationMax', 'BTN5BBalancedIlluminationMin',
                     'BTN6ABalancedIlluminationMax', 'BTN6ABalancedIlluminationMin', 'BTN6BBalancedIlluminationMax', 'BTN6BBalancedIlluminationMin',
                     'BTN7ABalancedIlluminationMax', 'BTN7ABalancedIlluminationMin', 'BTN7BBalancedIlluminationMax', 'BTN7BBalancedIlluminationMin',
                     'BTN8ABalancedIlluminationMax', 'BTN8ABalancedIlluminationMin', 'BTN8BBalancedIlluminationMax', 'BTN8BBalancedIlluminationMin',
                     'LAMP1ABalancedIlluminationMax', 'LAMP1ABalancedIlluminationMin', 'LAMP1BBalancedIlluminationMax', 'LAMP1BBalancedIlluminationMin',
                     'LAMP3ABalancedIlluminationMax', 'LAMP3ABalancedIlluminationMin', 'LAMP3BBalancedIlluminationMax', 'LAMP3BBalancedIlluminationMin',
                     'LAMP4ABalancedIlluminationMax', 'LAMP4ABalancedIlluminationMin', 'LAMP4BBalancedIlluminationMax', 'LAMP4BBalancedIlluminationMin',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
        'MON5VEXTRHigh', 'MON5VEXTRLow', 'InternalADCVREF', 'BTNNotPressedThreshold',
        'BTNPressedThreshold',
        # Extension 1.1
        'BTN1BalancedIlluminationMax', 'BTN1BalancedIlluminationMin', 'BTN2BalancedIlluminationMax', 'BTN2BalancedIlluminationMin',
        'BTN3BalancedIlluminationMax', 'BTN3BalancedIlluminationMin', 'BTN4BalancedIlluminationMax', 'BTN4BalancedIlluminationMin',
        'BTN5BalancedIlluminationMax', 'BTN5BalancedIlluminationMin', 'BTN6BalancedIlluminationMax', 'BTN6BalancedIlluminationMin',
        'BTN7BalancedIlluminationMax', 'BTN7BalancedIlluminationMin', 'BTN8BalancedIlluminationMax', 'BTN8BalancedIlluminationMin',
        'LAMP1BalancedIlluminationMax', 'LAMP1BalancedIlluminationMin', 'LAMP2BalancedIlluminationMax', 'LAMP2BalancedIlluminationMin',
        'LAMP3BalancedIlluminationMax', 'LAMP3BalancedIlluminationMin', 'LAMP4BalancedIlluminationMax', 'LAMP4BalancedIlluminationMin',
        'LAMP5BalancedIlluminationMax', 'LAMP5BalancedIlluminationMin', 'LAMP6BalancedIlluminationMax', 'LAMP6BalancedIlluminationMin',
        'LAMP7BalancedIlluminationMax', 'LAMP7BalancedIlluminationMin', 'TRACKBAR1BalancedIlluminationMax', 'TRACKBAR1BalancedIlluminationMin',
        'TRACKBAR2BalancedIlluminationMax', 'TRACKBAR2BalancedIlluminationMin', 'TRACKBAR3BalancedIlluminationMax', 'TRACKBAR3BalancedIlluminationMin',
        'TRACKBAR4BalancedIlluminationMax', 'TRACKBAR4BalancedIlluminationMin',
        # Extension 1.2
        'BTN1ABalancedIlluminationMax', 'BTN1ABalancedIlluminationMin', 'BTN1BBalancedIlluminationMax', 'BTN1BBalancedIlluminationMin',
        'BTN2ABalancedIlluminationMax', 'BTN2ABalancedIlluminationMin', 'BTN2BBalancedIlluminationMax', 'BTN2BBalancedIlluminationMin',
        'BTN3ABalancedIlluminationMax', 'BTN3ABalancedIlluminationMin', 'BTN3BBalancedIlluminationMax', 'BTN3BBalancedIlluminationMin',
        'BTN4ABalancedIlluminationMax', 'BTN4ABalancedIlluminationMin', 'BTN4BBalancedIlluminationMax', 'BTN4BBalancedIlluminationMin',
        'BTN5ABalancedIlluminationMax', 'BTN5ABalancedIlluminationMin', 'BTN5BBalancedIlluminationMax', 'BTN5BBalancedIlluminationMin',
        'BTN6ABalancedIlluminationMax', 'BTN6ABalancedIlluminationMin', 'BTN6BBalancedIlluminationMax', 'BTN6BBalancedIlluminationMin',
        'BTN7ABalancedIlluminationMax', 'BTN7ABalancedIlluminationMin', 'BTN7BBalancedIlluminationMax', 'BTN7BBalancedIlluminationMin',
        'BTN8ABalancedIlluminationMax', 'BTN8ABalancedIlluminationMin', 'BTN8BBalancedIlluminationMax', 'BTN8BBalancedIlluminationMin',
        'LAMP1ABalancedIlluminationMax', 'LAMP1ABalancedIlluminationMin', 'LAMP1BBalancedIlluminationMax', 'LAMP1BBalancedIlluminationMin',
        'LAMP3ABalancedIlluminationMax', 'LAMP3ABalancedIlluminationMin', 'LAMP3BBalancedIlluminationMax', 'LAMP3BBalancedIlluminationMin',
        'LAMP4ABalancedIlluminationMax', 'LAMP4ABalancedIlluminationMin', 'LAMP4BBalancedIlluminationMax', 'LAMP4BBalancedIlluminationMin',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VEXTRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VEXTRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'BTNNotPressedThreshold'                          : HJTypes.Voltage.Values.Error.value,
        'BTNPressedThreshold'                             : HJTypes.Voltage.Values.Error.value,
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
        'LAMP1BalancedIlluminationMax'                    : 0xFFFF,
        'LAMP1BalancedIlluminationMin'                    : 0,
        'LAMP2BalancedIlluminationMax'                    : 0xFFFF,
        'LAMP2BalancedIlluminationMin'                    : 0,
        'LAMP3BalancedIlluminationMax'                    : 0xFFFF,
        'LAMP3BalancedIlluminationMin'                    : 0,
        'LAMP4BalancedIlluminationMax'                    : 0xFFFF,
        'LAMP4BalancedIlluminationMin'                    : 0,
        'LAMP5BalancedIlluminationMax'                    : 0xFFFF,
        'LAMP5BalancedIlluminationMin'                    : 0,
        'LAMP6BalancedIlluminationMax'                    : 0xFFFF,
        'LAMP6BalancedIlluminationMin'                    : 0,
        'LAMP7BalancedIlluminationMax'                    : 0xFFFF,
        'LAMP7BalancedIlluminationMin'                    : 0,
        'TRACKBAR1BalancedIlluminationMax'                : 0xFFFF,
        'TRACKBAR1BalancedIlluminationMin'                : 0,
        'TRACKBAR2BalancedIlluminationMax'                : 0xFFFF,
        'TRACKBAR2BalancedIlluminationMin'                : 0,
        'TRACKBAR3BalancedIlluminationMax'                : 0xFFFF,
        'TRACKBAR3BalancedIlluminationMin'                : 0,
        'TRACKBAR4BalancedIlluminationMax'                : 0xFFFF,
        'TRACKBAR4BalancedIlluminationMin'                : 0,
        # Extension 1.2
        'BTN1ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN1ABalancedIlluminationMin'                    : 0,
        'BTN1BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN1BBalancedIlluminationMin'                    : 0,
        'BTN2ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN2ABalancedIlluminationMin'                    : 0,
        'BTN2BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN2BBalancedIlluminationMin'                    : 0,
        'BTN3ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN3ABalancedIlluminationMin'                    : 0,
        'BTN3BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN3BBalancedIlluminationMin'                    : 0,
        'BTN4ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN4ABalancedIlluminationMin'                    : 0,
        'BTN4BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN4BBalancedIlluminationMin'                    : 0,
        'BTN5ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN5ABalancedIlluminationMin'                    : 0,
        'BTN5BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN5BBalancedIlluminationMin'                    : 0,
        'BTN6ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN6ABalancedIlluminationMin'                    : 0,
        'BTN6BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN6BBalancedIlluminationMin'                    : 0,
        'BTN7ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN7ABalancedIlluminationMin'                    : 0,
        'BTN7BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN7BBalancedIlluminationMin'                    : 0,
        'BTN8ABalancedIlluminationMax'                    : 0xFFFF,
        'BTN8ABalancedIlluminationMin'                    : 0,
        'BTN8BBalancedIlluminationMax'                    : 0xFFFF,
        'BTN8BBalancedIlluminationMin'                    : 0,
        'LAMP1ABalancedIlluminationMax'                   : 0xFFFF,
        'LAMP1ABalancedIlluminationMin'                   : 0,
        'LAMP1BBalancedIlluminationMax'                   : 0xFFFF,
        'LAMP1BBalancedIlluminationMin'                   : 0,
        'LAMP3ABalancedIlluminationMax'                   : 0xFFFF,
        'LAMP3ABalancedIlluminationMin'                   : 0,
        'LAMP3BBalancedIlluminationMax'                   : 0xFFFF,
        'LAMP3BBalancedIlluminationMin'                   : 0,
        'LAMP4ABalancedIlluminationMax'                   : 0xFFFF,
        'LAMP4ABalancedIlluminationMin'                   : 0,
        'LAMP4BBalancedIlluminationMax'                   : 0xFFFF,
        'LAMP4BBalancedIlluminationMin'                   : 0,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

