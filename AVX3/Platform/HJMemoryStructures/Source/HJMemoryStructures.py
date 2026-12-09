""" Environment Hardware Table Memory Structures for HJMemoryStructures micros.
"""

from .Generated.HJMemoryStructures.ESCUethEnvironmentHardwareTable import *
from .Generated.HJMemoryStructures.ESCUmainEnvironmentHardwareTable import *


environment_descriptor_map = {
        "E13_ESCUmainF303"   : "ESCUmain",
        "E14_ESCUethF469"    : "ESCUeth",
}


environment_hardware_tables = {
        "ESCUeth"           : ESCUethEnvironmentHardwareTable,
        "ESCUmain"          : ESCUmainEnvironmentHardwareTable,
}


def get_environment_hardware_table_class(name):
    name = name if name not in environment_descriptor_map else environment_descriptor_map[name]
    if name not in environment_hardware_tables:
        raise NameError("Device Type {} does not have an Environment Hardware Table defined in HJMemoryStructures.".format(name))
    return environment_hardware_tables[name]
