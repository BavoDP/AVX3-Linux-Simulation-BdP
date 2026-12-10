/// Class for reading an Absolute sensor (not referenced to anything but itself).
///

// Includes
#include "AbsoluteSensor.h"
#include "Utilities.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/MeanFilter.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities::Convert;

using HamJet::RTE::Utilities::MeanFilter;
using HamJet::RTE::Math::Divide;


// Defines

// Types

// Local Data

// Local Functions
template<typename ValueT>
AbsoluteSensor<ValueT>::AbsoluteSensor( HWMap::ADCChannel sensorChannel ) :
    _sensorChannel( sensorChannel )
{
    static_assert( Voltage::Scale == 1000,
                   "ERROR: Voltage Scale is not in mV as assumed by AbsoluteSensor!" );
}

template<typename ValueT>
void AbsoluteSensor<ValueT>::Update()
{
    if ( Sensor<ValueT>::_hardwareInvalid )
    {
        Sensor<ValueT>::Invalidate();
        // Bung oot NOW!!!
        return;
    }
    if ( !UpdateField() )
    {
        // Set Error Value and bung oot as we have no good value anymore
        Sensor<ValueT>::Invalidate();
        return;
    }

    // Convert the sensorField to a Voltage (mV)
    // We do this manually here to be as efficient as possible. and this is probably TEMPORARY until we switch
    // everything over to reading `VoltageBipolarLong` direct from the ADC (and then this wouldn't need to know
    // the Vref at all).
    _adcPinVoltage = Voltage{ static_cast<Voltage::BaseT>( Divide<uint32_t>( (uint32_t)_sensorField * _vRef.BaseValue(),
                                                                             (uint32_t)ADCDriver::BaseFSD ) ) };

    if ( IsUnplugged() || !IsInRange( _adcPinVoltage ) )
    {
        Sensor<ValueT>::Invalidate();
    }
    else
    {
        ConvertADCPinVoltage( _adcPinVoltage );
    }
}

/// @see Sensor::SensorState
template<typename ValueT>
Discrete AbsoluteSensor<ValueT>::SensorState() const
{
    if ( Sensor<ValueT>::_hardwareInvalid )
    {
        return Discrete::NotFitted;
    }
    else if ( IsUnplugged() )
    {
        return Discrete::Off;
    }
    else if ( !IsValid( Sensor<ValueT>::_value ) )
    {
        return Discrete::Error;
    }
    else
    {
        return Discrete::On;
    }
}


template<typename ValueT>
void AbsoluteSensor<ValueT>::Configure( Voltage vRef,
                    Voltage unpluggedVoltageThresholdLow /*= Voltage::NotFitted*/,
                    Voltage unpluggedVoltageThresholdHigh /*= Voltage::NotFitted*/ )
{
    _vRef = vRef;
    _unpluggedVoltageThresholdLow = unpluggedVoltageThresholdLow;
    _unpluggedVoltageThresholdHigh = unpluggedVoltageThresholdHigh;

    Sensor<ValueT>::_hardwareInvalid |= !IsInRange( vRef );
}

/// Does the current pin voltage indicate that the sensor is unplugged?
///
template<typename ValueT>
bool AbsoluteSensor<ValueT>::IsUnplugged() const
{
    return ( ( IsInRange( _unpluggedVoltageThresholdLow ) && ( _adcPinVoltage < _unpluggedVoltageThresholdLow ) ) ||
             ( IsInRange( _unpluggedVoltageThresholdHigh ) && ( _adcPinVoltage > _unpluggedVoltageThresholdHigh ) ) );
}

/// Update the raw ADC value for the sensor
/// Returns false if no reading was obtained
///
template<typename ValueT>
bool AbsoluteSensor<ValueT>::UpdateField()
{
    if ( HWMap::ChannelNone == _sensorChannel )
    {
        // Not set-up to read anything
        return false;
    }

    uint16_t sensorSamples[_NumSamples];
    uint32_t sampleCount = 0;

    // Attempt NumSamples samples, discard any invalid ones
    for ( uint32_t i = 0; ( _sensorChannel != HWMap::ChannelNone ) && ( i < _NumSamples ); i++ )
    {
        int32_t tempSample;
        bool valid = HAL::ReadADC( _sensorChannel, tempSample );
        if ( valid )
        {
            if ( ( 0 <= tempSample ) && ( tempSample <= UINT16_MAX ) )
            {
                sensorSamples[sampleCount] = tempSample;
                sampleCount++;
            }
            else
            {
                // We've hooked this Sensor up to something that's too high resolution,
                // or is signed.
                // PENDING: Change Sensor interface to support higher resolution/signed ADCs
                this->_hardwareInvalid = true;
                _DEBUG_ASSERT_( false );
            }
        }
        else
        {
            // Throw away this reading
        }
    }

    if ( sampleCount == 0 )
    {
        // No valid reading
        return false;
    }
    else
    {
        _sensorField = MeanFilter::Filter( sensorSamples, sampleCount );
        return true;
    }
}

AbsoluteSensorVoltage::AbsoluteSensorVoltage( HWMap::ADCChannel sensorChannel,
        Voltage vRef /*=0*/,
        uint32_t sensorResistorHigh /*=0*/, uint32_t sensorResistorLow /*=0*/,
        Gain sensorGain /*=0*/,
        Voltage unpluggedThresholdLow /*= Voltage::NotFitted*/,
        Voltage unpluggedThresholdHigh /*= Voltage::NotFitted*/ )
    : AbsoluteSensor<Voltage>( sensorChannel )
{
    Configure( vRef, sensorResistorHigh, sensorResistorLow, sensorGain, unpluggedThresholdLow, unpluggedThresholdHigh );
}

void AbsoluteSensorVoltage::Configure( Voltage vRef,
        uint32_t sensorResistorHigh, uint32_t sensorResistorLow,
        Gain sensorGain,
        Voltage unpluggedThresholdLow /*= Voltage::NotFitted*/,
        Voltage unpluggedThresholdHigh /*= Voltage::NotFitted*/ )
{
    _hardwareInvalid = false;
    AbsoluteSensor<Voltage>::Configure( vRef, unpluggedThresholdLow, unpluggedThresholdHigh );

    _sensorResistorHigh = sensorResistorHigh;
    _sensorResistorLow = sensorResistorLow;
    _sensorGain = sensorGain;

    _hardwareInvalid |= (sensorResistorHigh > ResistorMax);
    _hardwareInvalid |= (0 >= sensorResistorLow || sensorResistorLow > ResistorMax);
    _hardwareInvalid |= !IsInRange( sensorGain );
    _hardwareInvalid |= ( sensorGain == 0 );
}

Voltage AbsoluteSensorVoltage::ReadAsVoltageSensor()
{
    Update();
    return Value();
}

void AbsoluteSensorVoltage::ConvertADCPinVoltage( Voltage pinVoltage )
{
    _value = Utilities::CorrectForVoltageDividerAndGain( TypeTo<VoltageBipolarLong>( pinVoltage ), _sensorResistorHigh, _sensorResistorLow, _sensorGain );
}

AbsoluteSensorDiscrete::AbsoluteSensorDiscrete( HWMap::ADCChannel sensorChannel, Voltage vRef/* = 0*/,
            Voltage onThreshold/* = 0*/, Voltage offThreshold/* = 0*/,
            uint32_t sensorResistorHigh/* = 0*/, uint32_t sensorResistorLow/* = 0*/,
            Gain sensorGain/* = 0*/,
            Voltage unpluggedThresholdLow /*= Voltage::NotFitted*/,
            Voltage unpluggedThresholdHigh /*= Voltage::NotFitted*/ )

    : AbsoluteSensor<Discrete>( sensorChannel )
{
    Configure( vRef, onThreshold, offThreshold, sensorResistorHigh, sensorResistorLow, sensorGain, unpluggedThresholdLow, unpluggedThresholdHigh );
}

void AbsoluteSensorDiscrete::Configure( Voltage vRef,
           Voltage onThreshold, Voltage offThreshold,
           uint32_t sensorResistorHigh /*= 0*/, uint32_t sensorResistorLow /*=1*/,
           Gain sensorGain /*=Gain::NotFitted*/,
           Voltage unpluggedThresholdLow /*= Voltage::NotFitted*/,
           Voltage unpluggedThresholdHigh /*= Voltage::NotFitted*/ )
{
    _hardwareInvalid = false;
    AbsoluteSensor<Discrete>::Configure( vRef, unpluggedThresholdLow, unpluggedThresholdHigh );

    _sensorResistorHigh = sensorResistorHigh;
    _sensorResistorLow = sensorResistorLow;
    _sensorGain = sensorGain;
    _onThreshold = onThreshold;
    _offThreshold = offThreshold;

    _hardwareInvalid |= (sensorResistorHigh > ResistorMax);
    _hardwareInvalid |= ( (0 >= sensorResistorLow) || (sensorResistorLow > ResistorMax) );
    _hardwareInvalid |= ( !IsInRange( sensorGain ) && ( sensorGain != Gain::NotFitted ) );
    _hardwareInvalid |= ( sensorGain == 0 );
    _hardwareInvalid |= !IsInRange( onThreshold );
    _hardwareInvalid |= !IsInRange( offThreshold );
    _hardwareInvalid |= ( onThreshold < offThreshold );
}

Discrete AbsoluteSensorDiscrete::ReadAsSwitchSensor()
{
    Update();
    return Value();
}

void AbsoluteSensorDiscrete::ConvertADCPinVoltage( Voltage pinVoltage )
{
    Voltage sensorVoltage = Utilities::CorrectForVoltageDividerAndGain( TypeTo<VoltageBipolarLong>( pinVoltage ),
                                                                        _sensorResistorHigh, _sensorResistorLow, _sensorGain );
    // 0V --- Off --- |--- In-between = ERROR ---| --- On ---- Vcc
    // See JCUmainCalibration for explanation on how this relates to TTL-based Oil Level Sensors
    if ( IsInRange( sensorVoltage ) && ( _onThreshold <= sensorVoltage ) )
    {
        _value = Discrete::On;
    }
    else if ( IsInRange( sensorVoltage ) && ( sensorVoltage <= _offThreshold ) )
    {
        _value = Discrete::Off;
    }
    else
    {
        _value = Discrete::Error;
    }
}

AbsoluteSensorCurrent::AbsoluteSensorCurrent( HWMap::ADCChannel sensorChannel, Voltage vRef /* = 0 */,
            uint32_t sensorResistorHigh/* = 0*/, uint32_t sensorResistorLow/* = 0*/,
            Gain sensorGain/* = 0*/,
            ResistanceVeryLow sensorResistorShunt/* = 0*/,
            Voltage unpluggedThresholdLow /*= Voltage::NotFitted*/,
            Voltage unpluggedThresholdHigh /*= Voltage::NotFitted*/)
    : AbsoluteSensor<CurrentUltraLow>( sensorChannel )
{
    Configure( vRef, sensorResistorHigh, sensorResistorLow, sensorGain, sensorResistorShunt,
                    unpluggedThresholdLow, unpluggedThresholdHigh);
}

void AbsoluteSensorCurrent::Configure( Voltage vRef,
            uint32_t sensorResistorHigh, uint32_t sensorResistorLow,
            Gain sensorGain,
            ResistanceVeryLow sensorResistorShunt,
            Voltage unpluggedThresholdLow /*= Voltage::NotFitted*/,
            Voltage unpluggedThresholdHigh /*= Voltage::NotFitted*/)
{
    _hardwareInvalid = false;
    AbsoluteSensor<CurrentUltraLow>::Configure( vRef, unpluggedThresholdLow, unpluggedThresholdHigh );

    _sensorResistorShunt = sensorResistorShunt;
    _sensorResistorHigh = sensorResistorHigh;
    _sensorResistorLow = sensorResistorLow;
    _sensorGain = sensorGain;

    _hardwareInvalid |= (sensorResistorHigh > ResistorMax);
    _hardwareInvalid |= ( (0 >= sensorResistorLow) || (sensorResistorLow > ResistorMax) );
    _hardwareInvalid |= ( (sensorResistorShunt > ResistorMax) || ( sensorResistorShunt == 0 ) );
    _hardwareInvalid |= ( !IsInRange( sensorGain ) || ( sensorGain == 0 ) );

}

CurrentUltraLow AbsoluteSensorCurrent::ReadAsCurrentSensor()
{
    Update();
    return Value();
}

void AbsoluteSensorCurrent::ConvertADCPinVoltage( Voltage pinVoltage )
{
    Voltage sensorVoltage = Utilities::CorrectForVoltageDividerAndGain( TypeTo<VoltageBipolarLong>( pinVoltage ),
                                                                        _sensorResistorHigh, _sensorResistorLow, _sensorGain );
    _value = Utilities::VoltageTo<CurrentUltraLow>( sensorVoltage, _sensorResistorShunt );

    if ( _value < _MinimumCurrent || _value > _MaximumCurrent )
    {
        _value = CurrentUltraLow::Error;
    }
    else if ( _value < _LowerClippedCurrent )
    {
        _value = _LowerClippedCurrent;
    }
    else if ( _value > _HigherClippedCurrent )
    {
        _value = _HigherClippedCurrent;
    }
    else
    {
        // Do nothing
    }

}

AbsoluteSensorResistance::AbsoluteSensorResistance( HWMap::ADCChannel sensorChannel, Voltage vRef,
                                                    Gain voltageToResistanceGain,
                                                    ResistanceVeryLow voltageToResistanceOffset,
                                                    Discrete voltageToResistanceCoeffCIsPositive,
                                                    Voltage unpluggedThresholdLow, Voltage unpluggedThresholdHigh )
    : AbsoluteSensor<ResistanceVeryLow>( sensorChannel )
{
    Configure( vRef, voltageToResistanceGain, voltageToResistanceOffset, voltageToResistanceCoeffCIsPositive,
               unpluggedThresholdLow, unpluggedThresholdHigh );
}

void AbsoluteSensorResistance::Configure( Voltage vRef,
                                          Gain voltageToResistanceGain,
                                          ResistanceVeryLow voltageToResistanceOffset,
                                          Discrete voltageToResistanceCoeffCIsPositive,
                                          Voltage unpluggedThresholdLow, Voltage unpluggedThresholdHigh )
{
    _hardwareInvalid = false;
    AbsoluteSensor<ResistanceVeryLow>::Configure( vRef, unpluggedThresholdLow, unpluggedThresholdHigh );

    _voltageToResistanceGain = voltageToResistanceGain;
    _voltageToResistanceOffset = voltageToResistanceOffset;
    _voltageToResistanceOffsetIsPositive = voltageToResistanceCoeffCIsPositive;

    _hardwareInvalid |= ( !IsInRange( voltageToResistanceGain ) || ( voltageToResistanceGain == 0 ) );
    _hardwareInvalid |= ( !IsInRange( _voltageToResistanceOffset ) );
    _hardwareInvalid |= ( !IsValid( voltageToResistanceCoeffCIsPositive ) || ( voltageToResistanceCoeffCIsPositive == Discrete::NotFitted ) );
}

ResistanceVeryLow AbsoluteSensorResistance::ReadAsResistanceSensor()
{
    Update();
    return Value();
}

void AbsoluteSensorResistance::ConvertADCPinVoltage( Voltage pinVoltage )
{
    // Scale by gain. Work in 32-bit integers to avoid overflow issues.
    uint32_t tmp = Divide<uint32_t>( pinVoltage * _voltageToResistanceGain, Gain::Scale );
    // Add the offset
    if ( _voltageToResistanceOffsetIsPositive == Discrete::On )
    {
        tmp += _voltageToResistanceOffset;
    }
    else
    {
        tmp -= _voltageToResistanceOffset;
    }

    if ( tmp > ResistanceVeryLow::Maximum )
    {
        _value = ResistanceVeryLow::Error;
    }
    else
    {
        _value = static_cast< ResistanceVeryLow::BaseT >( tmp );
    }
}
