""" Python implementation of Data Structure for program (Flash) memory used by Bootloader/HJProgrammer and Applications.
    Environment Hardware Table Memory Structure for the JCUmain.
    This structure contains calibration and population data.

    Automagically generated - Do not edit!

    Generator:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
    XML Model:
        BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
    Generator Command Line:
        -t Templates/MemoryStructure.py.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/AVX3MemoryStructures/JCUmainEnvironmentHardwareTable.py Definitions/JCUmainEnvironmentHardwareTable.xml

"""
from ...AVX3HardwareTableStructure import AVX3HardwareTableStructure
from HJTypes.Source.Generated.HJTypes import Types as HJTypes


class JCUmainEnvironmentHardwareTable(AVX3HardwareTableStructure):
    """ Environment Hardware Table Memory Structure for the JCUmain.
        This structure contains calibration and population data.
    """

    # Format:    ( Major, Minor )
    DEFAULT_FORMAT = ( 1, 3 )

    pack_formats = {
        ( 1, 0 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH bb',
        ( 1, 1 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH bbHH',
        ( 1, 2 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH bbHHHH',
        ( 1, 3 ) : 'BBHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH bbHHHHHHHHHHH bb',
    }
    pack_fields = {
        ( 1, 0 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
        ( 1, 1 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt', 'FILL', 'FILL',
                    # Extension 1.1
                     'FLEX4TO20MARHigh', 'FLEX4TO20MARLow',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
        ( 1, 2 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt', 'FILL', 'FILL', 'FLEX4TO20MARHigh',
                     'FLEX4TO20MARLow',
                    # Extension 1.2
                     'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold',
                    # Extra fill so that CRC is over a multiple of 32 bits
                    # None required!
                   ),
        ( 1, 3 ) : ( 'formatMinor', 'formatMajor', 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt', 'FILL', 'FILL', 'FLEX4TO20MARHigh',
                     'FLEX4TO20MARLow', 'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold',
                    # Extension 1.3
                     'FLEXRESVoltageToResistanceCoefficientC', 'FLEXRESVoltageToResistanceCoefficientM', 'SimpleSwitchOffThreshold', 'FLEX4TO20MAUnpluggedThresholdLow',
                     'FLEX4TO20MAUnpluggedThresholdHigh', 'FLEXRESUnpluggedThresholdLow', 'FLEXRESUnpluggedThresholdHigh',
                    # Extra fill so that CRC is over a multiple of 32 bits
                     'FILL', 'FILL', 
                   ),
    }

    # For now, we assume 'Format' consists of two 8-bit values at the START of the data.
    # It is pulled out first and thus is not part of the unpack formats.
    # Just note that this is an ASSUMPTION and may change later...
    unpack_formats = {
        ( 1, 0 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH xx',
        ( 1, 1 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH xxHH',
        ( 1, 2 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH xxHHHH',
        ( 1, 3 ) : '2xHLLLHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHHH xxHHHHHHHHHHH xx',
    }
    unpack_fields = {
        ( 1, 0 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt',
                   ),
        ( 1, 1 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt',
                    # Extension 1.1
                     'FLEX4TO20MARHigh', 'FLEX4TO20MARLow',
                   ),
        ( 1, 2 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt', 'FLEX4TO20MARHigh', 'FLEX4TO20MARLow',
                    # Extension 1.2
                     'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold',
                   ),
        ( 1, 3 ) : ( 'length', 'crcValue', 'crcEndAddress', 'baseAddress',
                     'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
                     'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
                     'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
                     'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
                     'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
                     'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
                     'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
                     'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
                     'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
                     'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
                     'SNSREVDNRShunt', 'FLEX4TO20MARHigh', 'FLEX4TO20MARLow', 'TTLSwitchOnThreshold',
                     'TTLSwitchOffThreshold',
                    # Extension 1.3
                     'FLEXRESVoltageToResistanceCoefficientC', 'FLEXRESVoltageToResistanceCoefficientM', 'SimpleSwitchOffThreshold', 'FLEX4TO20MAUnpluggedThresholdLow',
                     'FLEX4TO20MAUnpluggedThresholdHigh', 'FLEXRESUnpluggedThresholdLow', 'FLEXRESUnpluggedThresholdHigh',
                   ),
    }

    settable_fields = (
        'crcValue',
        'format',       # Yes, 'format' IS over-ridable
        'MON48VRHigh', 'MON48VRLow', 'MON5VRHigh', 'MON5VRLow',
        'MON13V6RHigh', 'MON13V6RLow', 'MON12VRHigh', 'MON12VRLow',
        'MONPOS5VRHigh', 'MONPOS5VRLow', 'STRRHigh', 'STRRLow',
        'REVRHigh', 'REVRLow', 'MONSNS5VRHigh', 'MONSNS5VRLow',
        'MONJHPU5VRHigh', 'MONJHPU5VRLow', 'MONFLEX12VRHigh', 'MONFLEX12VRLow',
        'MONRPM12VRHigh', 'MONRPM12VRLow', 'FLEX4TO20MARSense', 'FLEX4TO20MAGain',
        'JHPUTEMPRHigh', 'JHPUTEMPRLow', 'JHPUTEMPGain', 'JHPULVLRHigh',
        'JHPULVLRLow', 'JHPULVLGain', 'BRNGLVLRHigh', 'BRNGLVLRLow',
        'BRNGLVLGain', 'DeprecatedFLEXRESCoefficienta2', 'DeprecatedFLEXRESCoefficientb1', 'DeprecatedFLEXRESCoefficientc0',
        'InternalADCVREF', 'SNSSTRPORTRShunt', 'SNSSTRSTBDRShunt', 'SNSREVUPRShunt',
        'SNSREVDNRShunt',
        # Extension 1.1
        'FLEX4TO20MARHigh', 'FLEX4TO20MARLow',
        # Extension 1.2
        'TTLSwitchOnThreshold', 'TTLSwitchOffThreshold',
        # Extension 1.3
        'FLEXRESVoltageToResistanceCoefficientC', 'FLEXRESVoltageToResistanceCoefficientM', 'SimpleSwitchOffThreshold', 'FLEX4TO20MAUnpluggedThresholdLow',
        'FLEX4TO20MAUnpluggedThresholdHigh', 'FLEXRESUnpluggedThresholdLow', 'FLEXRESUnpluggedThresholdHigh',
    )

    defaults = {
        'crcValue'                                        : 0xFFFFFFFF,
        'MON48VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON48VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRHigh'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MON5VRLow'                                       : HJTypes.ResistanceHigh.Values.Error.value,
        'MON13V6RHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MON13V6RLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON12VRHigh'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'MON12VRLow'                                      : HJTypes.ResistanceHigh.Values.Error.value,
        'MONPOS5VRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MONPOS5VRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'STRRHigh'                                        : HJTypes.ResistanceHigh.Values.Error.value,
        'STRRLow'                                         : HJTypes.ResistanceHigh.Values.Error.value,
        'REVRHigh'                                        : HJTypes.ResistanceHigh.Values.Error.value,
        'REVRLow'                                         : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSNS5VRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MONSNS5VRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'MONJHPU5VRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'MONJHPU5VRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'MONFLEX12VRHigh'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        'MONFLEX12VRLow'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'MONRPM12VRHigh'                                  : HJTypes.ResistanceHigh.Values.Error.value,
        'MONRPM12VRLow'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'FLEX4TO20MARSense'                               : HJTypes.ResistanceVeryLow.Values.Error.value,
        'FLEX4TO20MAGain'                                 : HJTypes.Gain.Values.Error.value,
        'JHPUTEMPRHigh'                                   : HJTypes.ResistanceHigh.Values.Error.value,
        'JHPUTEMPRLow'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'JHPUTEMPGain'                                    : HJTypes.Gain.Values.Error.value,
        'JHPULVLRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'JHPULVLRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'JHPULVLGain'                                     : HJTypes.Gain.Values.Error.value,
        'BRNGLVLRHigh'                                    : HJTypes.ResistanceHigh.Values.Error.value,
        'BRNGLVLRLow'                                     : HJTypes.ResistanceHigh.Values.Error.value,
        'BRNGLVLGain'                                     : HJTypes.Gain.Values.Error.value,
        'DeprecatedFLEXRESCoefficienta2'                  : HJTypes.Gain.Values.Error.value,
        'DeprecatedFLEXRESCoefficientb1'                  : HJTypes.Gain.Values.Error.value,
        'DeprecatedFLEXRESCoefficientc0'                  : HJTypes.Gain.Values.Error.value,
        'InternalADCVREF'                                 : HJTypes.Voltage.Values.Error.value,
        'SNSSTRPORTRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'SNSSTRSTBDRShunt'                                : HJTypes.ResistanceSuperLow.Values.Error.value,
        'SNSREVUPRShunt'                                  : HJTypes.ResistanceSuperLow.Values.Error.value,
        'SNSREVDNRShunt'                                  : HJTypes.ResistanceSuperLow.Values.Error.value,
        # Extension 1.1
        'FLEX4TO20MARHigh'                                : HJTypes.ResistanceHigh.Values.Error.value,
        'FLEX4TO20MARLow'                                 : HJTypes.ResistanceHigh.Values.Error.value,
        # Extension 1.2
        'TTLSwitchOnThreshold'                            : HJTypes.Voltage.Values.Error.value,
        'TTLSwitchOffThreshold'                           : HJTypes.Voltage.Values.Error.value,
        # Extension 1.3
        'FLEXRESVoltageToResistanceCoefficientC'          : HJTypes.ResistanceVeryLow.Values.Error.value,
        'FLEXRESVoltageToResistanceCoefficientM'          : HJTypes.Gain.Values.Error.value,
        'SimpleSwitchOffThreshold'                        : HJTypes.Voltage.Values.Error.value,
        'FLEX4TO20MAUnpluggedThresholdLow'                : HJTypes.Voltage.Values.Error.value,
        'FLEX4TO20MAUnpluggedThresholdHigh'               : HJTypes.Voltage.Values.Error.value,
        'FLEXRESUnpluggedThresholdLow'                    : HJTypes.Voltage.Values.Error.value,
        'FLEXRESUnpluggedThresholdHigh'                   : HJTypes.Voltage.Values.Error.value,
    }

    def __init__(self, byte_order, address, data=None, verify=False):
        super().__init__(byte_order, address, data, verify)

