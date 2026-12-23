""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the PCUmain-V2.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/PCUmainV2EnvironmentHardwareTable.py Definitions/PCUmainV2EnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class PCUmainV2EnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the PCUmain-V2.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 1 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBb H',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBb HH bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON3V3TCRHigh',
                     'MON3V3TCRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
                     'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
                     'MON3V3MRLow', 'MON5VGRHigh', 'MON5VGRLow', 'MON3V3GRHigh',
                     'MON3V3GRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
                     'JETBUSA5VRHigh', 'JETBUSA5VRLow', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh',
                     'JETBUSB24VRLow', 'JETBUSB5VRHigh', 'JETBUSB5VRLow', 'VESSELBUS48VRShunt',
                     'VESSELBUS24VRHigh', 'VESSELBUS24VRLow', 'PWRINA24VRShunt', 'PWRINA24VS4RHigh',
                     'PWRINA24VS4RLow', 'PWRINA3V8PWRRHigh', 'PWRINA3V8PWRRLow', 'PWRINB24VRShunt',
                     'PWRINB24VS4RHigh', 'PWRINB24VS4RLow', 'PWRINB3V8PWRRHigh', 'PWRINB3V8PWRRLow',
                     'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh', 'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt',
                     'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow', 'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh',
                     'GBBACKFLUSH3V8GIRLow', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh', 'GBPOWER24VERLow',
                     'ThrottleMonitorPADCVREF', 'TPMON14V7RHigh', 'TPMON14V7RLow', 'TPMONBREFRHigh',
                     'TPMONBREFRLow', 'ThrottleMonitorSADCVREF', 'TSMON14V7RHigh', 'TSMON14V7RLow',
                     'TSMONBREFRHigh', 'TSMONBREFRLow', 'MicroPowerMonitorADCVREF', 'GBMonitorControlADCVREF',
                     'BiasVREF', 'BiasDiodeV', 'BiasPotInversion', 'FILL',
                     'BiasPotWiperR',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON3V3TCRHigh',
                     'MON3V3TCRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
                     'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
                     'MON3V3MRLow', 'MON5VGRHigh', 'MON5VGRLow', 'MON3V3GRHigh',
                     'MON3V3GRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
                     'JETBUSA5VRHigh', 'JETBUSA5VRLow', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh',
                     'JETBUSB24VRLow', 'JETBUSB5VRHigh', 'JETBUSB5VRLow', 'VESSELBUS48VRShunt',
                     'VESSELBUS24VRHigh', 'VESSELBUS24VRLow', 'PWRINA24VRShunt', 'PWRINA24VS4RHigh',
                     'PWRINA24VS4RLow', 'PWRINA3V8PWRRHigh', 'PWRINA3V8PWRRLow', 'PWRINB24VRShunt',
                     'PWRINB24VS4RHigh', 'PWRINB24VS4RLow', 'PWRINB3V8PWRRHigh', 'PWRINB3V8PWRRLow',
                     'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh', 'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt',
                     'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow', 'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh',
                     'GBBACKFLUSH3V8GIRLow', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh', 'GBPOWER24VERLow',
                     'ThrottleMonitorPADCVREF', 'TPMON14V7RHigh', 'TPMON14V7RLow', 'TPMONBREFRHigh',
                     'TPMONBREFRLow', 'ThrottleMonitorSADCVREF', 'TSMON14V7RHigh', 'TSMON14V7RLow',
                     'TSMONBREFRHigh', 'TSMONBREFRLow', 'MicroPowerMonitorADCVREF', 'GBMonitorControlADCVREF',
                     'BiasVREF', 'BiasDiodeV', 'BiasPotInversion', 'FILL',
                     'BiasPotWiperR',
                    # Extension 1.1
                     'ThrottleMonitorRShunt',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBx H',
        ( 1, 1 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHBx HH xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON3V3TCRHigh',
                     'MON3V3TCRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
                     'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
                     'MON3V3MRLow', 'MON5VGRHigh', 'MON5VGRLow', 'MON3V3GRHigh',
                     'MON3V3GRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
                     'JETBUSA5VRHigh', 'JETBUSA5VRLow', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh',
                     'JETBUSB24VRLow', 'JETBUSB5VRHigh', 'JETBUSB5VRLow', 'VESSELBUS48VRShunt',
                     'VESSELBUS24VRHigh', 'VESSELBUS24VRLow', 'PWRINA24VRShunt', 'PWRINA24VS4RHigh',
                     'PWRINA24VS4RLow', 'PWRINA3V8PWRRHigh', 'PWRINA3V8PWRRLow', 'PWRINB24VRShunt',
                     'PWRINB24VS4RHigh', 'PWRINB24VS4RLow', 'PWRINB3V8PWRRHigh', 'PWRINB3V8PWRRLow',
                     'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh', 'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt',
                     'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow', 'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh',
                     'GBBACKFLUSH3V8GIRLow', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh', 'GBPOWER24VERLow',
                     'ThrottleMonitorPADCVREF', 'TPMON14V7RHigh', 'TPMON14V7RLow', 'TPMONBREFRHigh',
                     'TPMONBREFRLow', 'ThrottleMonitorSADCVREF', 'TSMON14V7RHigh', 'TSMON14V7RLow',
                     'TSMONBREFRHigh', 'TSMONBREFRLow', 'MicroPowerMonitorADCVREF', 'GBMonitorControlADCVREF',
                     'BiasVREF', 'BiasDiodeV', 'BiasPotInversion', 'BiasPotWiperR',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON3V3TCRHigh',
                     'MON3V3TCRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
                     'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
                     'MON3V3MRLow', 'MON5VGRHigh', 'MON5VGRLow', 'MON3V3GRHigh',
                     'MON3V3GRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
                     'JETBUSA5VRHigh', 'JETBUSA5VRLow', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh',
                     'JETBUSB24VRLow', 'JETBUSB5VRHigh', 'JETBUSB5VRLow', 'VESSELBUS48VRShunt',
                     'VESSELBUS24VRHigh', 'VESSELBUS24VRLow', 'PWRINA24VRShunt', 'PWRINA24VS4RHigh',
                     'PWRINA24VS4RLow', 'PWRINA3V8PWRRHigh', 'PWRINA3V8PWRRLow', 'PWRINB24VRShunt',
                     'PWRINB24VS4RHigh', 'PWRINB24VS4RLow', 'PWRINB3V8PWRRHigh', 'PWRINB3V8PWRRLow',
                     'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh', 'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt',
                     'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow', 'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh',
                     'GBBACKFLUSH3V8GIRLow', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh', 'GBPOWER24VERLow',
                     'ThrottleMonitorPADCVREF', 'TPMON14V7RHigh', 'TPMON14V7RLow', 'TPMONBREFRHigh',
                     'TPMONBREFRLow', 'ThrottleMonitorSADCVREF', 'TSMON14V7RHigh', 'TSMON14V7RLow',
                     'TSMONBREFRHigh', 'TSMONBREFRLow', 'MicroPowerMonitorADCVREF', 'GBMonitorControlADCVREF',
                     'BiasVREF', 'BiasDiodeV', 'BiasPotInversion', 'BiasPotWiperR',
                    # Extension 1.1
                     'ThrottleMonitorRShunt',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON3V3TCRHigh',
        'MON3V3TCRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
        'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
        'MON3V3MRLow', 'MON5VGRHigh', 'MON5VGRLow', 'MON3V3GRHigh',
        'MON3V3GRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
        'JETBUSA5VRHigh', 'JETBUSA5VRLow', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh',
        'JETBUSB24VRLow', 'JETBUSB5VRHigh', 'JETBUSB5VRLow', 'VESSELBUS48VRShunt',
        'VESSELBUS24VRHigh', 'VESSELBUS24VRLow', 'PWRINA24VRShunt', 'PWRINA24VS4RHigh',
        'PWRINA24VS4RLow', 'PWRINA3V8PWRRHigh', 'PWRINA3V8PWRRLow', 'PWRINB24VRShunt',
        'PWRINB24VS4RHigh', 'PWRINB24VS4RLow', 'PWRINB3V8PWRRHigh', 'PWRINB3V8PWRRLow',
        'GBDRIVERShunt', 'GBDRIVE3V8GIRHigh', 'GBDRIVE3V8GIRLow', 'GBNEUTRALRShunt',
        'GBNEUTRAL3V8GIRHigh', 'GBNEUTRAL3V8GIRLow', 'GBBACKFLUSHRShunt', 'GBBACKFLUSH3V8GIRHigh',
        'GBBACKFLUSH3V8GIRLow', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh', 'GBPOWER24VERLow',
        'ThrottleMonitorPADCVREF', 'TPMON14V7RHigh', 'TPMON14V7RLow', 'TPMONBREFRHigh',
        'TPMONBREFRLow', 'ThrottleMonitorSADCVREF', 'TSMON14V7RHigh', 'TSMON14V7RLow',
        'TSMONBREFRHigh', 'TSMONBREFRLow', 'MicroPowerMonitorADCVREF', 'GBMonitorControlADCVREF',
        'BiasVREF', 'BiasDiodeV', 'BiasPotInversion', 'BiasPotWiperR',
        # Extension 1.1
        'ThrottleMonitorRShunt',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3TCRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3TCRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIARHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIARLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIBRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIBRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3MRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3MRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VGRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VGRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3GRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3GRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSA48VRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'JETBUSA24VRHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSA24VRLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSA5VRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSA5VRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSB48VRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'JETBUSB24VRHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSB24VRLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSB5VRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSB5VRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'VESSELBUS48VRShunt'                              : HJTypes.ResistanceSuperLow.Values.Error.value,
        'VESSELBUS24VRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'VESSELBUS24VRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINA24VRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'PWRINA24VS4RHigh'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINA24VS4RLow'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINA3V8PWRRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINA3V8PWRRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINB24VRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'PWRINB24VS4RHigh'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINB24VS4RLow'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINB3V8PWRRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'PWRINB3V8PWRRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'GBDRIVERShunt'                                   : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBDRIVE3V8GIRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'GBDRIVE3V8GIRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'GBNEUTRALRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBNEUTRAL3V8GIRHigh'                             : HJTypes.ResistanceHigh.Values.Error.value,
        'GBNEUTRAL3V8GIRLow'                              : HJTypes.ResistanceHigh.Values.Error.value,
        'GBBACKFLUSHRShunt'                               : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBBACKFLUSH3V8GIRHigh'                           : HJTypes.ResistanceHigh.Values.Error.value,
        'GBBACKFLUSH3V8GIRLow'                            : HJTypes.ResistanceHigh.Values.Error.value,
        'GBPOWER24VINTRShunt'                             : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBPOWER24VERHigh'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'GBPOWER24VERLow'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'ThrottleMonitorPADCVREF'                         : HJTypes.Voltage.Values.Error.value,
        'TPMON14V7RHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMON14V7RLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONBREFRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONBREFRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'ThrottleMonitorSADCVREF'                         : HJTypes.Voltage.Values.Error.value,
        'TSMON14V7RHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMON14V7RLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONBREFRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONBREFRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MicroPowerMonitorADCVREF'                        : HJTypes.Voltage.Values.Error.value,
        'GBMonitorControlADCVREF'                         : HJTypes.Voltage.Values.Error.value,
        'BiasVREF'                                        : HJTypes.Voltage.Values.Error.value,
        'BiasDiodeV'                                      : HJTypes.Voltage.Values.Error.value,
        'BiasPotInversion'                                : HJTypes.Discrete.Error.value,
        'BiasPotWiperR'                                   : HJTypes.Resistance.Values.Error.value,
        # Extension 1.1
        'ThrottleMonitorRShunt'                           : HJTypes.ResistanceVeryLow.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

