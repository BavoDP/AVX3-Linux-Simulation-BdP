/// Class providing access to population data for the CCUmain device.
/// The data is read from the CCUmainEnvironmentHardwareTable.
///

// Includes
#include "AVX3Population/CCUmainPopulation.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON24VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON24VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON5VRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON5VRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON13V2JRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON13V2JRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON5VJRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON5VJRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON3V3EGRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON3V3EGRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON3V3JRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON3V3JRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MONPOSPWRRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MONPOSPWRRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::STRRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::STRRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::REVRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::REVRLow;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> CCUmainPopulation::GBDRIVERShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::GBDRIVE3V8GIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::GBDRIVE3V8GIRLow;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> CCUmainPopulation::GBNEUTRALRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::GBNEUTRAL3V8GIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::GBNEUTRAL3V8GIRLow;

SmartType<ResistanceSuperLow::BaseT, ResistanceSuperLow::Error> CCUmainPopulation::GBBACKFLUSHRShunt;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::GBBACKFLUSH3V8GIRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::GBBACKFLUSH3V8GIRLow;

SmartType<Discrete, Discrete::Error> CCUmainPopulation::BiasPotInversion;
SmartType<Resistance::BaseT, Resistance::Error> CCUmainPopulation::BiasRefRHigh;
SmartType<Resistance::BaseT, Resistance::Error> CCUmainPopulation::BiasPotR;
SmartType<ResistanceVeryLow::BaseT, 10000> CCUmainPopulation::ThrottleMonitorRShunt;

SmartType<ResistanceHigh::BaseT, 0> CCUmainPopulation::SNS4TO20MARHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Maximum> CCUmainPopulation::SNS4TO20MARLow;
SmartType<ResistanceVeryLow::BaseT, ResistanceVeryLow::Error> CCUmainPopulation::SNS4TO20MARSense;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::SNSRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::SNSRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::SNSPWRMONRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::SNSPWRMONRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::SNSPT100RHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::SNSPT100RLow;

SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON9VSTRRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON9VSTRRLow;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON9VREVRHigh;
SmartType<ResistanceHigh::BaseT, ResistanceHigh::Error> CCUmainPopulation::MON9VREVRLow;

// EXTENSION 1.1
SmartType<uint16_t, 0u> CCUmainPopulation::ThrottleActuatorVoltageModePotValue;
SmartType<uint16_t, 65535u> CCUmainPopulation::ThrottleActuatorCurrentModePotValue;
SmartType<Voltage::BaseT, 10000u> CCUmainPopulation::ThrottleVoltageModeMax;
SmartType<CurrentUltraLow::BaseT, 0u> CCUmainPopulation::ThrottleCurrentModeMin;
SmartType<CurrentUltraLow::BaseT, 24000u> CCUmainPopulation::ThrottleCurrentModeMax;


ErrorNo CCUmainPopulation::Status = ErrorNo::ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::CCUmainEnvironmentHardwareTable* CCUmainPopulation::_phardwareTable = nullptr;


// Local functions
void CCUmainPopulation::Init()
{
    _phardwareTable = CCUmainEnvironmentHardwareTable::Get();

    if ( _phardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_phardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_phardwareTable->Header, CCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _phardwareTable->Header.Format.Minor < CCUmainEnvironmentHardwareTable::FormatMinor )
    {
        // Some fields are OK. Keep defaults for all others
        Status = ErrorTruncated;
    }
    else
    {
        // Everything is OK!
        Status = ErrorOK;
    }

    // Update the population fields as necessary
    if ( (Status == ErrorOK) || (Status == ErrorTruncated) )
    {
        if ( _phardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if ( _phardwareTable->Header.Format.Minor >= 1 )
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}


void CCUmainPopulation::UpdateFrom1v0()
{
    MON24VRHigh = _phardwareTable->MON24VRHigh;
    MON24VRLow = _phardwareTable->MON24VRLow;
    MON5VRHigh = _phardwareTable->MON5VRHigh;
    MON5VRLow = _phardwareTable->MON5VRLow;
    MON13V2JRHigh = _phardwareTable->MON13V2JRHigh;
    MON13V2JRLow = _phardwareTable->MON13V2JRLow;
    MON5VJRHigh = _phardwareTable->MON5VJRHigh;
    MON5VJRLow = _phardwareTable->MON5VJRLow;
    MON3V3EGRHigh = _phardwareTable->MON3V3EGRHigh;
    MON3V3EGRLow = _phardwareTable->MON3V3EGRLow;
    MON3V3JRHigh = _phardwareTable->MON3V3JRHigh;
    MON3V3JRLow = _phardwareTable->MON3V3JRLow;

    MONPOSPWRRHigh = _phardwareTable->MONPOSPWRRHigh;
    MONPOSPWRRLow = _phardwareTable->MONPOSPWRRLow;
    STRRHigh = _phardwareTable->STRRHigh;
    STRRLow = _phardwareTable->STRRLow;
    REVRHigh = _phardwareTable->REVRHigh;
    REVRLow = _phardwareTable->REVRLow;

    GBDRIVERShunt = _phardwareTable->GBDRIVERShunt;
    GBDRIVE3V8GIRHigh = _phardwareTable->GBDRIVE3V8GIRHigh;
    GBDRIVE3V8GIRLow = _phardwareTable->GBDRIVE3V8GIRLow;

    GBNEUTRALRShunt = _phardwareTable->GBNEUTRALRShunt;
    GBNEUTRAL3V8GIRHigh = _phardwareTable->GBNEUTRAL3V8GIRHigh;
    GBNEUTRAL3V8GIRLow = _phardwareTable->GBNEUTRAL3V8GIRLow;

    GBBACKFLUSHRShunt = _phardwareTable->GBBACKFLUSHRShunt;
    GBBACKFLUSH3V8GIRHigh = _phardwareTable->GBBACKFLUSH3V8GIRHigh;
    GBBACKFLUSH3V8GIRLow = _phardwareTable->GBBACKFLUSH3V8GIRLow;

    BiasPotInversion = _phardwareTable->BiasPotInversion;
    BiasRefRHigh = _phardwareTable->BiasRefRHigh;
    BiasPotR = _phardwareTable->BiasPotR;
    ThrottleMonitorRShunt = _phardwareTable->ThrottleMonitorRShunt;
    SNS4TO20MARHigh = _phardwareTable->SNS4TO20MARHigh;
    SNS4TO20MARLow = _phardwareTable->SNS4TO20MARLow;
    SNS4TO20MARSense = _phardwareTable->SNS4TO20MARSense;

    SNSRHigh = _phardwareTable->SNSRHigh;
    SNSRLow = _phardwareTable->SNSRLow;
    SNSPWRMONRHigh = _phardwareTable->SNSPWRMONRHigh;
    SNSPWRMONRLow = _phardwareTable->SNSPWRMONRLow;
    SNSPT100RHigh = _phardwareTable->SNSPT100RHigh;
    SNSPT100RLow = _phardwareTable->SNSPT100RLow;

    MON9VSTRRHigh = _phardwareTable->MON9VSTRRHigh;
    MON9VSTRRLow = _phardwareTable->MON9VSTRRLow;
    MON9VREVRHigh = _phardwareTable->MON9VREVRHigh;
    MON9VREVRLow = _phardwareTable->MON9VREVRLow;
}

void CCUmainPopulation::UpdateExtendedFrom1v1()
{
    ThrottleActuatorVoltageModePotValue = _phardwareTable->ThrottleActuatorVoltageModePotValue;
    ThrottleActuatorCurrentModePotValue = _phardwareTable->ThrottleActuatorCurrentModePotValue;
    ThrottleVoltageModeMax = _phardwareTable->ThrottleVoltageModeMax;
    ThrottleCurrentModeMin = _phardwareTable->ThrottleCurrentModeMin;
    ThrottleCurrentModeMax = _phardwareTable->ThrottleCurrentModeMax;
}


void CCUmainPopulation::LockInterface()
{
    MON24VRHigh.Lock();
    MON24VRLow.Lock();
    MON5VRHigh.Lock();
    MON5VRLow.Lock();
    MON13V2JRHigh.Lock();
    MON13V2JRLow.Lock();
    MON5VJRHigh.Lock();
    MON5VJRLow.Lock();
    MON3V3EGRHigh.Lock();
    MON3V3EGRLow.Lock();
    MON3V3JRHigh.Lock();
    MON3V3JRLow.Lock();

    MONPOSPWRRHigh.Lock();
    MONPOSPWRRLow.Lock();
    STRRHigh.Lock();
    STRRLow.Lock();
    REVRHigh.Lock();
    REVRLow.Lock();

    GBDRIVERShunt.Lock();
    GBDRIVE3V8GIRHigh.Lock();
    GBDRIVE3V8GIRLow.Lock();

    GBNEUTRALRShunt.Lock();
    GBNEUTRAL3V8GIRHigh.Lock();
    GBNEUTRAL3V8GIRLow.Lock();

    GBBACKFLUSHRShunt.Lock();
    GBBACKFLUSH3V8GIRHigh.Lock();
    GBBACKFLUSH3V8GIRLow.Lock();

    SNS4TO20MARHigh.Lock();
    SNS4TO20MARLow.Lock();
    SNS4TO20MARSense.Lock();

    SNSRHigh.Lock();
    SNSRLow.Lock();
    SNSPWRMONRHigh.Lock();
    SNSPWRMONRLow.Lock();
    SNSPT100RHigh.Lock();
    SNSPT100RLow.Lock();

    BiasPotInversion.Lock();
    BiasRefRHigh.Lock();
    BiasPotR.Lock();
    ThrottleMonitorRShunt.Lock();

    MON9VSTRRHigh.Lock();
    MON9VSTRRLow.Lock();
    MON9VREVRHigh.Lock();
    MON9VREVRLow.Lock();

    ThrottleActuatorVoltageModePotValue.Lock();
    ThrottleActuatorCurrentModePotValue.Lock();
    ThrottleVoltageModeMax.Lock();
    ThrottleCurrentModeMin.Lock();
    ThrottleCurrentModeMax.Lock();
}
