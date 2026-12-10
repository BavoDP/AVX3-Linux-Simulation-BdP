/// Environment Hardware Table Memory Structure for the PCUbackup-V2.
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
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLPCUbackupV2EnvironmentHardwareTable.cpp Definitions/PCUbackupV2EnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUbackupV2EnvironmentHardwareTable.h"

using namespace HamJet::Structures::AVX3MemoryStructures;


// Local functions
const PCUbackupV2EnvironmentHardwareTable* PCUbackupV2EnvironmentHardwareTable::Get()
{
    return (PCUbackupV2EnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
