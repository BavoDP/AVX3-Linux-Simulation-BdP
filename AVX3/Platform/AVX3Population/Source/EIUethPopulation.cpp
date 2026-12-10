/// Class providing access to population data for the EIUeth device.
/// The data is read from the EIUethEnvironmentHardwareTable
///

// Includes
#include "AVX3Population/EIUethPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::NotFitted> EIUethPopulation::MON5VERHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::NotFitted> EIUethPopulation::MON5VERLow;

ErrorNo EIUethPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::EIUethEnvironmentHardwareTable* EIUethPopulation::_peiuethEnvironmentHardwareTable = nullptr;

// Local functions
void EIUethPopulation::Init()
{
    _peiuethEnvironmentHardwareTable = EIUethEnvironmentHardwareTable::Get();

    if (_peiuethEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_peiuethEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_peiuethEnvironmentHardwareTable->Header, EIUethEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else if ( _peiuethEnvironmentHardwareTable->Header.Format.Minor < EIUethEnvironmentHardwareTable::FormatMinor )
    {
        // Some fields are OK. Keep defaults for all others
        Status = ErrorTruncated;
    }
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_peiuethEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void EIUethPopulation::UpdateFrom1v0()
{
    MON5VERHigh = _peiuethEnvironmentHardwareTable->MON5VERHigh;
    MON5VERLow = _peiuethEnvironmentHardwareTable->MON5VERLow;
}

void EIUethPopulation::LockInterface()
{
    MON5VERHigh.Lock();
    MON5VERLow.Lock();
}
