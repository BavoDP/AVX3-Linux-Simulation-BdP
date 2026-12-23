""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the ACUac.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/ACUacEnvironmentHardwareTable.py Definitions/ACUacEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class ACUacEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the ACUac.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 3 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHHHHHHBb llllBBB b',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHHHHHHHHHHBb llllBBB bllll',
        ( 1, 2 ) : 'BBHLLLHHHHHHHHHHHHHHHHHBb llllBBB bllllHH',
        ( 1, 3 ) : 'BBHLLLHHHHHHHHHHHHHHHHHBb llllBBB bllllHHllllllllBB bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'FILL', 'CHIMUQw',
                     'CHIMUQx', 'CHIMUQy', 'CHIMUQz', 'XSENSFitted',
                     'INVENSENSE1Fitted', 'INVENSENSE2Fitted',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'FILL', 'CHIMUQw',
                     'CHIMUQx', 'CHIMUQy', 'CHIMUQz', 'XSENSFitted',
                     'INVENSENSE1Fitted', 'INVENSENSE2Fitted', 'FILL',
                    # Extension 1.1
                     'XSENSQw', 'XSENSQx', 'XSENSQy', 'XSENSQz',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
        ( 1, 2 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'FILL', 'CHIMUQw',
                     'CHIMUQx', 'CHIMUQy', 'CHIMUQz', 'XSENSFitted',
                     'INVENSENSE1Fitted', 'INVENSENSE2Fitted', 'FILL', 'XSENSQw',
                     'XSENSQx', 'XSENSQy', 'XSENSQz',
                    # Extension 1.2
                     'MON5VMRHigh', 'MON5VMRLow',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
        ( 1, 3 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'FILL', 'CHIMUQw',
                     'CHIMUQx', 'CHIMUQy', 'CHIMUQz', 'XSENSFitted',
                     'INVENSENSE1Fitted', 'INVENSENSE2Fitted', 'FILL', 'XSENSQw',
                     'XSENSQx', 'XSENSQy', 'XSENSQz', 'MON5VMRHigh',
                     'MON5VMRLow',
                    # Extension 1.3
                     'INVENSENSE1Qw', 'INVENSENSE1Qx', 'INVENSENSE1Qy', 'INVENSENSE1Qz',
                     'INVENSENSE2Qw', 'INVENSENSE2Qx', 'INVENSENSE2Qy', 'INVENSENSE2Qz',
                     'INVENSENSE1Version2Fitted', 'INVENSENSE2Version2Fitted',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHHHHHHBx llllBBB x',
        ( 1, 1 ) : '2xHLLLHHHHHHHHHHHHHHHHHBx llllBBB xllll',
        ( 1, 2 ) : '2xHLLLHHHHHHHHHHHHHHHHHBx llllBBB xllllHH',
        ( 1, 3 ) : '2xHLLLHHHHHHHHHHHHHHHHHBx llllBBB xllllHHllllllllBB xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'CHIMUQw', 'CHIMUQx',
                     'CHIMUQy', 'CHIMUQz', 'XSENSFitted', 'INVENSENSE1Fitted',
                     'INVENSENSE2Fitted',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'CHIMUQw', 'CHIMUQx',
                     'CHIMUQy', 'CHIMUQz', 'XSENSFitted', 'INVENSENSE1Fitted',
                     'INVENSENSE2Fitted',
                    # Extension 1.1
                     'XSENSQw', 'XSENSQx', 'XSENSQy', 'XSENSQz',
                   ),
        ( 1, 2 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'CHIMUQw', 'CHIMUQx',
                     'CHIMUQy', 'CHIMUQz', 'XSENSFitted', 'INVENSENSE1Fitted',
                     'INVENSENSE2Fitted', 'XSENSQw', 'XSENSQx', 'XSENSQy',
                     'XSENSQz',
                    # Extension 1.2
                     'MON5VMRHigh', 'MON5VMRLow',
                   ),
        ( 1, 3 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
                     'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
                     'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
                     'MONSER5VSRInput', 'CHIMUFitted', 'CHIMUQw', 'CHIMUQx',
                     'CHIMUQy', 'CHIMUQz', 'XSENSFitted', 'INVENSENSE1Fitted',
                     'INVENSENSE2Fitted', 'XSENSQw', 'XSENSQx', 'XSENSQy',
                     'XSENSQz', 'MON5VMRHigh', 'MON5VMRLow',
                    # Extension 1.3
                     'INVENSENSE1Qw', 'INVENSENSE1Qx', 'INVENSENSE1Qy', 'INVENSENSE1Qz',
                     'INVENSENSE2Qw', 'INVENSENSE2Qx', 'INVENSENSE2Qy', 'INVENSENSE2Qz',
                     'INVENSENSE1Version2Fitted', 'INVENSENSE2Version2Fitted',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
        'InternalADCVREF', 'MONNMEA2K12VN2RShunt', 'MONNMEA2K12VNRHigh', 'MONNMEA2K12VNRLow',
        'MONNMEA2K5VNRHigh', 'MONNMEA2K5VNRLow', 'MONNMEA2K5VNRInput', 'MONSER12VS2RShunt',
        'MONSER12VSRHigh', 'MONSER12VSRLow', 'MONSER5VSRHigh', 'MONSER5VSRLow',
        'MONSER5VSRInput', 'CHIMUFitted', 'CHIMUQw', 'CHIMUQx',
        'CHIMUQy', 'CHIMUQz', 'XSENSFitted', 'INVENSENSE1Fitted',
        'INVENSENSE2Fitted',
        # Extension 1.1
        'XSENSQw', 'XSENSQx', 'XSENSQy', 'XSENSQz',
        # Extension 1.2
        'MON5VMRHigh', 'MON5VMRLow',
        # Extension 1.3
        'INVENSENSE1Qw', 'INVENSENSE1Qx', 'INVENSENSE1Qy', 'INVENSENSE1Qz',
        'INVENSENSE2Qw', 'INVENSENSE2Qx', 'INVENSENSE2Qy', 'INVENSENSE2Qz',
        'INVENSENSE1Version2Fitted', 'INVENSENSE2Version2Fitted',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VCRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VCRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VCRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VCRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MONNMEA2K12VN2RShunt'                            : HJTypes.ResistanceSuperLow.Values.Error.value,
        'MONNMEA2K12VNRHigh'                              : HJTypes.ResistanceHigh.Values.Error.value,
        'MONNMEA2K12VNRLow'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'MONNMEA2K5VNRHigh'                               : HJTypes.ResistanceHigh.Values.Error.value,
        'MONNMEA2K5VNRLow'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'MONNMEA2K5VNRInput'                              : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSER12VS2RShunt'                               : HJTypes.ResistanceSuperLow.Values.Error.value,
        'MONSER12VSRHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSER12VSRLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSER5VSRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSER5VSRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSER5VSRInput'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'CHIMUFitted'                                     : 0,
        'CHIMUQw'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'CHIMUQx'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'CHIMUQy'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'CHIMUQz'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'XSENSFitted'                                     : 0,
        'INVENSENSE1Fitted'                               : 0,
        'INVENSENSE2Fitted'                               : 0,
        # Extension 1.1
        'XSENSQw'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'XSENSQx'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'XSENSQy'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'XSENSQz'                                         : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        # Extension 1.2
        'MON5VMRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VMRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        # Extension 1.3
        'INVENSENSE1Qw'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE1Qx'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE1Qy'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE1Qz'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE2Qw'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE2Qx'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE2Qy'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE2Qz'                                   : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSE1Version2Fitted'                       : 0,
        'INVENSENSE2Version2Fitted'                       : 0,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

