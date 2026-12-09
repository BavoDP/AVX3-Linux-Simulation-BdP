/// Class providing access to population data for the PCUbackup device.
/// The data is read from the PCUbackupEnvironmentHardwareTable
///
/// @file   PCUbackupPopulation.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Population/PCUbackupPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupPopulation::MON5VBKRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupPopulation::MON5VBKRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupPopulation::MON48VBKRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> PCUbackupPopulation::MON48VBKRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> PCUbackupPopulation::BACKUPBUS48VRShunt;
ErrorNo PCUbackupPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUbackupEnvironmentHardwareTable* PCUbackupPopulation::_ppcubackupEnvironmentHardwareTable = nullptr;

// Local functions
void PCUbackupPopulation::Init()
{
    _ppcubackupEnvironmentHardwareTable = PCUbackupEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < PCUbackupEnvironmentHardwareTable::FormatMinor)
    // Once PCUbackupEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( PCUbackupEnvironmentHardwareTable::FormatMinor == 0, "PCUbackupEnvironmentHardwareTable validation requires updating" );

    if ( _ppcubackupEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcubackupEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcubackupEnvironmentHardwareTable->Header, PCUbackupEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _ppcubackupEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void PCUbackupPopulation::UpdateFrom1v0()
{
    MON5VBKRHigh = _ppcubackupEnvironmentHardwareTable->MON5VBKRHigh;
    MON5VBKRLow = _ppcubackupEnvironmentHardwareTable->MON5VBKRLow;
    MON48VBKRHigh = _ppcubackupEnvironmentHardwareTable->MON48VBKRHigh;
    MON48VBKRLow = _ppcubackupEnvironmentHardwareTable->MON48VBKRLow;
    BACKUPBUS48VRShunt = _ppcubackupEnvironmentHardwareTable->BACKUPBUS48VRShunt;
}

void PCUbackupPopulation::LockInterface()
{
    MON5VBKRHigh.Lock();
    MON5VBKRLow.Lock();
    MON48VBKRHigh.Lock();
    MON48VBKRLow.Lock();
    BACKUPBUS48VRShunt.Lock();
}
