/// Environment Hardware Table - Win32 implementation of helper methods
//// for validating environment hardware tables.
///

#include "HJMemoryStructures/EnvironmentHardwareTable.h"

using namespace HamJet::Structures::HJMemoryStructures;

bool EnvironmentHardwareTable::IsLengthValid(const EnvironmentHardwareTable::Header* pheader)
{
    // Assume length is valid
    (void)pheader;
    return true;
}

/// Check CRC of the Environment Identity Table. Not implemented for Win32 as the
/// insertion of the CRC into the structure is not implemented.
bool EnvironmentHardwareTable::IsCRCValid(const EnvironmentHardwareTable::Header* pheader)
{
    // Assume data is valid
    (void)pheader;
    return true;
}
