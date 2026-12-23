""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the CIUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/CIUmainEnvironmentHardwareTable.py Definitions/CIUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class CIUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the CIUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 1 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLBb HHbb Lhbb Lhbb LhBb HHLhbb Lhbb LhBBBb HHHHHHHBb HH bb',
        ( 1, 1 ) : 'BBHLLLBb HHbb Lhbb Lhbb LhBb HHLhbb Lhbb LhBBBb HHHHHHHBb HH bbHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MLX1Fitted', 'FILL', 'Axis1RangeLow', 'Axis1RangeHigh',
                     'FILL', 'FILL', 'MLX1Low', 'Axis1Low',
                     'FILL', 'FILL', 'MLX1Mid', 'Axis1Mid',
                     'FILL', 'FILL', 'MLX1High', 'Axis1High',
                     'MLX2Fitted', 'FILL', 'Axis2RangeLow', 'Axis2RangeHigh',
                     'MLX2Low', 'Axis2Low', 'FILL', 'FILL',
                     'MLX2Mid', 'Axis2Mid', 'FILL', 'FILL',
                     'MLX2High', 'Axis2High', 'BTN1Fitted', 'BTN2Fitted',
                     'BTN3Fitted', 'FILL', 'MON48VRHigh', 'MON48VRLow',
                     'MON5VRHigh', 'MON5VRLow', 'MON5VSRHigh', 'MON5VSRLow',
                     'InternalADCVREF', 'LEDDriverFitted', 'FILL', 'BTN3NotPressedThreshold',
                     'BTN3PressedThreshold',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MLX1Fitted', 'FILL', 'Axis1RangeLow', 'Axis1RangeHigh',
                     'FILL', 'FILL', 'MLX1Low', 'Axis1Low',
                     'FILL', 'FILL', 'MLX1Mid', 'Axis1Mid',
                     'FILL', 'FILL', 'MLX1High', 'Axis1High',
                     'MLX2Fitted', 'FILL', 'Axis2RangeLow', 'Axis2RangeHigh',
                     'MLX2Low', 'Axis2Low', 'FILL', 'FILL',
                     'MLX2Mid', 'Axis2Mid', 'FILL', 'FILL',
                     'MLX2High', 'Axis2High', 'BTN1Fitted', 'BTN2Fitted',
                     'BTN3Fitted', 'FILL', 'MON48VRHigh', 'MON48VRLow',
                     'MON5VRHigh', 'MON5VRLow', 'MON5VSRHigh', 'MON5VSRLow',
                     'InternalADCVREF', 'LEDDriverFitted', 'FILL', 'BTN3NotPressedThreshold',
                     'BTN3PressedThreshold', 'FILL', 'FILL',
                    # Extension 1.1
                     'BTNBalancedIlluminationMax', 'BTNBalancedIlluminationMin', 'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin',
                     'LOCKBalancedIlluminationMax', 'LOCKBalancedIlluminationMin',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLBx HHxx Lhxx Lhxx LhBx HHLhxx Lhxx LhBBBx HHHHHHHBx HH xx',
        ( 1, 1 ) : '2xHLLLBx HHxx Lhxx Lhxx LhBx HHLhxx Lhxx LhBBBx HHHHHHHBx HH xxHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MLX1Fitted', 'Axis1RangeLow', 'Axis1RangeHigh', 'MLX1Low',
                     'Axis1Low', 'MLX1Mid', 'Axis1Mid', 'MLX1High',
                     'Axis1High', 'MLX2Fitted', 'Axis2RangeLow', 'Axis2RangeHigh',
                     'MLX2Low', 'Axis2Low', 'MLX2Mid', 'Axis2Mid',
                     'MLX2High', 'Axis2High', 'BTN1Fitted', 'BTN2Fitted',
                     'BTN3Fitted', 'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh',
                     'MON5VRLow', 'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF',
                     'LEDDriverFitted', 'BTN3NotPressedThreshold', 'BTN3PressedThreshold',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MLX1Fitted', 'Axis1RangeLow', 'Axis1RangeHigh', 'MLX1Low',
                     'Axis1Low', 'MLX1Mid', 'Axis1Mid', 'MLX1High',
                     'Axis1High', 'MLX2Fitted', 'Axis2RangeLow', 'Axis2RangeHigh',
                     'MLX2Low', 'Axis2Low', 'MLX2Mid', 'Axis2Mid',
                     'MLX2High', 'Axis2High', 'BTN1Fitted', 'BTN2Fitted',
                     'BTN3Fitted', 'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh',
                     'MON5VRLow', 'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF',
                     'LEDDriverFitted', 'BTN3NotPressedThreshold', 'BTN3PressedThreshold',
                    # Extension 1.1
                     'BTNBalancedIlluminationMax', 'BTNBalancedIlluminationMin', 'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin',
                     'LOCKBalancedIlluminationMax', 'LOCKBalancedIlluminationMin',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MLX1Fitted', 'Axis1RangeLow', 'Axis1RangeHigh', 'MLX1Low',
        'Axis1Low', 'MLX1Mid', 'Axis1Mid', 'MLX1High',
        'Axis1High', 'MLX2Fitted', 'Axis2RangeLow', 'Axis2RangeHigh',
        'MLX2Low', 'Axis2Low', 'MLX2Mid', 'Axis2Mid',
        'MLX2High', 'Axis2High', 'BTN1Fitted', 'BTN2Fitted',
        'BTN3Fitted', 'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh',
        'MON5VRLow', 'MON5VSRHigh', 'MON5VSRLow', 'InternalADCVREF',
        'LEDDriverFitted', 'BTN3NotPressedThreshold', 'BTN3PressedThreshold',
        # Extension 1.1
        'BTNBalancedIlluminationMax', 'BTNBalancedIlluminationMin', 'CTRLBalancedIlluminationMax', 'CTRLBalancedIlluminationMin',
        'LOCKBalancedIlluminationMax', 'LOCKBalancedIlluminationMin',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MLX1Fitted'                                      : 0,
        'Axis1RangeLow'                                   : HJTypes.AngleDegrees.Values.Error.value,
        'Axis1RangeHigh'                                  : HJTypes.AngleDegrees.Values.Error.value,
        'MLX1Low'                                         : HJTypes.FieldValue.Values.Error.value,
        'Axis1Low'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'MLX1Mid'                                         : HJTypes.FieldValue.Values.Error.value,
        'Axis1Mid'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'MLX1High'                                        : HJTypes.FieldValue.Values.Error.value,
        'Axis1High'                                       : HJTypes.SignalBipolar.Values.Error.value,
        'MLX2Fitted'                                      : 0,
        'Axis2RangeLow'                                   : HJTypes.AngleDegrees.Values.Error.value,
        'Axis2RangeHigh'                                  : HJTypes.AngleDegrees.Values.Error.value,
        'MLX2Low'                                         : HJTypes.FieldValue.Values.Error.value,
        'Axis2Low'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'MLX2Mid'                                         : HJTypes.FieldValue.Values.Error.value,
        'Axis2Mid'                                        : HJTypes.SignalBipolar.Values.Error.value,
        'MLX2High'                                        : HJTypes.FieldValue.Values.Error.value,
        'Axis2High'                                       : HJTypes.SignalBipolar.Values.Error.value,
        'BTN1Fitted'                                      : 0,
        'BTN2Fitted'                                      : 0,
        'BTN3Fitted'                                      : 0,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VSRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VSRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'LEDDriverFitted'                                 : 0,
        'BTN3NotPressedThreshold'                         : HJTypes.Voltage.Values.Error.value,
        'BTN3PressedThreshold'                            : HJTypes.Voltage.Values.Error.value,
        # Extension 1.1
        'BTNBalancedIlluminationMax'                      : 0xFFFF,
        'BTNBalancedIlluminationMin'                      : 0,
        'CTRLBalancedIlluminationMax'                     : 0xFFFF,
        'CTRLBalancedIlluminationMin'                     : 0,
        'LOCKBalancedIlluminationMax'                     : 0xFFFF,
        'LOCKBalancedIlluminationMin'                     : 0,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

