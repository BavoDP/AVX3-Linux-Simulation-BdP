/// Class providing access to population data for the XIUmain device.
/// The data is read from the XIUmainEnvironmentHardwareTable
///
/// @file   XIUmainPopulation.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Population/XIUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUmainPopulation::MON5VXRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUmainPopulation::MON5VXRLow;

ErrorNo XIUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::XIUmainEnvironmentHardwareTable* XIUmainPopulation::_pxiumainEnvironmentHardwareTable = nullptr;

// Local functions
void XIUmainPopulation::Init()
{
    _pxiumainEnvironmentHardwareTable = XIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < XIUmainEnvironmentHardwareTable::FormatMinor)
    // Once XIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( XIUmainEnvironmentHardwareTable::FormatMinor == 0, "XIUmainEnvironmentHardwareTable validation requires updating" );

    if ( _pxiumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pxiumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pxiumainEnvironmentHardwareTable->Header, XIUmainEnvironmentHardwareTable::FormatMajor ) )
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
    if ( Status == ErrorOK )
    {
        if ( _pxiumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}


void XIUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _pxiumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pxiumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pxiumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pxiumainEnvironmentHardwareTable->MON5VRLow;
    MON5VXRHigh = _pxiumainEnvironmentHardwareTable->MON5VXRHigh;
    MON5VXRLow = _pxiumainEnvironmentHardwareTable->MON5VXRLow;
}

void XIUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON5VXRHigh.Lock();
    MON5VXRLow.Lock();
}