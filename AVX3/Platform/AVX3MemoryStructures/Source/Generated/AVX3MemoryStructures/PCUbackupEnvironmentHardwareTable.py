""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the PCUbackup.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/PCUbackupEnvironmentHardwareTable.py Definitions/PCUbackupEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class PCUbackupEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the PCUbackup.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 0 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHH',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VBKRHigh', 'MON5VBKRLow', 'MON48VBKRHigh',
                     'MON48VBKRLow', 'BACKUPBUS48VRShunt',
                    # No extra fill required - already a multiple of 32 bits!
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHH',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'InternalADCVREF', 'MON5VBKRHigh', 'MON5VBKRLow', 'MON48VBKRHigh',
                     'MON48VBKRLow', 'BACKUPBUS48VRShunt',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'InternalADCVREF', 'MON5VBKRHigh', 'MON5VBKRLow', 'MON48VBKRHigh',
        'MON48VBKRLow', 'BACKUPBUS48VRShunt',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'MON5VBKRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VBKRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VBKRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VBKRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'BACKUPBUS48VRShunt'                              : HJTypes.ResistanceSuperLow.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

