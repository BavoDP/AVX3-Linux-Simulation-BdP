/// Environment Hardware Table Memory Structure for the SDUapi.
/// RACTL specific definitions.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLSDUapiEnvironmentHardwareTable.cpp Definitions/SDUapiEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/SDUapiEnvironmentHardwareTable.h"

using namespace HamJet::Structures::AVX3MemoryStructures;


// Local functions
const SDUapiEnvironmentHardwareTable* SDUapiEnvironmentHardwareTable::Get()
{
    return (SDUapiEnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
