/// Environment Hardware Table Memory Structure for the EIUmain.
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
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLEIUmainEnvironmentHardwareTable.cpp Definitions/EIUmainEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/EIUmainEnvironmentHardwareTable.h"

using namespace HamJet::Structures::AVX3MemoryStructures;


// Local functions
const EIUmainEnvironmentHardwareTable* EIUmainEnvironmentHardwareTable::Get()
{
    return (EIUmainEnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
