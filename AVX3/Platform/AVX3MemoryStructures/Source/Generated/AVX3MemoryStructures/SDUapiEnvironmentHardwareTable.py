""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the SDUapi.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/SDUapiEnvironmentHardwareTable.py Definitions/SDUapiEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class SDUapiEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the SDUapi.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHH bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'APIADCVREF', 'MONp15VIRHigh', 'MONp15VIRLow',
                     'MONp15VIGain', 'MONm15VIRHigh', 'MONm15VIRLow', 'MONm15VIGain',
                     'VINARHigh', 'VINARLow', 'VINAGain', 'VINBRHigh',
                     'VINBRLow', 'VINBGain', 'MON3V3IRHigh', 'MON3V3IRLow',
                     'MON3V3IGain',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHH xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
                     'InternalADCVREF', 'APIADCVREF', 'MONp15VIRHigh', 'MONp15VIRLow',
                     'MONp15VIGain', 'MONm15VIRHigh', 'MONm15VIRLow', 'MONm15VIGain',
                     'VINARHigh', 'VINARLow', 'VINAGain', 'VINBRHigh',
                     'VINBRLow', 'VINBGain', 'MON3V3IRHigh', 'MON3V3IRLow',
                     'MON3V3IGain',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VCRHigh', 'MON48VCRLow', 'MON5VCRHigh', 'MON5VCRLow',
        'InternalADCVREF', 'APIADCVREF', 'MONp15VIRHigh', 'MONp15VIRLow',
        'MONp15VIGain', 'MONm15VIRHigh', 'MONm15VIRLow', 'MONm15VIGain',
        'VINARHigh', 'VINARLow', 'VINAGain', 'VINBRHigh',
        'VINBRLow', 'VINBGain', 'MON3V3IRHigh', 'MON3V3IRLow',
        'MON3V3IGain',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VCRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VCRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VCRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VCRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'APIADCVREF'                                      : HJTypes.Voltage.Values.Error.value,
        'MONp15VIRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MONp15VIRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MONp15VIGain'                                    : HJTypes.Gain.Values.Error.value,
        'MONm15VIRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MONm15VIRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MONm15VIGain'                                    : HJTypes.Gain.Values.Error.value,
        'VINARHigh'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'VINARLow'                                        : HJTypes.ResistanceHigh.Values.Error.value,
        'VINAGain'                                        : HJTypes.Gain.Values.Error.value,
        'VINBRHigh'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'VINBRLow'                                        : HJTypes.ResistanceHigh.Values.Error.value,
        'VINBGain'                                        : HJTypes.Gain.Values.Error.value,
        'MON3V3IRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3IRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON3V3IGain'                                     : HJTypes.Gain.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

