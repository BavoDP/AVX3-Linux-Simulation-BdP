/// Environment Hardware Table: header structure definition
/// and static helper methods for validating environment
/// hardware tables.
///

#include "HJMemoryStructures/EnvironmentHardwareTable.h"

using namespace HamJet::Structures::HJMemoryStructures;

bool EnvironmentHardwareTable::IsValidFormat(const EnvironmentHardwareTable::Header* pheader, uint8_t formatMajor)
{
    if (pheader->Format.Major != formatMajor)
    {
        // Incompatible format - Either a major change (which breaks backward
        // compatiblity) or an older version of the expected major in which
        // we don't know which fields are not populated.
        return false;
    }
    return true;
}

bool EnvironmentHardwareTable::IsValidData(const EnvironmentHardwareTable::Header* pheader)
{
    if (!IsLengthValid(pheader))
    {
        // Improbable length
    }
    else if (!IsCRCValid(pheader))
    {
        // Invalid record
    }
    else
    {
        // All checks pass
        return true;
    }
    // At least one check failed
    return false;
}
