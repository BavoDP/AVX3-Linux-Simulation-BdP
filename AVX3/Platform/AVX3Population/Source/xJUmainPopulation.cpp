/// Class providing access to population data for the xJU main device.
/// The data is read from the xJUmainEnvironmentHardwareTable
///

// Includes
#include "AVX3Population/xJUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<bool, false> xJUmainPopulation::AxisRFitted;
SmartType<bool, false> xJUmainPopulation::AxisRSPIFitted;
SmartType<bool, false> xJUmainPopulation::AxisXFitted;
SmartType<bool, false> xJUmainPopulation::AxisXSPIFitted;
SmartType<bool, false> xJUmainPopulation::AxisYFitted;
SmartType<bool, false> xJUmainPopulation::AxisYSPIFitted;
SmartType<bool, false> xJUmainPopulation::BTNVAFitted;
SmartType<bool, false> xJUmainPopulation::BTNSKFitted;
SmartType<bool, false> xJUmainPopulation::BTNTCFitted;
SmartType<bool, false> xJUmainPopulation::DMSWFitted;
SmartType<bool, false> xJUmainPopulation::BEEPFitted;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> xJUmainPopulation::MON48VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> xJUmainPopulation::MON48VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> xJUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> xJUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> xJUmainPopulation::BUF5VCRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> xJUmainPopulation::BUF5VCRLow;

ErrorNo xJUmainPopulation::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::xJUmainEnvironmentHardwareTable *xJUmainPopulation::_pxJUmainEnvironmentHardwareTable = nullptr;

// Local functions
void xJUmainPopulation::Init()
{
    _pxJUmainEnvironmentHardwareTable = xJUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < xJUmainEnvironmentHardwareTable::FormatMinor)
    // Once xJUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( xJUmainEnvironmentHardwareTable::FormatMinor == 0, "xJUmainEnvironmentHardwareTable validation requires updating" );

    if ( _pxJUmainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pxJUmainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table.
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pxJUmainEnvironmentHardwareTable->Header, xJUmainEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pxJUmainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void xJUmainPopulation::UpdateFrom1v0()
{
    AxisRFitted = _pxJUmainEnvironmentHardwareTable->AxisRFitted;
    AxisRSPIFitted = _pxJUmainEnvironmentHardwareTable->AxisRSPIFitted;
    AxisXFitted = _pxJUmainEnvironmentHardwareTable->AxisXFitted;
    AxisXSPIFitted = _pxJUmainEnvironmentHardwareTable->AxisXSPIFitted;
    AxisYFitted = _pxJUmainEnvironmentHardwareTable->AxisYFitted;
    AxisYSPIFitted = _pxJUmainEnvironmentHardwareTable->AxisYSPIFitted;
    BTNVAFitted = _pxJUmainEnvironmentHardwareTable->BTNVAFitted;
    BTNSKFitted = _pxJUmainEnvironmentHardwareTable->BTNSKFitted;
    BTNTCFitted = _pxJUmainEnvironmentHardwareTable->BTNTCFitted;
    DMSWFitted = _pxJUmainEnvironmentHardwareTable->DMSWFitted;
    BEEPFitted = _pxJUmainEnvironmentHardwareTable->BEEPFitted;
    MON48VRHigh = _pxJUmainEnvironmentHardwareTable->MON48VRHigh;
    MON48VRLow = _pxJUmainEnvironmentHardwareTable->MON48VRLow;
    MON5VRHigh = _pxJUmainEnvironmentHardwareTable->MON5VRHigh;
    MON5VRLow = _pxJUmainEnvironmentHardwareTable->MON5VRLow;
    BUF5VCRHigh = _pxJUmainEnvironmentHardwareTable->BUF5VCRHigh;
    BUF5VCRLow = _pxJUmainEnvironmentHardwareTable->BUF5VCRLow;
}

void xJUmainPopulation::LockInterface()
{
    AxisRFitted.Lock();
    AxisRSPIFitted.Lock();
    AxisXFitted.Lock();
    AxisXSPIFitted.Lock();
    AxisYFitted.Lock();
    AxisYSPIFitted.Lock();
    BTNVAFitted.Lock();
    BTNSKFitted.Lock();
    BTNTCFitted.Lock();
    DMSWFitted.Lock();
    BEEPFitted.Lock();
    MON48VRHigh.Lock();
    MON48VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    BUF5VCRHigh.Lock();
    BUF5VCRLow.Lock();
}