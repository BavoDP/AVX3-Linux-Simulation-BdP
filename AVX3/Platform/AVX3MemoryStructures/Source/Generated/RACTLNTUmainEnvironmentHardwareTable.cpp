/// Environment Hardware Table Memory Structure for the NTUmain.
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
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLNTUmainEnvironmentHardwareTable.cpp Definitions/NTUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/NTUmainEnvironmentHardwareTable.h"

using namespace HamJet::Structures::AVX3MemoryStructures;


// Local functions
const NTUmainEnvironmentHardwareTable* NTUmainEnvironmentHardwareTable::Get()
{
    return (NTUmainEnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
