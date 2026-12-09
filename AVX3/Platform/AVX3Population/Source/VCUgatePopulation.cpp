/// Class providing access to population data for the VCUgate device.
/// The data is read from the VCUgateEnvironmentHardwareTable
///
/// @file   VCUgatePopulation.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Population/VCUgatePopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUgatePopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUgatePopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUgatePopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> VCUgatePopulation::MON5VRLow;
ErrorNo VCUgatePopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::VCUgateEnvironmentHardwareTable* VCUgatePopulation::_pvcugateEnvironmentHardwareTable = nullptr;

// Local functions
void VCUgatePopulation::Init()
{
    _pvcugateEnvironmentHardwareTable = VCUgateEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < VCUgateEnvironmentHardwareTable::FormatMinor)
    // Once VCUgateEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( VCUgateEnvironmentHardwareTable::FormatMinor == 0, "VCUgateEnvironmentHardwareTable validation requires updating" );

    if ( _pvcugateEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pvcugateEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pvcugateEnvironmentHardwareTable->Header, VCUgateEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pvcugateEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void VCUgatePopulation::UpdateFrom1v0()
{
    MON48VRHigh = _pvcugateEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pvcugateEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pvcugateEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pvcugateEnvironmentHardwareTable->MON5VRLow;
}

void VCUgatePopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
}