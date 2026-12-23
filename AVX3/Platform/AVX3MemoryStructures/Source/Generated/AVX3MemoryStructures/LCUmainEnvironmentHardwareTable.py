""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the LCUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/LCUmainEnvironmentHardwareTable.py Definitions/LCUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class LCUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the LCUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 1 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH bb',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH bbHHHHHHHHHHBBBb H bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MONBKLIGHTRHigh',
                     'MONBKLIGHTRLow', 'MON24VRHigh', 'MON24VRLow', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'LED1to3BalancedIlluminationMax', 'LED1to3BalancedIlluminationMin', 'LED4BalancedIlluminationMax',
                     'LED4BalancedIlluminationMin', 'LED5to7and19BalancedIlluminationMax', 'LED5to7and19BalancedIlluminationMin', 'LED8to10BalancedIlluminationMax',
                     'LED8to10BalancedIlluminationMin', 'LED11to13and20BalancedIlluminationMax', 'LED11to13and20BalancedIlluminationMin', 'LED14BalancedIlluminationMax',
                     'LED14BalancedIlluminationMin', 'LED15BalancedIlluminationMax', 'LED15BalancedIlluminationMin', 'LED16BalancedIlluminationMax',
                     'LED16BalancedIlluminationMin', 'LED17BalancedIlluminationMax', 'LED17BalancedIlluminationMin', 'LED18BalancedIlluminationMax',
                     'LED18BalancedIlluminationMin', 'LCDK1BalancedIlluminationMax', 'LCDK1BalancedIlluminationMin', 'LCDK2BalancedIlluminationMax',
                     'LCDK2BalancedIlluminationMin',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MONBKLIGHTRHigh',
                     'MONBKLIGHTRLow', 'MON24VRHigh', 'MON24VRLow', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'LED1to3BalancedIlluminationMax', 'LED1to3BalancedIlluminationMin', 'LED4BalancedIlluminationMax',
                     'LED4BalancedIlluminationMin', 'LED5to7and19BalancedIlluminationMax', 'LED5to7and19BalancedIlluminationMin', 'LED8to10BalancedIlluminationMax',
                     'LED8to10BalancedIlluminationMin', 'LED11to13and20BalancedIlluminationMax', 'LED11to13and20BalancedIlluminationMin', 'LED14BalancedIlluminationMax',
                     'LED14BalancedIlluminationMin', 'LED15BalancedIlluminationMax', 'LED15BalancedIlluminationMin', 'LED16BalancedIlluminationMax',
                     'LED16BalancedIlluminationMin', 'LED17BalancedIlluminationMax', 'LED17BalancedIlluminationMin', 'LED18BalancedIlluminationMax',
                     'LED18BalancedIlluminationMin', 'LCDK1BalancedIlluminationMax', 'LCDK1BalancedIlluminationMin', 'LCDK2BalancedIlluminationMax',
                     'LCDK2BalancedIlluminationMin', 'FILL', 'FILL',
                    # Extension 1.1
                     'LCDWidth', 'LCDHeight', 'LCDHCycle', 'LCDHOffset',
                     'LCDHSync0', 'LCDHSync1', 'LCDVCycle', 'LCDVOffset',
                     'LCDVSync0', 'LCDVSync1', 'LCDRGBSwizzle', 'LCDPixelClockDivider',
                     'LCDPixelClockPolarity', 'FILL', 'LCDBacklightOnDelay',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH xx',
        ( 1, 1 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH xxHHHHHHHHHHBBBx H xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MONBKLIGHTRHigh',
                     'MONBKLIGHTRLow', 'MON24VRHigh', 'MON24VRLow', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'LED1to3BalancedIlluminationMax', 'LED1to3BalancedIlluminationMin', 'LED4BalancedIlluminationMax',
                     'LED4BalancedIlluminationMin', 'LED5to7and19BalancedIlluminationMax', 'LED5to7and19BalancedIlluminationMin', 'LED8to10BalancedIlluminationMax',
                     'LED8to10BalancedIlluminationMin', 'LED11to13and20BalancedIlluminationMax', 'LED11to13and20BalancedIlluminationMin', 'LED14BalancedIlluminationMax',
                     'LED14BalancedIlluminationMin', 'LED15BalancedIlluminationMax', 'LED15BalancedIlluminationMin', 'LED16BalancedIlluminationMax',
                     'LED16BalancedIlluminationMin', 'LED17BalancedIlluminationMax', 'LED17BalancedIlluminationMin', 'LED18BalancedIlluminationMax',
                     'LED18BalancedIlluminationMin', 'LCDK1BalancedIlluminationMax', 'LCDK1BalancedIlluminationMin', 'LCDK2BalancedIlluminationMax',
                     'LCDK2BalancedIlluminationMin',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MONBKLIGHTRHigh',
                     'MONBKLIGHTRLow', 'MON24VRHigh', 'MON24VRLow', 'BTNNotPressedThreshold',
                     'BTNPressedThreshold', 'LED1to3BalancedIlluminationMax', 'LED1to3BalancedIlluminationMin', 'LED4BalancedIlluminationMax',
                     'LED4BalancedIlluminationMin', 'LED5to7and19BalancedIlluminationMax', 'LED5to7and19BalancedIlluminationMin', 'LED8to10BalancedIlluminationMax',
                     'LED8to10BalancedIlluminationMin', 'LED11to13and20BalancedIlluminationMax', 'LED11to13and20BalancedIlluminationMin', 'LED14BalancedIlluminationMax',
                     'LED14BalancedIlluminationMin', 'LED15BalancedIlluminationMax', 'LED15BalancedIlluminationMin', 'LED16BalancedIlluminationMax',
                     'LED16BalancedIlluminationMin', 'LED17BalancedIlluminationMax', 'LED17BalancedIlluminationMin', 'LED18BalancedIlluminationMax',
                     'LED18BalancedIlluminationMin', 'LCDK1BalancedIlluminationMax', 'LCDK1BalancedIlluminationMin', 'LCDK2BalancedIlluminationMax',
                     'LCDK2BalancedIlluminationMin',
                    # Extension 1.1
                     'LCDWidth', 'LCDHeight', 'LCDHCycle', 'LCDHOffset',
                     'LCDHSync0', 'LCDHSync1', 'LCDVCycle', 'LCDVOffset',
                     'LCDVSync0', 'LCDVSync1', 'LCDRGBSwizzle', 'LCDPixelClockDivider',
                     'LCDPixelClockPolarity', 'LCDBacklightOnDelay',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MONBKLIGHTRHigh',
        'MONBKLIGHTRLow', 'MON24VRHigh', 'MON24VRLow', 'BTNNotPressedThreshold',
        'BTNPressedThreshold', 'LED1to3BalancedIlluminationMax', 'LED1to3BalancedIlluminationMin', 'LED4BalancedIlluminationMax',
        'LED4BalancedIlluminationMin', 'LED5to7and19BalancedIlluminationMax', 'LED5to7and19BalancedIlluminationMin', 'LED8to10BalancedIlluminationMax',
        'LED8to10BalancedIlluminationMin', 'LED11to13and20BalancedIlluminationMax', 'LED11to13and20BalancedIlluminationMin', 'LED14BalancedIlluminationMax',
        'LED14BalancedIlluminationMin', 'LED15BalancedIlluminationMax', 'LED15BalancedIlluminationMin', 'LED16BalancedIlluminationMax',
        'LED16BalancedIlluminationMin', 'LED17BalancedIlluminationMax', 'LED17BalancedIlluminationMin', 'LED18BalancedIlluminationMax',
        'LED18BalancedIlluminationMin', 'LCDK1BalancedIlluminationMax', 'LCDK1BalancedIlluminationMin', 'LCDK2BalancedIlluminationMax',
        'LCDK2BalancedIlluminationMin',
        # Extension 1.1
        'LCDWidth', 'LCDHeight', 'LCDHCycle', 'LCDHOffset',
        'LCDHSync0', 'LCDHSync1', 'LCDVCycle', 'LCDVOffset',
        'LCDVSync0', 'LCDVSync1', 'LCDRGBSwizzle', 'LCDPixelClockDivider',
        'LCDPixelClockPolarity', 'LCDBacklightOnDelay',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MONBKLIGHTRHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'MONBKLIGHTRLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'MON24VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON24VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'BTNNotPressedThreshold'                          : HJTypes.Voltage.Values.Error.value,
        'BTNPressedThreshold'                             : HJTypes.Voltage.Values.Error.value,
        'LED1to3BalancedIlluminationMax'                  : 0xFFFF,
        'LED1to3BalancedIlluminationMin'                  : 0,
        'LED4BalancedIlluminationMax'                     : 0xFFFF,
        'LED4BalancedIlluminationMin'                     : 0,
        'LED5to7and19BalancedIlluminationMax'             : 0xFFFF,
        'LED5to7and19BalancedIlluminationMin'             : 0,
        'LED8to10BalancedIlluminationMax'                 : 0xFFFF,
        'LED8to10BalancedIlluminationMin'                 : 0,
        'LED11to13and20BalancedIlluminationMax'           : 0xFFFF,
        'LED11to13and20BalancedIlluminationMin'           : 0,
        'LED14BalancedIlluminationMax'                    : 0xFFFF,
        'LED14BalancedIlluminationMin'                    : 0,
        'LED15BalancedIlluminationMax'                    : 0xFFFF,
        'LED15BalancedIlluminationMin'                    : 0,
        'LED16BalancedIlluminationMax'                    : 0xFFFF,
        'LED16BalancedIlluminationMin'                    : 0,
        'LED17BalancedIlluminationMax'                    : 0xFFFF,
        'LED17BalancedIlluminationMin'                    : 0,
        'LED18BalancedIlluminationMax'                    : 0xFFFF,
        'LED18BalancedIlluminationMin'                    : 0,
        'LCDK1BalancedIlluminationMax'                    : 0xFFFF,
        'LCDK1BalancedIlluminationMin'                    : 0,
        'LCDK2BalancedIlluminationMax'                    : 0xFFFF,
        'LCDK2BalancedIlluminationMin'                    : 0,
        # Extension 1.1
        'LCDWidth'                                        : 320,
        'LCDHeight'                                       : 240,
        'LCDHCycle'                                       : 408,
        'LCDHOffset'                                      : 70,
        'LCDHSync0'                                       : 0,
        'LCDHSync1'                                       : 1,
        'LCDVCycle'                                       : 263,
        'LCDVOffset'                                      : 13,
        'LCDVSync0'                                       : 0,
        'LCDVSync1'                                       : 1,
        'LCDRGBSwizzle'                                   : 0,
        'LCDPixelClockDivider'                            : 9,
        'LCDPixelClockPolarity'                           : 0,
        'LCDBacklightOnDelay'                             : 150,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

