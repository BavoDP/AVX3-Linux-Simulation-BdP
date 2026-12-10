/// Class providing access to population data for the EIUmain device.
/// The data is read from the EIUmainEnvironmentHardwareTable
///

// Includes
#include "AVX3Population/EIUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> EIUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> EIUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> EIUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> EIUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> EIUmainPopulation::MON3V3ERHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> EIUmainPopulation::MON3V3ERLow;

ErrorNo EIUmainPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::EIUmainEnvironmentHardwareTable* EIUmainPopulation::_peiumainEnvironmentHardwareTable = nullptr;

// Local functions
void EIUmainPopulation::Init()
{
    _peiumainEnvironmentHardwareTable = EIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < EIUmainEnvironmentHardwareTable::FormatMinor)
    // Once EIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(EIUmainEnvironmentHardwareTable::FormatMinor == 0, "EIUmainEnvironmentHardwareTable validation requires updating");

    if (_peiumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_peiumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_peiumainEnvironmentHardwareTable->Header, EIUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format.
        Status = ErrorVersion;
    }
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_peiumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void EIUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _peiumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _peiumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _peiumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _peiumainEnvironmentHardwareTable->MON5VRLow;
    MON3V3ERHigh = _peiumainEnvironmentHardwareTable->MON3V3ERHigh;
    MON3V3ERLow = _peiumainEnvironmentHardwareTable->MON3V3ERLow;
}

void EIUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON3V3ERHigh.Lock();
    MON3V3ERLow.Lock();
}
