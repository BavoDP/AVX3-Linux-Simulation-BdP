/// Environment Hardware Table Memory Structure for the ESCUmain (EIU PCB 117908).
/// This structure contains calibration and population data.
/// RACTL specific definitions.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLESCUmainEnvironmentHardwareTable.cpp Definitions/ESCUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "HJMemoryStructures/ESCUmainEnvironmentHardwareTable.h"

using namespace HamJet::Structures::HJMemoryStructures;


// Local functions
const ESCUmainEnvironmentHardwareTable* ESCUmainEnvironmentHardwareTable::Get()
{
    return (ESCUmainEnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
