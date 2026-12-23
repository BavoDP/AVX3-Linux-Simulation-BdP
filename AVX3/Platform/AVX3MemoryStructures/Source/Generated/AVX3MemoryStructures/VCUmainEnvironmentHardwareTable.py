""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the VCUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/VCUmainEnvironmentHardwareTable.py Definitions/VCUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class VCUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the VCUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 1 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHH',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHHHBBbb llll',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MONSTN48VRShunt', 'MONSTN5VRShunt', 'MONEXT48VRShunt', 'InternalADCVREF',
                     'MONSTN5VRHigh', 'MONSTN5VRLow',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MONSTN48VRShunt', 'MONSTN5VRShunt', 'MONEXT48VRShunt', 'InternalADCVREF',
                     'MONSTN5VRHigh', 'MONSTN5VRLow',
                    # Extension 1.1
                     'INVENSENSEVersion1Fitted', 'INVENSENSEVersion2Fitted', 'FILL', 'FILL',
                     'INVENSENSEQw', 'INVENSENSEQx', 'INVENSENSEQy', 'INVENSENSEQz',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHH',
        ( 1, 1 ) : '2xHLLLHHHHHHHHHHBBxx llll',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MONSTN48VRShunt', 'MONSTN5VRShunt', 'MONEXT48VRShunt', 'InternalADCVREF',
                     'MONSTN5VRHigh', 'MONSTN5VRLow',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MONSTN48VRShunt', 'MONSTN5VRShunt', 'MONEXT48VRShunt', 'InternalADCVREF',
                     'MONSTN5VRHigh', 'MONSTN5VRLow',
                    # Extension 1.1
                     'INVENSENSEVersion1Fitted', 'INVENSENSEVersion2Fitted', 'INVENSENSEQw', 'INVENSENSEQx',
                     'INVENSENSEQy', 'INVENSENSEQz',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
        'MONSTN48VRShunt', 'MONSTN5VRShunt', 'MONEXT48VRShunt', 'InternalADCVREF',
        'MONSTN5VRHigh', 'MONSTN5VRLow',
        # Extension 1.1
        'INVENSENSEVersion1Fitted', 'INVENSENSEVersion2Fitted', 'INVENSENSEQw', 'INVENSENSEQx',
        'INVENSENSEQy', 'INVENSENSEQz',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSTN48VRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'MONSTN5VRShunt'                                  : HJTypes.ResistanceSuperLow.Values.Error.value,
        'MONEXT48VRShunt'                                 : HJTypes.ResistanceSuperLow.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MONSTN5VRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSTN5VRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        # Extension 1.1
        'INVENSENSEVersion1Fitted'                        : 0,
        'INVENSENSEVersion2Fitted'                        : 0,
        'INVENSENSEQw'                                    : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSEQx'                                    : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSEQy'                                    : HJTypes.UnityScalarBipolarLong.Values.Error.value,
        'INVENSENSEQz'                                    : HJTypes.UnityScalarBipolarLong.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

