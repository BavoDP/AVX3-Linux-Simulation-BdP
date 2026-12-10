/// Environment Hardware Table Memory Structure for the PCUbackup.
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
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLPCUbackupEnvironmentHardwareTable.cpp Definitions/PCUbackupEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUbackupEnvironmentHardwareTable.h"

using namespace HamJet::Structures::AVX3MemoryStructures;


// Local functions
const PCUbackupEnvironmentHardwareTable* PCUbackupEnvironmentHardwareTable::Get()
{
    return (PCUbackupEnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
