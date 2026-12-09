""" Environment Hardware Table Memory Structures for ALL AVX3 micros.
"""

from .Generated.AVX3MemoryStructures.ACUacEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.ACUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.BIUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.CCUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.CIUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.EIUethEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.EIUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.GPIUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.HRIUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.JCUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.LCUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.MBUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.NTUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.PCUbackupEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.PCUbackupV2EnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.PCUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.PCUmainV2EnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.SDUapiEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.SDUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.VCUgateEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.VCUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.XIUmainEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.XIUxiEnvironmentHardwareTable import *
from .Generated.AVX3MemoryStructures.xJUmainEnvironmentHardwareTable import *


# This is mapped by STRING so that AVX3MemoryStructures can stay non-dependent on AVX3Types
environment_descriptor_map = {
    'E1_CIUmainF303'        : "CIUmain",
    'E2_NTUmainF405'        : "NTUmain",
    'E3_VCUmainF405'        : "VCUmain",
    'E4_VCUgateF405'        : "VCUgate",
    'E5_SDUmainF405'        : "SDUmain",
    'E6_SDUapiF405'         : "SDUapi",
    'E8_CIUmainF303_v1'     : "CIUmain",
    'E9_NTUmainF405_v1'     : "NTUmain",
    'E10_VCUmainF405_v1'    : "VCUmain",
    'E11_VCUgateF405_v1'    : "VCUgate",
    'E12_SDUmainF405_v1'    : "SDUmain",
    'E13_SDUapiF405_v1'     : "SDUapi",
    'E15_JCUmainF405_v1'    : "JCUmain",
    'E17_XIUmainF303'       : "XIUmain",
    'E18_XIUxiF303'         : "XIUxi",
    'E19_XIUmainF303_v1'    : "XIUmain",
    'E20_XIUxiF303_v1'      : "XIUxi",
    'E21_PCUmainF405'       : "PCUmain",
    'E22_PCUbackupF405'     : "PCUbackup",
    'E23_PCUmainF405_v1'    : "PCUmain",
    'E24_PCUbackupF405_v1'  : "PCUbackup",
    'E25_BIUmainF303'       : "BIUmain",
    'E26_BIUmainF303_v1'    : "BIUmain",
    'E27_JCUmainF405'       : "JCUmain",
    'E28_MBUmainF405'       : "MBUmain",
    'E29_MBUmainF405_v1'    : "MBUmain",
    'E30_ACUmainF405'       : "ACUmain",
    'E32_ACUmainF405_v1'    : "ACUmain",
    'E33_ACUacF405'         : "ACUac",
    'E34_ACUacF405_v1'      : "ACUac",
    'E35_LCUmainF405'       : "LCUmain",
    'E36_LCUmainF405_v1'    : "LCUmain",
    'E54_LCUmainF405_v2'    : "LCUmain",
    'E38_PCUmainF405_v2'    : "PCUmainV2",
    'E39_PCUbackupF405_v2'  : "PCUbackupV2",
    'E40_GXIUmainF405_v1'   : "ACUmain",
    'E41_GXIUxiF405_v1'     : "ACUac",
    'E42_GPIUmainF405'      : "GPIUmain",
    'E43_GPIUmainF405_v1'   : "GPIUmain",
    'E44_xJUmainF405'       : "xJUmain",
    'E45_xJUmainF405_v1'    : "xJUmain",
    'E46_HRIUmainF405'      : "HRIUmain",
    'E47_HRIUmainF405_v1'   : "HRIUmain",
    'E48_EIUmainF303'       : "EIUmain",
    'E49_EIUmainF303_v1'    : "EIUmain",
    'E50_EIUethF469'        : "EIUeth",
    'E51_EIUethF469_v1'     : "EIUeth",
    'E52_CCUmainF469'       : "CCUmain",
    'E53_CCUmainF469_v1'    : "CCUmain",
}

environment_hardware_tables = {
        "ACUac"             : ACUacEnvironmentHardwareTable,
        "ACUmain"           : ACUmainEnvironmentHardwareTable,
        "BIUmain"           : BIUmainEnvironmentHardwareTable,
        "CCUmain"           : CCUmainEnvironmentHardwareTable,
        "CIUmain"           : CIUmainEnvironmentHardwareTable,
        "EIUeth"            : EIUethEnvironmentHardwareTable,
        "EIUmain"           : EIUmainEnvironmentHardwareTable,
        "GPIUmain"          : GPIUmainEnvironmentHardwareTable,
        "HRIUmain"          : HRIUmainEnvironmentHardwareTable,
        "JCUmain"           : JCUmainEnvironmentHardwareTable,
        "LCUmain"           : LCUmainEnvironmentHardwareTable,
        "MBUmain"           : MBUmainEnvironmentHardwareTable,
        "NTUmain"           : NTUmainEnvironmentHardwareTable,
        "PCUbackup"         : PCUbackupEnvironmentHardwareTable,
        "PCUbackupV2"       : PCUbackupV2EnvironmentHardwareTable,
        "PCUmain"           : PCUmainEnvironmentHardwareTable,
        "PCUmainV2"         : PCUmainV2EnvironmentHardwareTable,
        "SDUapi"            : SDUapiEnvironmentHardwareTable,
        "SDUmain"           : SDUmainEnvironmentHardwareTable,
        "VCUgate"           : VCUgateEnvironmentHardwareTable,
        "VCUmain"           : VCUmainEnvironmentHardwareTable,
        "XIUmain"           : XIUmainEnvironmentHardwareTable,
        "XIUxi"             : XIUxiEnvironmentHardwareTable,
        "xJUmain"           : xJUmainEnvironmentHardwareTable,
}


def get_environment_hardware_table_class( name ):
    name = name if name not in environment_descriptor_map else environment_descriptor_map[name]
    if not name in environment_hardware_tables:
        raise NameError( "Device Type {} does not have an Environment Hardware Table defined in AVX3.".format( name ) )
        return None
    return environment_hardware_tables[name]

