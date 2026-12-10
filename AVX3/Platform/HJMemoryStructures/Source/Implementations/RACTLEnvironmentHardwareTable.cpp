/// Environment Hardware Table - RACTL implementation of helper methods
/// for validating environment hardware tables.
///

// Includes
#include <stddef.h>

#include "HJMemoryStructures/EnvironmentHardwareTable.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Structures::HJMemoryStructures;
using namespace HamJet::RTE::Utilities;


// Defines & Macros

bool EnvironmentHardwareTable::IsLengthValid(const EnvironmentHardwareTable::Header* pheader)
{
    _DEBUG_ASSERT_(pheader != nullptr);
    return pheader == nullptr ? false : ((pheader->Length <= (&__environment_hardware_table_end__ - &__environment_hardware_table_start__))
                                        && (pheader->BaseAddress < pheader->CRCData.EndAddress)
                                        && (pheader->Length <= (pheader->CRCData.EndAddress - pheader->BaseAddress)));
}

/// Check CRC of the Environment Hardware Table.
bool EnvironmentHardwareTable::IsCRCValid(const EnvironmentHardwareTable::Header* pheader)
{
    _DEBUG_ASSERT_(pheader != nullptr);

#if defined DEBUG
    return true;
#else
    if (pheader != nullptr)
    {
        uint32_t crcLength = pheader->CRCData.EndAddress - pheader->BaseAddress;
        CRC32STM crc((void*)pheader, crcLength, offsetof(EnvironmentHardwareTable::Header, CRCData.Value) + SIZE_OF(EnvironmentHardwareTable::Header, CRCData.Value));

        return crc.Hash() == pheader->CRCData.Value;
    }
    else
    {
        return false;
    }
#endif
}
