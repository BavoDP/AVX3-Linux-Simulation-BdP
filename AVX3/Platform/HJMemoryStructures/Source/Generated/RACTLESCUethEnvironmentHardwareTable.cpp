/// Environment Hardware Table Memory Structure for the ESCUeth (EIU PCB 117908).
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
///     -t Templates/RACTLMemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/RACTLESCUethEnvironmentHardwareTable.cpp Definitions/ESCUethEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "HJMemoryStructures/ESCUethEnvironmentHardwareTable.h"

using namespace HamJet::Structures::HJMemoryStructures;


// Local functions
const ESCUethEnvironmentHardwareTable* ESCUethEnvironmentHardwareTable::Get()
{
    return (ESCUethEnvironmentHardwareTable*) &__environment_hardware_table_start__;
}
