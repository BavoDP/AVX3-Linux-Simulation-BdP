/// Manages the Lamps for indicating DPI status and functionality.
///

// Includes
#include "DPILamp.h"
#include "DirectPropulsionController.h"

#include "OperatingConditionManager.h"

using namespace HamJet::RTE;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Drivers::HWMap;
using namespace HamJet::Data::Utilities;


namespace AVX3
{
    GPIOIndicator DPILamp::_redControl;
    GPIOIndicator DPILamp::_greenControl;
    GPIOIndicator DPILamp::_redDPI;
    GPIOIndicator DPILamp::_greenDPI;
    // All Flashable Indicators are created with State = false. This will get written to the Pin at the first Tick.
    FlashableIndicator DPILamp::_redControlIndicator;
    FlashableIndicator DPILamp::_greenControlIndicator;
    FlashableIndicator DPILamp::_redDPIIndicator;
    FlashableIndicator DPILamp::_greenDPIIndicator;

    Timing::ExpiryTimer DPILamp::_indicationTimer;


    // Class Implementation

    void DPILamp::Init( OutputPin redControl, OutputPin greenControl,
                        OutputPin redDPI, OutputPin greenDPI )
    {
        // Set up the Indicators
        _redControl.SetPin( redControl );
        _greenControl.SetPin( greenControl );
        _redDPI.SetPin( redDPI );
        _greenDPI.SetPin( greenDPI );

        _redControlIndicator.SetIndicator( _redControl );
        _greenControlIndicator.SetIndicator( _greenControl );
        _redDPIIndicator.SetIndicator( _redDPI );
        _greenDPIIndicator.SetIndicator( _greenDPI );
    }


    void DPILamp::Update()
    {
        if ( _indicationTimer.IsExpired() )
        {
            _indicationTimer.Stop();
        }

        if ( _indicationTimer.IsRunning() )
        {
            _redControlIndicator.Set( FlashableIndicator::FastOnOff );
            _greenControlIndicator.Set( FlashableIndicator::FastOffOn );
            _redDPIIndicator.Set( FlashableIndicator::FastOffOn );
            _greenDPIIndicator.Set( FlashableIndicator::FastOnOff );
        }
        else if ( !OperatingConditionManager::IsOperational() )
        {
            // Not operational - turn all the indicators off
            _redControlIndicator.Set( FlashableIndicator::Off );
            _greenControlIndicator.Set( FlashableIndicator::Off );
            _redDPIIndicator.Set( FlashableIndicator::Off );
            _greenDPIIndicator.Set( FlashableIndicator::Off );
        }
        else
        {
            //                          -- Control --   -- DP Interface --
            // Green                     In Control      In Range
            // Flashing Green            Available         ---
            // Flashing Red / Green        ---             ---
            // Flashing Red              Overruled       Out Of Range
            // Red                       Not Available   No signal
            //
            if ( DirectPropulsionController::ThisDPIsInControl() )
            {
                // Green = In Control
                _greenControlIndicator.Set( FlashableIndicator::On );
                _redControlIndicator.Set( FlashableIndicator::Off );
            }
            else if ( DirectPropulsionController::ThisDPIsAllowed() &&
                      DirectPropulsionController::ThisDPIsAvailable() &&
                      !DirectPropulsionController::ThisDPIsOverridden() )
            {
                // Flashing Green = Available
                _greenControlIndicator.Set( FlashableIndicator::OnOff );
                _redControlIndicator.Set( FlashableIndicator::Off );
            }
            else if ( !DirectPropulsionController::ThisDPIsAllowed() ||
                      DirectPropulsionController::ThisDPIsOverridden() )
            {
                // Flashing Red = Overruled
                _greenControlIndicator.Set( FlashableIndicator::Off );
                _redControlIndicator.Set( FlashableIndicator::OnOff );
            }
            else
            {
                // Red = Not Available
                _greenControlIndicator.Set( FlashableIndicator::Off );
                _redControlIndicator.Set( FlashableIndicator::On );
            }

            const auto az = DirectPropulsionController::AzimuthDemandInput();
            const auto mag = DirectPropulsionController::MagnitudeDemandInput();
            if ( IsInRange( az ) && IsInRange( mag ) )
            {
                // Green = In Range
                _greenDPIIndicator.Set( FlashableIndicator::On );
                _redDPIIndicator.Set( FlashableIndicator::Off );
            }
            // The 'Error' state specifically indicates 'No Signal' (as well as some other errors)
            else if ( IsError( az ) || IsError( mag )  )
            {
                // Red = No Signal
                _greenDPIIndicator.Set( FlashableIndicator::Off );
                _redDPIIndicator.Set( FlashableIndicator::On );
            }
            else
            {
                // Flashing Red = Out Of Range
                _greenDPIIndicator.Set( FlashableIndicator::Off );
                _redDPIIndicator.Set( FlashableIndicator::OnOff );
            }
        }
    }


    bool DPILamp::HandleLampTestCommand( const LampTestParameterPairs& fields,
                                          NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        if ( !fields.Duration.IsRelevant() )
        {
            // Haven't got everything we need...
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else if ( !IsInRange( fields.Duration.GetValue() ) )
        {
            // Not a valid duration...
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            // All good! Do that thang...
            if ( fields.Duration.GetValue() == 0 )
            {
                // Anything less than a second is counted as '0' (stop test)
                // If it's not running do nothing so we don't interfere with the Indicators
                if ( _indicationTimer.IsRunning() )
                {
                    _indicationTimer.Start( 0 );
                }
            }
            else
            {
                _indicationTimer.Start( Convert::ToInteger<uint32_t>( fields.Duration.GetValue(), 1000 ) );
            }
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        }
        // This is a Command - we ALWAYS send an Ack
        return true;
    }

}
// namespace AVX3
