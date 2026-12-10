/// EIUeth device specific power monitoring.
///

// Includes
#include "EIUethPowerMonitor.h"
#include "Utilities.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/EIUethCalibration.h"
#include "AVX3Population/EIUethPopulation.h"

#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;

ErrorNo EIUethPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting faults
const Voltage EIUethPowerMonitor::_5VELowLimit =                         Convert::FloatTo<Voltage>( 4.6f );
const Voltage EIUethPowerMonitor::_5VEHighLimit =                        Convert::FloatTo<Voltage>( 5.5f );
const Voltage EIUethPowerMonitor::_3V3LowLimit =                         Convert::FloatTo<Voltage>( 3.0f );
const Voltage EIUethPowerMonitor::_3V3HighLimit =                        Convert::FloatTo<Voltage>( 3.6f );

VoltageReading EIUethPowerMonitor::_5VE(PowerMonitor::MaxPermittedReadErrors, _5VELowLimit, _5VEHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading EIUethPowerMonitor::_3V3(PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic EIUethPowerMonitor::_5VEDiagnostic;
LevelDiagnostic EIUethPowerMonitor::_3V3Diagnostic;

HamJet::RTE::Patterns::Function<void> EIUethPowerMonitor::_reads[] =
{
    Read5VE,
    Read3V3,
};
const uint32_t EIUethPowerMonitor::_readsCount = NUM_ELEMS(_reads);


void EIUethPowerMonitor::Init()
{
    // Currently only using NMEA2K +12V_N2 and SER +12V_S2 and not +12V_N nor +12V_S - hence not using +12V_X voltage dividers

    Status = (IsValid((Voltage)EIUethCalibration::InternalADCVREF) &&
              IsValid((ResistanceHigh)EIUethPopulation::MON5VERHigh) &&
              IsValid((ResistanceHigh)EIUethPopulation::MON5VERLow)) ? ErrorOK : ErrorInvalid;

    _DEBUG_ASSERT_( Status == ErrorOK );

    // The monitoring variables are set to NotFitted by default,
    // which WON'T cause the fault monitor to fault (the idea being to prevent
    // faulting before we have polled or when we don't have the Mux).
    //
    // If the population values are bad, set the monitoring variables to error so
    // that the fault monitor WILL fault on them - we can't read them, and we're never
    // going to be able to.
    //
    // PENDING - Could make some improvements here by checking the population values for every
    // voltage separately, and only setting the ones we can't read to error, then in Poll
    // read as much we can so that one bad value doesn't prevent us doing *any* monitoring.
    // This would increase code complexity and memory usage so has been deferred for now.
    if (Status != ErrorOK)
    {
        _5VE.Update(Voltage::Error);
        _3V3.Update(Voltage::Error);
    }
}

void EIUethPowerMonitor::Poll()
{
    static uint_fast8_t index = 0;

    if (Status == ErrorNo::ErrorOK)
    {
        if (index >= _readsCount)
        {
            index = 0;
        }

        _reads[index]();

        index++;
    }
}

Discrete EIUethPowerMonitor::Power5VEOK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_5VE.Value()))
    {
        Read5VE();
    }
    return _5VE.IsOk();

}

Discrete EIUethPowerMonitor::Power3V3OK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_3V3.Value()))
    {
        Read3V3();
    }
    return _3V3.IsOk();

}

void EIUethPowerMonitor::Read5VE()
{
    _5VE.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_E, (ResistanceHigh)EIUethPopulation::MON5VERHigh,
                                                                (ResistanceHigh)EIUethPopulation::MON5VERLow ) );
    _5VEDiagnostic.Update(_5VE.Value(), IsValid);
}

void EIUethPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 } , ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}

