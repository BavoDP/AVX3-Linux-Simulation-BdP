/// Class providing access to population data for the NTU main device.
/// The data is read from the NTUmainEnvironmentHardwareTable
///
/// @file   NTUmainPopulation.cpp
/// @date   05/08/2016
///

// Includes
#include "AVX3Population/NTUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> NTUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> NTUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> NTUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> NTUmainPopulation::MON5VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> NTUmainPopulation::MONSTNIN48VRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> NTUmainPopulation::MONSTNOUT48VRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> NTUmainPopulation::MONSTNOUT5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> NTUmainPopulation::MONSTNOUT5VRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error>NTUmainPopulation::MONSTNOUT5VRShunt;
// IMPORTANT: Value is targeted to 1st production units shipped without extended tables
SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, ResistanceHigh::Error> NTUmainPopulation::MONSTNOUT5VRInput;
ErrorNo NTUmainPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::NTUmainEnvironmentHardwareTable *NTUmainPopulation::_pntumainEnvironmentHardwareTable = nullptr;

// Local functions
void NTUmainPopulation::Init()
{
    _pntumainEnvironmentHardwareTable = NTUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < NTUmainEnvironmentHardwareTable::FormatMinor)
    // Once NTUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( NTUmainEnvironmentHardwareTable::FormatMinor == 0, "NTUmainEnvironmentHardwareTable validation requires updating" );

    if ( _pntumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pntumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pntumainEnvironmentHardwareTable->Header, NTUmainEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pntumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void NTUmainPopulation::UpdateFrom1v0()
{
    MON48VRHigh = _pntumainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pntumainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pntumainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pntumainEnvironmentHardwareTable->MON5VRLow;
    MONSTNIN48VRShunt = _pntumainEnvironmentHardwareTable->MONSTNIN48VRShunt;
    MONSTNOUT48VRShunt = _pntumainEnvironmentHardwareTable->MONSTNOUT48VRShunt;
    MONSTNOUT5VRHigh = _pntumainEnvironmentHardwareTable->MONSTNOUT5VRHigh;
    MONSTNOUT5VRLow = _pntumainEnvironmentHardwareTable->MONSTNOUT5VRLow;
    MONSTNOUT5VRShunt = _pntumainEnvironmentHardwareTable->MONSTNOUT5VRShunt;
    // 200000 Ohm
    MONSTNOUT5VRInput = 20000;
}

void NTUmainPopulation::LockInterface()
{
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MONSTNIN48VRShunt.Lock();
    MONSTNOUT48VRShunt.Lock();
    MONSTNOUT5VRHigh.Lock();
    MONSTNOUT5VRLow.Lock();
    MONSTNOUT5VRShunt.Lock();
    MONSTNOUT5VRInput.Lock();
}
