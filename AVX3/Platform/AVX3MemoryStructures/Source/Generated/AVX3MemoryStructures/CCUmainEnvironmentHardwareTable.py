""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the CCUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/CCUmainEnvironmentHardwareTable.py Definitions/CCUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class CCUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the CCUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 1 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBb HHHHHHHHHHHHHHBb HHH',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBb HHHHHHHHHHHHHHBb HHHHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON24VRHigh', 'MON24VRLow', 'MON13V2JRHigh',
                     'MON13V2JRLow', 'MON5VRHigh', 'MON5VRLow', 'MON5VJRHigh',
                     'MON5VJRLow', 'MON3V3EGRHigh', 'MON3V3EGRLow', 'MON3V3JRHigh',
                     'MON3V3JRLow', 'MONPOSPWRRHigh', 'MONPOSPWRRLow', 'MON9VSTRRHigh',
                     'MON9VSTRRLow', 'MON9VREVRHigh', 'MON9VREVRLow', 'STRRHigh',
                     'STRRLow', 'REVRHigh', 'REVRLow', 'SNSPWRMONRHigh',
                     'SNSPWRMONRLow', 'SNSRHigh', 'SNSRLow', 'SNS4TO20MARHigh',
                     'SNS4TO20MARLow', 'SNS4TO20MARSense', 'SNSPT100RHigh', 'SNSPT100RLow',
                     'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold', 'SimpleSwitchOffThreshold', 'SNSVoltageToResistanceCoefficientM',
                     'SNSVoltageToResistanceCoefficientC', 'SNSVoltageToResistanceCoefficientCIsPositive', 'FILL', 'SNSUnpluggedThresholdLow',
                     'SNSUnpluggedThresholdHigh', 'PT100UnpluggedThresholdLow', 'PT100UnpluggedThresholdHigh', 'GBDRIVERShunt',
                     'GBDRIVE3V8GIRHigh', 'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt', 'GBNEUTRAL3V8GIRHigh',
                     'GBNEUTRAL3V8GIRLow', 'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh', 'GBBACKFLUSH3V8GIRLow',
                     'BiasVREF', 'BiasPotInversion', 'FILL', 'BiasRefRHigh',
                     'BiasPotR', 'ThrottleMonitorRShunt',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON24VRHigh', 'MON24VRLow', 'MON13V2JRHigh',
                     'MON13V2JRLow', 'MON5VRHigh', 'MON5VRLow', 'MON5VJRHigh',
                     'MON5VJRLow', 'MON3V3EGRHigh', 'MON3V3EGRLow', 'MON3V3JRHigh',
                     'MON3V3JRLow', 'MONPOSPWRRHigh', 'MONPOSPWRRLow', 'MON9VSTRRHigh',
                     'MON9VSTRRLow', 'MON9VREVRHigh', 'MON9VREVRLow', 'STRRHigh',
                     'STRRLow', 'REVRHigh', 'REVRLow', 'SNSPWRMONRHigh',
                     'SNSPWRMONRLow', 'SNSRHigh', 'SNSRLow', 'SNS4TO20MARHigh',
                     'SNS4TO20MARLow', 'SNS4TO20MARSense', 'SNSPT100RHigh', 'SNSPT100RLow',
                     'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold', 'SimpleSwitchOffThreshold', 'SNSVoltageToResistanceCoefficientM',
                     'SNSVoltageToResistanceCoefficientC', 'SNSVoltageToResistanceCoefficientCIsPositive', 'FILL', 'SNSUnpluggedThresholdLow',
                     'SNSUnpluggedThresholdHigh', 'PT100UnpluggedThresholdLow', 'PT100UnpluggedThresholdHigh', 'GBDRIVERShunt',
                     'GBDRIVE3V8GIRHigh', 'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt', 'GBNEUTRAL3V8GIRHigh',
                     'GBNEUTRAL3V8GIRLow', 'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh', 'GBBACKFLUSH3V8GIRLow',
                     'BiasVREF', 'BiasPotInversion', 'FILL', 'BiasRefRHigh',
                     'BiasPotR', 'ThrottleMonitorRShunt',
                    # Extension 1.1
                     'ThrottleActuatorVoltageModePotValue', 'ThrottleActuatorCurrentModePotValue', 'ThrottleVoltageModeMax', 'ThrottleCurrentModeMin',
                     'ThrottleCurrentModeMax', 'ThrottleActuatorVREF',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBx HHHHHHHHHHHHHHBx HHH',
        ( 1, 1 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBx HHHHHHHHHHHHHHBx HHHHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON24VRHigh', 'MON24VRLow', 'MON13V2JRHigh',
                     'MON13V2JRLow', 'MON5VRHigh', 'MON5VRLow', 'MON5VJRHigh',
                     'MON5VJRLow', 'MON3V3EGRHigh', 'MON3V3EGRLow', 'MON3V3JRHigh',
                     'MON3V3JRLow', 'MONPOSPWRRHigh', 'MONPOSPWRRLow', 'MON9VSTRRHigh',
                     'MON9VSTRRLow', 'MON9VREVRHigh', 'MON9VREVRLow', 'STRRHigh',
                     'STRRLow', 'REVRHigh', 'REVRLow', 'SNSPWRMONRHigh',
                     'SNSPWRMONRLow', 'SNSRHigh', 'SNSRLow', 'SNS4TO20MARHigh',
                     'SNS4TO20MARLow', 'SNS4TO20MARSense', 'SNSPT100RHigh', 'SNSPT100RLow',
                     'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold', 'SimpleSwitchOffThreshold', 'SNSVoltageToResistanceCoefficientM',
                     'SNSVoltageToResistanceCoefficientC', 'SNSVoltageToResistanceCoefficientCIsPositive', 'SNSUnpluggedThresholdLow', 'SNSUnpluggedThresholdHigh',
                     'PT100UnpluggedThresholdLow', 'PT100UnpluggedThresholdHigh', 'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh',
                     'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt', 'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow',
                     'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh', 'GBBACKFLUSH3V8GIRLow', 'BiasVREF',
                     'BiasPotInversion', 'BiasRefRHigh', 'BiasPotR', 'ThrottleMonitorRShunt',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON24VRHigh', 'MON24VRLow', 'MON13V2JRHigh',
                     'MON13V2JRLow', 'MON5VRHigh', 'MON5VRLow', 'MON5VJRHigh',
                     'MON5VJRLow', 'MON3V3EGRHigh', 'MON3V3EGRLow', 'MON3V3JRHigh',
                     'MON3V3JRLow', 'MONPOSPWRRHigh', 'MONPOSPWRRLow', 'MON9VSTRRHigh',
                     'MON9VSTRRLow', 'MON9VREVRHigh', 'MON9VREVRLow', 'STRRHigh',
                     'STRRLow', 'REVRHigh', 'REVRLow', 'SNSPWRMONRHigh',
                     'SNSPWRMONRLow', 'SNSRHigh', 'SNSRLow', 'SNS4TO20MARHigh',
                     'SNS4TO20MARLow', 'SNS4TO20MARSense', 'SNSPT100RHigh', 'SNSPT100RLow',
                     'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold', 'SimpleSwitchOffThreshold', 'SNSVoltageToResistanceCoefficientM',
                     'SNSVoltageToResistanceCoefficientC', 'SNSVoltageToResistanceCoefficientCIsPositive', 'SNSUnpluggedThresholdLow', 'SNSUnpluggedThresholdHigh',
                     'PT100UnpluggedThresholdLow', 'PT100UnpluggedThresholdHigh', 'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh',
                     'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt', 'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow',
                     'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh', 'GBBACKFLUSH3V8GIRLow', 'BiasVREF',
                     'BiasPotInversion', 'BiasRefRHigh', 'BiasPotR', 'ThrottleMonitorRShunt',
                    # Extension 1.1
                     'ThrottleActuatorVoltageModePotValue', 'ThrottleActuatorCurrentModePotValue', 'ThrottleVoltageModeMax', 'ThrottleCurrentModeMin',
                     'ThrottleCurrentModeMax', 'ThrottleActuatorVREF',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'InternalADCVREF', 'MON24VRHigh', 'MON24VRLow', 'MON13V2JRHigh',
        'MON13V2JRLow', 'MON5VRHigh', 'MON5VRLow', 'MON5VJRHigh',
        'MON5VJRLow', 'MON3V3EGRHigh', 'MON3V3EGRLow', 'MON3V3JRHigh',
        'MON3V3JRLow', 'MONPOSPWRRHigh', 'MONPOSPWRRLow', 'MON9VSTRRHigh',
        'MON9VSTRRLow', 'MON9VREVRHigh', 'MON9VREVRLow', 'STRRHigh',
        'STRRLow', 'REVRHigh', 'REVRLow', 'SNSPWRMONRHigh',
        'SNSPWRMONRLow', 'SNSRHigh', 'SNSRLow', 'SNS4TO20MARHigh',
        'SNS4TO20MARLow', 'SNS4TO20MARSense', 'SNSPT100RHigh', 'SNSPT100RLow',
        'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold', 'SimpleSwitchOffThreshold', 'SNSVoltageToResistanceCoefficientM',
        'SNSVoltageToResistanceCoefficientC', 'SNSVoltageToResistanceCoefficientCIsPositive', 'SNSUnpluggedThresholdLow', 'SNSUnpluggedThresholdHigh',
        'PT100UnpluggedThresholdLow', 'PT100UnpluggedThresholdHigh', 'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh',
        'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt', 'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow',
        'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh', 'GBBACKFLUSH3V8GIRLow', 'BiasVREF',
        'BiasPotInversion', 'BiasRefRHigh', 'BiasPotR', 'ThrottleMonitorRShunt',
        # Extension 1.1
        'ThrottleActuatorVoltageModePotValue', 'ThrottleActuatorCurrentModePotValue', 'ThrottleVoltageModeMax', 'ThrottleCurrentModeMin',
        'ThrottleCurrentModeMax', 'ThrottleActuatorVREF',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MON24VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON24VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON13V2JRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON13V2JRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VJRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VJRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3EGRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3EGRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3JRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3JRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MONPOSPWRRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'MONPOSPWRRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON9VSTRRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON9VSTRRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON9VREVRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON9VREVRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'STRRHigh'                                        : HJTypes.ResistanceHigh.Values.Error.value,
        'STRRLow'                                         : HJTypes.ResistanceHigh.Values.Error.value,
        'REVRHigh'                                        : HJTypes.ResistanceHigh.Values.Error.value,
        'REVRLow'                                         : HJTypes.ResistanceHigh.Values.Error.value,
        'SNSPWRMONRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'SNSPWRMONRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'SNSRHigh'                                        : HJTypes.ResistanceHigh.Values.Error.value,
        'SNSRLow'                                         : HJTypes.ResistanceHigh.Values.Error.value,
        'SNS4TO20MARHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'SNS4TO20MARLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'SNS4TO20MARSense'                                : HJTypes.ResistanceVeryLow.Values.Error.value,
        'SNSPT100RHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'SNSPT100RLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'TTLSwitchOnThreshold'                            : HJTypes.Voltage.Values.Error.value,
        'TTLSwitchOffThreshold'                           : HJTypes.Voltage.Values.Error.value,
        'SimpleSwitchOffThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'SNSVoltageToResistanceCoefficientM'              : HJTypes.Gain.Values.Error.value,
        'SNSVoltageToResistanceCoefficientC'              : HJTypes.ResistanceVeryLow.Values.Error.value,
        'SNSVoltageToResistanceCoefficientCIsPositive'    : HJTypes.Discrete.Error.value,
        'SNSUnpluggedThresholdLow'                        : HJTypes.Voltage.Values.Error.value,
        'SNSUnpluggedThresholdHigh'                       : HJTypes.Voltage.Values.Error.value,
        'PT100UnpluggedThresholdLow'                      : HJTypes.Voltage.Values.Error.value,
        'PT100UnpluggedThresholdHigh'                     : HJTypes.Voltage.Values.Error.value,
        'GBDRIVERShunt'                                   : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBDRIVE3V8GIRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'GBDRIVE3V8GIRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'GBNEUTRALRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBNEUTRAL3V8GIRHigh'                             : HJTypes.ResistanceHigh.Values.Error.value,
        'GBNEUTRAL3V8GIRLow'                              : HJTypes.ResistanceHigh.Values.Error.value,
        'GBBACKFLUSHRShunt'                               : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBBACKFLUSH3V8GIRHigh'                           : HJTypes.ResistanceHigh.Values.Error.value,
        'GBBACKFLUSH3V8GIRLow'                            : HJTypes.ResistanceHigh.Values.Error.value,
        'BiasVREF'                                        : HJTypes.Voltage.Values.Error.value,
        'BiasPotInversion'                                : HJTypes.Discrete.Error.value,
        'BiasRefRHigh'                                    : HJTypes.Resistance.Values.Error.value,
        'BiasPotR'                                        : HJTypes.Resistance.Values.Error.value,
        'ThrottleMonitorRShunt'                           : HJTypes.ResistanceVeryLow.Values.Error.value,
        # Extension 1.1
        'ThrottleActuatorVoltageModePotValue'             : 0,
        'ThrottleActuatorCurrentModePotValue'             : 0,
        'ThrottleVoltageModeMax'                          : HJTypes.Voltage.Values.Error.value,
        'ThrottleCurrentModeMin'                          : HJTypes.CurrentUltraLow.Values.Error.value,
        'ThrottleCurrentModeMax'                          : HJTypes.CurrentUltraLow.Values.Error.value,
        'ThrottleActuatorVREF'                            : HJTypes.Voltage.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

