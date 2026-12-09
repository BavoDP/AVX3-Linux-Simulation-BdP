/// Class providing access to population data for the MBU main device.
/// The data is read from the MBUmainEnvironmentHardwareTable
///
/// @file   MBUmainPopulation.cpp
/// @date   11/05/2016
///

// Includes
#include "AVX3Population/MBUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<bool, false> MBUmainPopulation::BTNVAFitted;
SmartType<bool, false> MBUmainPopulation::BTNSKFitted;
SmartType<bool, false> MBUmainPopulation::BTNTCFitted;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VMBRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VMBRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VMHRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VMHRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VMSRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> MBUmainPopulation::MON5VMSRLow;


ErrorNo MBUmainPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::MBUmainEnvironmentHardwareTable *MBUmainPopulation::_pmbumainEnvironmentHardwareTable = nullptr;

// Local functions
void MBUmainPopulation::Init()
{
    _pmbumainEnvironmentHardwareTable = MBUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < MBUmainEnvironmentHardwareTable::FormatMinor)
    // Once MBUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( MBUmainEnvironmentHardwareTable::FormatMinor == 0, "MBUmainEnvironmentHardwareTable validation requires updating" );

    if ( _pmbumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pmbumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pmbumainEnvironmentHardwareTable->Header, MBUmainEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pmbumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void MBUmainPopulation::UpdateFrom1v0()
{
    BTNVAFitted = _pmbumainEnvironmentHardwareTable->BTNVAFitted;
    BTNSKFitted = _pmbumainEnvironmentHardwareTable->BTNSKFitted;
    BTNTCFitted = _pmbumainEnvironmentHardwareTable->BTNTCFitted;

    MON48VRHigh = _pmbumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pmbumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pmbumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pmbumainEnvironmentHardwareTable->MON5VRLow;

    MON5VMBRHigh = _pmbumainEnvironmentHardwareTable->MON5VMBRHigh;
    MON5VMBRLow = _pmbumainEnvironmentHardwareTable->MON5VMBRLow;
    MON5VMHRHigh = _pmbumainEnvironmentHardwareTable->MON5VMHRHigh;
    MON5VMHRLow = _pmbumainEnvironmentHardwareTable->MON5VMHRLow;
    MON5VMSRHigh = _pmbumainEnvironmentHardwareTable->MON5VMSRHigh;
    MON5VMSRLow = _pmbumainEnvironmentHardwareTable->MON5VMSRLow;
}

void MBUmainPopulation::LockInterface()
{
    BTNVAFitted.Lock();
    BTNSKFitted.Lock();
    BTNTCFitted.Lock();

    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();

    MON5VMBRHigh.Lock();
    MON5VMBRLow.Lock();
    MON5VMHRHigh.Lock();
    MON5VMHRLow.Lock();
    MON5VMSRHigh.Lock();
    MON5VMSRLow.Lock();
}