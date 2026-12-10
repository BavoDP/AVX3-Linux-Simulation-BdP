/// ACUac device specific power monitoring.
///
/// @file ACUacPowerMonitor.cpp
/// @date 09/01/2018
///

// Includes
#include "ACUacPowerMonitor.h"
#include "Utilities.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/ACUacCalibration.h"
#include "AVX3Population/ACUacPopulation.h"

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

ErrorNo ACUacPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting faults
const Voltage ACUacPowerMonitor::_48VCLowLimit =                        Convert::FloatTo<Voltage>( 36.0f );
const Voltage ACUacPowerMonitor::_48VCHighLimit =                       Convert::FloatTo<Voltage>( 53.0f );
const Voltage ACUacPowerMonitor::_5VCLowLimit =                         Convert::FloatTo<Voltage>( 4.6f );
const Voltage ACUacPowerMonitor::_5VCHighLimit =                        Convert::FloatTo<Voltage>( 5.5f );
const Voltage ACUacPowerMonitor::_3V3LowLimit =                         Convert::FloatTo<Voltage>( 3.0f );
const Voltage ACUacPowerMonitor::_3V3HighLimit =                        Convert::FloatTo<Voltage>( 3.6f );
const Voltage ACUacPowerMonitor::_externalCAN12VLowLimit =              Convert::FloatTo<Voltage>( 11.4f );
const Voltage ACUacPowerMonitor::_externalCAN12VHighLimit =             Convert::FloatTo<Voltage>( 12.6f );
const CurrentBipolar ACUacPowerMonitor::_externalCAN12VILowLimit =      Convert::FloatTo<CurrentBipolar>( 0.0f );
const CurrentBipolar ACUacPowerMonitor::_externalCAN12VIHighLimit =     Convert::FloatTo<CurrentBipolar>( 0.175f );
const Voltage ACUacPowerMonitor::_externalCAN5VLowLimit =               Convert::FloatTo<Voltage>( 4.6f );
const Voltage ACUacPowerMonitor::_externalCAN5VHighLimit =              Convert::FloatTo<Voltage>( 5.5f );
// Lowered from 11.4V as of http://hamctl/trac/ticket/6836#comment:7
const Voltage ACUacPowerMonitor::_externalSerial12VLowLimit =           Convert::FloatTo<Voltage>( 10.0f );
const Voltage ACUacPowerMonitor::_externalSerial12VHighLimit =          Convert::FloatTo<Voltage>( 12.6f );
const CurrentBipolar ACUacPowerMonitor::_externalSerial12VILowLimit =   Convert::FloatTo<CurrentBipolar>( 0.0f );
// Increased from 0.175A as of http://hamctl/trac/ticket/6836#comment:14
const CurrentBipolar ACUacPowerMonitor::_externalSerial12VIHighLimit =  Convert::FloatTo<CurrentBipolar>( 0.5f );
const Voltage ACUacPowerMonitor::_externalSerial5VLowLimit =            Convert::FloatTo<Voltage>( 4.6f );
const Voltage ACUacPowerMonitor::_externalSerial5VHighLimit =           Convert::FloatTo<Voltage>( 5.5f );

VoltageReading ACUacPowerMonitor::_48VC(PowerMonitor::MaxPermittedReadErrors, _48VCLowLimit, _48VCHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading ACUacPowerMonitor::_5VC(PowerMonitor::MaxPermittedReadErrors, _5VCLowLimit, _5VCHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading ACUacPowerMonitor::_3V3(PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading ACUacPowerMonitor::_externalCAN12V(PowerMonitor::MaxPermittedReadErrors, _externalCAN12VLowLimit, _externalCAN12VHighLimit, PowerMonitor::VoltageFaultHysteresis);
CurrentReading ACUacPowerMonitor::_externalCAN12VI(PowerMonitor::MaxPermittedReadErrors, ACUacPowerMonitor::_externalCAN12VILowLimit, ACUacPowerMonitor::_externalCAN12VIHighLimit);
VoltageReading ACUacPowerMonitor::_externalCAN5V(PowerMonitor::MaxPermittedReadErrors, _externalCAN5VLowLimit, _externalCAN5VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading ACUacPowerMonitor::_externalSerial12V(PowerMonitor::MaxPermittedReadErrors, _externalSerial12VLowLimit, _externalSerial12VHighLimit, PowerMonitor::VoltageFaultHysteresis);
CurrentReading ACUacPowerMonitor::_externalSerial12VI(PowerMonitor::MaxPermittedReadErrors, ACUacPowerMonitor::_externalSerial12VILowLimit, ACUacPowerMonitor::_externalSerial12VIHighLimit);
VoltageReading ACUacPowerMonitor::_externalSerial5V(PowerMonitor::MaxPermittedReadErrors, _externalSerial5VLowLimit, _externalSerial5VHighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic ACUacPowerMonitor::_48VCDiagnostic;
LevelDiagnostic ACUacPowerMonitor::_5VCDiagnostic;
LevelDiagnostic ACUacPowerMonitor::_3V3Diagnostic;
LevelDiagnostic ACUacPowerMonitor::_externalCAN12VDiagnostic;
LevelDiagnostic ACUacPowerMonitor::_externalCAN12VIDiagnostic;
LevelDiagnostic ACUacPowerMonitor::_externalCAN5VDiagnostic;
LevelDiagnostic ACUacPowerMonitor::_externalSerial12VDiagnostic;
LevelDiagnostic ACUacPowerMonitor::_externalSerial12VIDiagnostic;
LevelDiagnostic ACUacPowerMonitor::_externalSerial5VDiagnostic;

HamJet::RTE::Patterns::Function<void> ACUacPowerMonitor::_reads[] =
{
    Read48VC,
    Read5VC,
    Read3V3,
    Function<void>([] { return ReadExternalCAN12V(); }),
    Function<void>([] { return ReadExternalCAN12VI(); }),
    Function<void>([] { return ReadExternalCAN5V(); }),
    Function<void>([] { return ReadExternalSerial12V(); }),
    Function<void>([] { return ReadExternalSerial12VI(); }),
    Function<void>([] { return ReadExternalSerial5V(); })
};
const uint32_t ACUacPowerMonitor::_readsCount = NUM_ELEMS(_reads);


void ACUacPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    // Currently only using NMEA2K +12V_N2 and SER +12V_S2 and not +12V_N nor +12V_S - hence not using +12V_X voltage dividers

    Status = (IsValid((Voltage)ACUacCalibration::InternalADCVREF) &&
              IsValid((ResistanceHigh)ACUacPopulation::MON48VCRHigh ) &&
              IsValid((ResistanceHigh)ACUacPopulation::MON48VCRLow ) &&
              IsValid((ResistanceHigh)ACUacPopulation::MON5VCRHigh) &&
              IsValid((ResistanceHigh)ACUacPopulation::MON5VCRLow) &&
              IsValid((ResistanceSuperLow)ACUacPopulation::MONNMEA2K12VN2RShunt) &&
              IsValid((ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRHigh) &&
              IsValid((ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRLow) &&
              IsValid((ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRInput) &&
              IsValid((ResistanceSuperLow)ACUacPopulation::MONSER12VS2RShunt) &&
              IsValid((ResistanceHigh)ACUacPopulation::MONSER5VSRHigh) &&
              IsValid((ResistanceHigh)ACUacPopulation::MONSER5VSRLow) &&
              IsValid((ResistanceHigh)ACUacPopulation::MONSER5VSRInput)) ? ErrorOK : ErrorInvalid;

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
        _48VC.Update(Voltage::Error);
        _5VC.Update(Voltage::Error);
        _3V3.Update(Voltage::Error);
        _externalCAN12V.Update(Voltage::Error);
        _externalCAN12VI.Update(CurrentBipolar::Error);
        _externalCAN5V.Update(Voltage::Error);
        _externalSerial12V.Update(Voltage::Error);
        _externalSerial12VI.Update(CurrentBipolar::Error);
        _externalSerial5V.Update(Voltage::Error);
    }
}

void ACUacPowerMonitor::Poll()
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

Discrete ACUacPowerMonitor::Power48VCOK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_48VC.Value()))
    {
        Read48VC();
    }
    return _48VC.IsOk();

}

Discrete ACUacPowerMonitor::Power5VCOK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_5VC.Value()))
    {
        Read5VC();
    }
    return _5VC.IsOk();

}

Discrete ACUacPowerMonitor::Power3V3OK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_3V3.Value()))
    {
        Read3V3();
    }
    return _3V3.IsOk();

}

Discrete ACUacPowerMonitor::PowerExternalCAN12VOK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_externalCAN12V.Value()))
    {
        ReadExternalCAN12V(true);
    }

    if (blockingReadIfInvalid && !IsValid(_externalCAN12VI.Value()))
    {
        ReadExternalCAN12VI(true);
    }

    Discrete externalCAN12VOK = _externalCAN12V.IsOk();
    Discrete externalCAN12VIOK = _externalCAN12VI.IsOk();

    if ((externalCAN12VOK == Discrete::Error) ||
        (externalCAN12VIOK == Discrete::Error))
    {
        return Discrete::Error;
    }
    else if ((externalCAN12VOK == Discrete::NotFitted) ||
             (externalCAN12VIOK == Discrete::NotFitted))
    {
        return Discrete::NotFitted;
    }
    else if ((externalCAN12VOK == Discrete::Off) ||
             (externalCAN12VIOK == Discrete::Off))
    {
        return Discrete::Off;
    }
    else
    {
        return Discrete::On;
    }
}

Discrete ACUacPowerMonitor::PowerExternalCAN5VOK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_externalCAN5V.Value()))
    {
        ReadExternalCAN5V(true);
    }
    return _externalCAN5V.IsOk();

}

Discrete ACUacPowerMonitor::PowerExternalSerial12VOK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_externalSerial12V.Value()))
    {
        ReadExternalSerial12V(true);
    }

    if (blockingReadIfInvalid && !IsValid(_externalSerial12VI.Value()))
    {
        ReadExternalSerial12VI(true);
    }

    Discrete externalSerial12VOK = _externalSerial12V.IsOk();
    Discrete externalSerial12VIOK = _externalSerial12VI.IsOk();

    if ((externalSerial12VOK == Discrete::Error) ||
        (externalSerial12VIOK == Discrete::Error))
    {
        return Discrete::Error;
    }
    else if ((externalSerial12VOK == Discrete::NotFitted) ||
             (externalSerial12VIOK == Discrete::NotFitted))
    {
        return Discrete::NotFitted;
    }
    else if ((externalSerial12VOK == Discrete::Off) ||
             (externalSerial12VIOK == Discrete::Off))
    {
        return Discrete::Off;
    }
    else
    {
        return Discrete::On;
    }
}

Discrete ACUacPowerMonitor::PowerExternalSerial5VOK(bool blockingReadIfInvalid /* = false */)
{
    if (blockingReadIfInvalid && !IsValid(_externalSerial5V.Value()))
    {
        ReadExternalSerial5V(true);
    }
    return _externalSerial5V.IsOk();

}

void ACUacPowerMonitor::Read48VC()
{
    _48VC.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V_C, (ResistanceHigh)ACUacPopulation::MON48VCRHigh,
                                                                  (ResistanceHigh)ACUacPopulation::MON48VCRLow) );
    _48VCDiagnostic.Update(_48VC.Value(), IsValid);
}

void ACUacPowerMonitor::Read5VC()
{
    _5VC.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_C, (ResistanceHigh)ACUacPopulation::MON5VCRHigh,
                                                                (ResistanceHigh)ACUacPopulation::MON5VCRLow) );
    _5VCDiagnostic.Update(_5VC.Value(), IsValid);
}

void ACUacPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}

void ACUacPowerMonitor::ReadExternalCAN12V(bool blocking /*= false*/)
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>(&ACUacPowerMonitor::UpdateExternalCAN12V);

    if (blocking)
    {
        _externalCAN12V.Update(PowerMonitor::ReadVoltage(HWMap::ADCMON_NMEA2K_VBUS_12V_N2));
        _externalCAN12VDiagnostic.Update(_externalCAN12V.Value(), IsInRange);
    }
    else
    {
        HAL::ReadADCAsync(HWMap::ADCMON_NMEA2K_VBUS_12V_N2, callback);
    }
}

void ACUacPowerMonitor::ReadExternalCAN12VI( bool blocking /*= false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &ACUacPowerMonitor::UpdateExternalCAN12VI );

    if ( blocking )
    {
        _externalCAN12VI.Update( PowerMonitor::ReadCurrent( HWMap::ADCMON_NMEA2K_VSENSE_12V_N2,
                                                           (ResistanceSuperLow)ACUacPopulation::MONNMEA2K12VN2RShunt ) );
        _externalCAN12VIDiagnostic.Update( _externalCAN12VI.Value(), IsInRange );
    }
    else
    {
        HAL::ReadADCAsync( HWMap::ADCMON_NMEA2K_VSENSE_12V_N2, callback );
    }
}

void ACUacPowerMonitor::ReadExternalCAN5V(bool blocking /*= false*/)
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>(&ACUacPowerMonitor::UpdateExternalCAN5V);

    if (blocking)
    {
        _externalCAN5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_NMEA2K_VBUS_5V_N, (ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRHigh,
                                                                                          (ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRLow,
                                                                                          (ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRInput ) );
        _externalCAN5VDiagnostic.Update(_externalCAN5V.Value(), IsInRange);
    }
    else
    {
        HAL::ReadADCAsync(HWMap::ADCMON_NMEA2K_VBUS_5V_N, callback);
    }
}

void ACUacPowerMonitor::ReadExternalSerial12V(bool blocking /*= false*/)
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>(&ACUacPowerMonitor::UpdateExternalSerial12V);

    if (blocking)
    {
        _externalSerial12V.Update(PowerMonitor::ReadVoltage(HWMap::ADCMON_SER_VBUS_12V_S2));
        _externalSerial12VDiagnostic.Update(_externalSerial12V.Value(), IsInRange);
    }
    else
    {
        HAL::ReadADCAsync(HWMap::ADCMON_SER_VBUS_12V_S2, callback);
    }
}

void ACUacPowerMonitor::ReadExternalSerial12VI( bool blocking /*= false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &ACUacPowerMonitor::UpdateExternalSerial12VI );

    if ( blocking )
    {
        _externalSerial12VI.Update( PowerMonitor::ReadCurrent( HWMap::ADCMON_SER_VSENSE_12V_S2,
                                                               (ResistanceSuperLow)ACUacPopulation::MONSER12VS2RShunt ) );
        _externalSerial12VIDiagnostic.Update( _externalSerial12VI.Value(), IsInRange );
    }
    else
    {
        HAL::ReadADCAsync( HWMap::ADCMON_SER_VSENSE_12V_S2, callback );
    }
}

void ACUacPowerMonitor::ReadExternalSerial5V(bool blocking /*= false*/)
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>(&ACUacPowerMonitor::UpdateExternalSerial5V);

    if (blocking)
    {
        _externalSerial5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_SER_VBUS_5V_S, (ResistanceHigh)ACUacPopulation::MONSER5VSRHigh,
                                                                                          (ResistanceHigh)ACUacPopulation::MONSER5VSRLow,
                                                                                          (ResistanceHigh)ACUacPopulation::MONSER5VSRInput ) );
        _externalSerial5VDiagnostic.Update(_externalSerial5V.Value(), IsInRange);
    }
    else
    {
        HAL::ReadADCAsync(HWMap::ADCMON_SER_VBUS_5V_S, callback);
    }
}

void ACUacPowerMonitor::UpdateExternalCAN12V(bool success, int32_t reading)
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _externalCAN12V.Update(voltage);
    _externalCAN12VDiagnostic.Update(_externalCAN12V.Value(), IsInRange);
}

void ACUacPowerMonitor::UpdateExternalCAN12VI(bool success, int32_t reading)
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ ACUacPopulation::MONNMEA2K12VN2RShunt } )
                                     : CurrentBipolar::Error;
    _externalCAN12VI.Update(current);
    _externalCAN12VIDiagnostic.Update(_externalCAN12VI.Value(), IsInRange);
}

void ACUacPowerMonitor::UpdateExternalCAN5V(bool success, int32_t reading)
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *uV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading },
                                                                (ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRHigh,
                                                                (ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRLow,
                                                                (ResistanceHigh)ACUacPopulation::MONNMEA2K5VNRInput )
                              : Voltage::Error;
    _externalCAN5V.Update(voltage);
    _externalCAN5VDiagnostic.Update(_externalCAN5V.Value(), IsInRange);
}

void ACUacPowerMonitor::UpdateExternalSerial12V(bool success, int32_t reading)
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _externalSerial12V.Update(voltage);
    _externalSerial12VDiagnostic.Update(_externalSerial12V.Value(), IsInRange);
}

void ACUacPowerMonitor::UpdateExternalSerial12VI(bool success, int32_t reading)
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *uV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ ACUacPopulation::MONSER12VS2RShunt } )
                                     : CurrentBipolar::Error;
    _externalSerial12VI.Update(current);
    _externalSerial12VIDiagnostic.Update(_externalSerial12VI.Value(), IsInRange);
}

void ACUacPowerMonitor::UpdateExternalSerial5V(bool success, int32_t reading)
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *uV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading },
                                                                (ResistanceHigh)ACUacPopulation::MONSER5VSRHigh,
                                                                (ResistanceHigh)ACUacPopulation::MONSER5VSRLow,
                                                                (ResistanceHigh)ACUacPopulation::MONSER5VSRInput )
                              : Voltage::Error;
    _externalSerial5V.Update(voltage);
    _externalSerial5VDiagnostic.Update(_externalSerial5V.Value(), IsInRange);
}
