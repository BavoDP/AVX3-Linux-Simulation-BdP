/// Environment Hardware Table Memory Structure for the PCUmain-V2.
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
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLPCUmainV2EnvironmentHardwareTable.cpp Definitions/PCUmainV2EnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUmainV2EnvironmentHardwareTable.h"

using namespace HamJet::Structures::AVX3MemoryStructures;


// Local functions
const PCUmainV2EnvironmentHardwareTable* PCUmainV2EnvironmentHardwareTable::Get()
{
    return (PCUmainV2EnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
