""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the PCUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/PCUmainEnvironmentHardwareTable.py Definitions/PCUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class PCUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the PCUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON5VSRHigh',
                     'MON5VSRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
                     'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
                     'MON3V3MRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
                     'JETBUSA24VRShunt', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh', 'JETBUSB24VRLow',
                     'JETBUSB24VRShunt', 'VESSELBUS48VRShunt', 'VESSELBUS24VRHigh', 'VESSELBUS24VRLow',
                     'VESSELBUS24VRShunt', 'PWRINA24VRShunt', 'PWRINB24VRShunt', 'GBDRIVERShunt',
                     'GBNEUTRALRShunt', 'GBBACKFLUSHRShunt', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh',
                     'GBPOWER24VERLow', 'GBPOWER24VERShunt', 'ThrottleMonitorPADCVREF', 'TPMONREFRHigh',
                     'TPMONREFRLow', 'TPMONREFGain', 'TPMONIOUTDRVRHigh', 'TPMONIOUTDRVRLow',
                     'TPMONIOUTDRVGain', 'TPMONVOUTDRVRHigh', 'TPMONVOUTDRVRLow', 'TPMONVOUTDRVGain',
                     'TPMON3V4RHigh', 'TPMON3V4RLow', 'TPMON3V4Gain', 'TPMON4V5RHigh',
                     'TPMON4V5RLow', 'TPMON4V5Gain', 'TPMON14V7RHigh', 'TPMON14V7RLow',
                     'TPMON14V7Gain', 'TPMONBIASRHigh', 'TPMONBIASRLow', 'TPMONBIASGain',
                     'TPMONBREFRHigh', 'TPMONBREFRLow', 'TPMONBREFGain', 'TPBIASDIGITALPOTR',
                     'ThrottleMonitorSADCVREF', 'TSMONREFRHigh', 'TSMONREFRLow', 'TSMONREFGain',
                     'TSMONIOUTDRVRHigh', 'TSMONIOUTDRVRLow', 'TSMONIOUTDRVGain', 'TSMONVOUTDRVRHigh',
                     'TSMONVOUTDRVRLow', 'TSMONVOUTDRVGain', 'TSMON3V4RHigh', 'TSMON3V4RLow',
                     'TSMON3V4Gain', 'TSMON4V5RHigh', 'TSMON4V5RLow', 'TSMON4V5Gain',
                     'TSMON14V7RHigh', 'TSMON14V7RLow', 'TSMON14V7Gain', 'TSMONBIASRHigh',
                     'TSMONBIASRLow', 'TSMONBIASGain', 'TSMONBREFRHigh', 'TSMONBREFRLow',
                     'TSMONBREFGain', 'TSBIASDIGITALPOTR',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON5VSRHigh',
                     'MON5VSRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
                     'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
                     'MON3V3MRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
                     'JETBUSA24VRShunt', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh', 'JETBUSB24VRLow',
                     'JETBUSB24VRShunt', 'VESSELBUS48VRShunt', 'VESSELBUS24VRHigh', 'VESSELBUS24VRLow',
                     'VESSELBUS24VRShunt', 'PWRINA24VRShunt', 'PWRINB24VRShunt', 'GBDRIVERShunt',
                     'GBNEUTRALRShunt', 'GBBACKFLUSHRShunt', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh',
                     'GBPOWER24VERLow', 'GBPOWER24VERShunt', 'ThrottleMonitorPADCVREF', 'TPMONREFRHigh',
                     'TPMONREFRLow', 'TPMONREFGain', 'TPMONIOUTDRVRHigh', 'TPMONIOUTDRVRLow',
                     'TPMONIOUTDRVGain', 'TPMONVOUTDRVRHigh', 'TPMONVOUTDRVRLow', 'TPMONVOUTDRVGain',
                     'TPMON3V4RHigh', 'TPMON3V4RLow', 'TPMON3V4Gain', 'TPMON4V5RHigh',
                     'TPMON4V5RLow', 'TPMON4V5Gain', 'TPMON14V7RHigh', 'TPMON14V7RLow',
                     'TPMON14V7Gain', 'TPMONBIASRHigh', 'TPMONBIASRLow', 'TPMONBIASGain',
                     'TPMONBREFRHigh', 'TPMONBREFRLow', 'TPMONBREFGain', 'TPBIASDIGITALPOTR',
                     'ThrottleMonitorSADCVREF', 'TSMONREFRHigh', 'TSMONREFRLow', 'TSMONREFGain',
                     'TSMONIOUTDRVRHigh', 'TSMONIOUTDRVRLow', 'TSMONIOUTDRVGain', 'TSMONVOUTDRVRHigh',
                     'TSMONVOUTDRVRLow', 'TSMONVOUTDRVGain', 'TSMON3V4RHigh', 'TSMON3V4RLow',
                     'TSMON3V4Gain', 'TSMON4V5RHigh', 'TSMON4V5RLow', 'TSMON4V5Gain',
                     'TSMON14V7RHigh', 'TSMON14V7RLow', 'TSMON14V7Gain', 'TSMONBIASRHigh',
                     'TSMONBIASRLow', 'TSMONBIASGain', 'TSMONBREFRHigh', 'TSMONBREFRLow',
                     'TSMONBREFGain', 'TSBIASDIGITALPOTR',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'InternalADCVREF', 'MON5VRHigh', 'MON5VRLow', 'MON5VSRHigh',
        'MON5VSRLow', 'MON5VIARHigh', 'MON5VIARLow', 'MON5VIBRHigh',
        'MON5VIBRLow', 'MON5VMRHigh', 'MON5VMRLow', 'MON3V3MRHigh',
        'MON3V3MRLow', 'JETBUSA48VRShunt', 'JETBUSA24VRHigh', 'JETBUSA24VRLow',
        'JETBUSA24VRShunt', 'JETBUSB48VRShunt', 'JETBUSB24VRHigh', 'JETBUSB24VRLow',
        'JETBUSB24VRShunt', 'VESSELBUS48VRShunt', 'VESSELBUS24VRHigh', 'VESSELBUS24VRLow',
        'VESSELBUS24VRShunt', 'PWRINA24VRShunt', 'PWRINB24VRShunt', 'GBDRIVERShunt',
        'GBNEUTRALRShunt', 'GBBACKFLUSHRShunt', 'GBPOWER24VINTRShunt', 'GBPOWER24VERHigh',
        'GBPOWER24VERLow', 'GBPOWER24VERShunt', 'ThrottleMonitorPADCVREF', 'TPMONREFRHigh',
        'TPMONREFRLow', 'TPMONREFGain', 'TPMONIOUTDRVRHigh', 'TPMONIOUTDRVRLow',
        'TPMONIOUTDRVGain', 'TPMONVOUTDRVRHigh', 'TPMONVOUTDRVRLow', 'TPMONVOUTDRVGain',
        'TPMON3V4RHigh', 'TPMON3V4RLow', 'TPMON3V4Gain', 'TPMON4V5RHigh',
        'TPMON4V5RLow', 'TPMON4V5Gain', 'TPMON14V7RHigh', 'TPMON14V7RLow',
        'TPMON14V7Gain', 'TPMONBIASRHigh', 'TPMONBIASRLow', 'TPMONBIASGain',
        'TPMONBREFRHigh', 'TPMONBREFRLow', 'TPMONBREFGain', 'TPBIASDIGITALPOTR',
        'ThrottleMonitorSADCVREF', 'TSMONREFRHigh', 'TSMONREFRLow', 'TSMONREFGain',
        'TSMONIOUTDRVRHigh', 'TSMONIOUTDRVRLow', 'TSMONIOUTDRVGain', 'TSMONVOUTDRVRHigh',
        'TSMONVOUTDRVRLow', 'TSMONVOUTDRVGain', 'TSMON3V4RHigh', 'TSMON3V4RLow',
        'TSMON3V4Gain', 'TSMON4V5RHigh', 'TSMON4V5RLow', 'TSMON4V5Gain',
        'TSMON14V7RHigh', 'TSMON14V7RLow', 'TSMON14V7Gain', 'TSMONBIASRHigh',
        'TSMONBIASRLow', 'TSMONBIASGain', 'TSMONBREFRHigh', 'TSMONBREFRLow',
        'TSMONBREFGain', 'TSBIASDIGITALPOTR',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VSRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VSRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIARHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIARLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIBRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VIBRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3MRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3MRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSA48VRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'JETBUSA24VRHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSA24VRLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSA24VRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'JETBUSB48VRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'JETBUSB24VRHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSB24VRLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'JETBUSB24VRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'VESSELBUS48VRShunt'                              : HJTypes.ResistanceSuperLow.Values.Error.value,
        'VESSELBUS24VRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'VESSELBUS24VRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'VESSELBUS24VRShunt'                              : HJTypes.ResistanceSuperLow.Values.Error.value,
        'PWRINA24VRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'PWRINB24VRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBDRIVERShunt'                                   : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBNEUTRALRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBBACKFLUSHRShunt'                               : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBPOWER24VINTRShunt'                             : HJTypes.ResistanceSuperLow.Values.Error.value,
        'GBPOWER24VERHigh'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'GBPOWER24VERLow'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'GBPOWER24VERShunt'                               : HJTypes.ResistanceSuperLow.Values.Error.value,
        'ThrottleMonitorPADCVREF'                         : HJTypes.Voltage.Values.Error.value,
        'TPMONREFRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONREFRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONREFGain'                                    : HJTypes.Gain.Values.Error.value,
        'TPMONIOUTDRVRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONIOUTDRVRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONIOUTDRVGain'                                : HJTypes.Gain.Values.Error.value,
        'TPMONVOUTDRVRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONVOUTDRVRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONVOUTDRVGain'                                : HJTypes.Gain.Values.Error.value,
        'TPMON3V4RHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMON3V4RLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMON3V4Gain'                                    : HJTypes.Gain.Values.Error.value,
        'TPMON4V5RHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMON4V5RLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMON4V5Gain'                                    : HJTypes.Gain.Values.Error.value,
        'TPMON14V7RHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMON14V7RLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMON14V7Gain'                                   : HJTypes.Gain.Values.Error.value,
        'TPMONBIASRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONBIASRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONBIASGain'                                   : HJTypes.Gain.Values.Error.value,
        'TPMONBREFRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONBREFRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TPMONBREFGain'                                   : HJTypes.Gain.Values.Error.value,
        'TPBIASDIGITALPOTR'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'ThrottleMonitorSADCVREF'                         : HJTypes.Voltage.Values.Error.value,
        'TSMONREFRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONREFRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONREFGain'                                    : HJTypes.Gain.Values.Error.value,
        'TSMONIOUTDRVRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONIOUTDRVRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONIOUTDRVGain'                                : HJTypes.Gain.Values.Error.value,
        'TSMONVOUTDRVRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONVOUTDRVRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONVOUTDRVGain'                                : HJTypes.Gain.Values.Error.value,
        'TSMON3V4RHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMON3V4RLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMON3V4Gain'                                    : HJTypes.Gain.Values.Error.value,
        'TSMON4V5RHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMON4V5RLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMON4V5Gain'                                    : HJTypes.Gain.Values.Error.value,
        'TSMON14V7RHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMON14V7RLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMON14V7Gain'                                   : HJTypes.Gain.Values.Error.value,
        'TSMONBIASRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONBIASRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONBIASGain'                                   : HJTypes.Gain.Values.Error.value,
        'TSMONBREFRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONBREFRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'TSMONBREFGain'                                   : HJTypes.Gain.Values.Error.value,
        'TSBIASDIGITALPOTR'                               : HJTypes.ResistanceHigh.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

