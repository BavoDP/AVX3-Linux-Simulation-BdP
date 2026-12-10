/// Class providing access to population data for the XIUxi device.
/// The data is read from the XIUxiEnvironmentHardwareTable
///
/// @file   XIUxiPopulation.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Population/XIUxiPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUxiPopulation::MON5VABRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUxiPopulation::MON5VABRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUxiPopulation::MON5VXRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUxiPopulation::MON5VXRLow;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> XIUxiPopulation::ILLUMINATIONREFRShunt;
SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> XIUxiPopulation::ILLUMINATIONAINRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUxiPopulation::ILLUMINATIONAINRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUxiPopulation::ILLUMINATIONAINRLow;
// IMPORTANT: Value is targeted to 1st production units shipped without extended tables
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> XIUxiPopulation::ILLUMINATIONAINRInput;

ErrorNo XIUxiPopulation::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::XIUxiEnvironmentHardwareTable* XIUxiPopulation::_pxiuxiEnvironmentHardwareTable = nullptr;

// Local functions
void XIUxiPopulation::Init()
{
    _pxiuxiEnvironmentHardwareTable = XIUxiEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < XIUxiEnvironmentHardwareTable::FormatMinor)
    // Once XIUxiEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( XIUxiEnvironmentHardwareTable::FormatMinor == 0, "XIUxiEnvironmentHardwareTable validation requires updating" );

    if ( _pxiuxiEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pxiuxiEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pxiuxiEnvironmentHardwareTable->Header, XIUxiEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pxiuxiEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void XIUxiPopulation::UpdateFrom1v0()
{
    MON5VABRHigh = _pxiuxiEnvironmentHardwareTable->MON5VABRHigh;
    MON5VABRLow = _pxiuxiEnvironmentHardwareTable->MON5VABRLow;
    MON5VXRHigh = _pxiuxiEnvironmentHardwareTable->MON5VXRHigh;
    MON5VXRLow = _pxiuxiEnvironmentHardwareTable->MON5VXRLow;
    ILLUMINATIONREFRShunt = _pxiuxiEnvironmentHardwareTable->ILLUMINATIONREFRShunt;
    ILLUMINATIONAINRShunt = _pxiuxiEnvironmentHardwareTable->ILLUMINATIONAINRShunt;
    ILLUMINATIONAINRHigh = _pxiuxiEnvironmentHardwareTable->ILLUMINATIONAINRHigh;
    ILLUMINATIONAINRLow = _pxiuxiEnvironmentHardwareTable->ILLUMINATIONAINRLow;
    // 200000 Ohm
    ILLUMINATIONAINRInput = 20000;
}

void XIUxiPopulation::LockInterface()
{
    MON5VABRHigh.Lock();
    MON5VABRLow.Lock();
    MON5VXRHigh.Lock();
    MON5VXRLow.Lock();
    ILLUMINATIONREFRShunt.Lock();
    ILLUMINATIONAINRShunt.Lock();
    ILLUMINATIONAINRHigh.Lock();
    ILLUMINATIONAINRLow.Lock();
    ILLUMINATIONAINRInput.Lock();
}
