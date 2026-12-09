/// Class providing access to population data for the GPIUmain device.
/// The data is read from the GPIUmainEnvironmentHardwareTable.
///

// Includes
#include "AVX3Population/GPIUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::MON3V3MRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::MON3V3MRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::AIOMON14V7RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> GPIUmainPopulation::AIOMON14V7RLow;
SmartType<ResistanceVeryLow::BaseT, ResistanceVeryLow::Error> GPIUmainPopulation::AIN1RShunt;
SmartType<ResistanceVeryLow::BaseT, ResistanceVeryLow::Error> GPIUmainPopulation::AIN2RShunt;
SmartType<ResistanceVeryLow::BaseT, ResistanceVeryLow::Error> GPIUmainPopulation::AIOMonitorRShunt;

ErrorNo GPIUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::GPIUmainEnvironmentHardwareTable* GPIUmainPopulation::_ptableData = nullptr;


// Local functions
void GPIUmainPopulation::Init()
{
    _ptableData = GPIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < GPIUmainEnvironmentHardwareTable::FormatMinor)
    // Once GPIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( GPIUmainEnvironmentHardwareTable::FormatMinor == 0, "GPIUmainEnvironmentHardwareTable validation requires updating" );

    if ( ( _ptableData == nullptr ) || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ptableData->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ptableData->Header, GPIUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format.
        Status = ErrorVersion;
    }
    else
    {
        /// Everything is OK
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ( ( Status == ErrorOK ) || ( Status == ErrorTruncated ) )
    {
        if ( _ptableData->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void GPIUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _ptableData->MON48VRHigh;
    MON48VRLow = _ptableData->MON48VRLow;
    MON5VRHigh = _ptableData->MON5VRHigh;
    MON5VRLow = _ptableData->MON5VRLow;
    MON3V3MRHigh = _ptableData->MON3V3MRHigh;
    MON3V3MRLow = _ptableData->MON3V3MRLow;
    AIOMON14V7RHigh = _ptableData->AIOMON14V7RHigh;
    AIOMON14V7RLow = _ptableData->AIOMON14V7RLow;
    AIN1RShunt = _ptableData->AIN1RShunt;
    AIN2RShunt = _ptableData->AIN2RShunt;
    AIOMonitorRShunt = _ptableData->AIOMonitorRShunt;
}

void GPIUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON3V3MRHigh.Lock();
    MON3V3MRLow.Lock();
    AIOMON14V7RHigh.Lock();
    AIOMON14V7RLow.Lock();
    AIN1RShunt.Lock();
    AIN2RShunt.Lock();
    AIOMonitorRShunt.Lock();
}
