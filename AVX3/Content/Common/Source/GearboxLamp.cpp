/// Manages the Gearbox State Indicators: Drive, Neutral and Backflush.
///
/// Consists of three AdjustableIndicators for D, N, B; and an optional "Availability" AdjustableIndicator.
///
/// NOTE that this class provides a base - it is expected to be used by a derived class to actually control the Gearbox Lamps
/// for the particular Unit it is in.
///

// Includes
#include "GearboxLamp.h"

#include "PWMFlusher.h"
#include "LampTester.h"
#include "IlluminationManager.h"

using namespace HamJet::Types::HJTypes;


namespace AVX3
{
    // Local data
    uint8_t GearboxLamp::_flashTicks = 0;

    Indicator* GearboxLamp::_pdrive = nullptr;
    Indicator* GearboxLamp::_pneutral = nullptr;
    Indicator* GearboxLamp::_pbackflush = nullptr;
    Indicator* GearboxLamp::_pbutton = nullptr;

    GearboxLamp::LampState GearboxLamp::_driveState = GearboxLamp::LampState::Inactive;
    GearboxLamp::LampState GearboxLamp::_neutralState = GearboxLamp::LampState::Inactive;
    GearboxLamp::LampState GearboxLamp::_backflushState = GearboxLamp::LampState::Inactive;
    GearboxLamp::LampState GearboxLamp::_buttonState = GearboxLamp::LampState::Inactive;


    // Class Implementation

    void GearboxLamp::Init( AdjustableIndicator& driveIndicator,
                            AdjustableIndicator& neutralIndicator,
                            AdjustableIndicator& backflushIndicator,
                            AdjustableIndicator* pavailabilityIndicator )
    {
        // Store the pointers to the indicators and initialise
        LampTester::AddIndicator( driveIndicator );
        IlluminationManager::AddIndicator( driveIndicator );

        LampTester::AddIndicator( neutralIndicator );
        IlluminationManager::AddIndicator( neutralIndicator );

        LampTester::AddIndicator( backflushIndicator );
        IlluminationManager::AddIndicator( backflushIndicator );

        // This one is optional...
        if ( pavailabilityIndicator != nullptr )
        {
            LampTester::AddIndicator( *pavailabilityIndicator );
            IlluminationManager::AddIndicator( *pavailabilityIndicator );
        }

        _pdrive = &driveIndicator;
        _pneutral = &neutralIndicator;
        _pbackflush = &backflushIndicator;
        _pbutton = pavailabilityIndicator;
    }


    void GearboxLamp::UpdateIndication( GearboxState gearboxState, GearboxState gearboxDemand )
    {
        switch ( gearboxState )
        {
        case GearboxState::Drive:
        case GearboxState::AutoDrive:
            _driveState = LampState::Active;
            _neutralState = LampState::Inactive;
            _backflushState = LampState::Inactive;
            break;
        case GearboxState::Neutral:
        case GearboxState::AutoNeutral:
            _driveState = LampState::Inactive;
            _neutralState = LampState::Active;
            _backflushState = LampState::Inactive;
            break;
        case GearboxState::Backflush:
            _driveState = LampState::Inactive;
            _neutralState = LampState::Inactive;
            _backflushState = LampState::Active;
            break;
        case GearboxState::NotFitted:
            // Systems Team say to drive nothing if no gearbox fitted
        case GearboxState::Unknown:
        default:
            // Set none true
            _driveState = LampState::Inactive;
            _neutralState = LampState::Inactive;
            _backflushState = LampState::Inactive;
            break;
        }

        if ( gearboxDemand != gearboxState )
        {
            switch ( gearboxDemand )
            {
            case GearboxState::Drive:
                _driveState = LampState::Flashing;
                break;
            case GearboxState::Neutral:
                _neutralState = LampState::Flashing;
                break;
            case GearboxState::Backflush:
                _backflushState = LampState::Flashing;
                break;
            case GearboxState::NotFitted:
            case GearboxState::Unknown:
            default:
                // Set none true
                break;
            }
        }
    }

    void GearboxLamp::Tick()
    {
        bool urgent = false;
        if ( !LampTester::TestInProgress() )
        {
            TickBinary();
            urgent = TickFlashing();
        }
        PWMFlusher::RequestFlush( urgent );
    }


    void GearboxLamp::TickBinary()
    {
        bool driveState = ( _driveState == LampState::Active ) ? true : false;
        bool neutralState = ( _neutralState == LampState::Active ) ? true : false;
        bool backflushState = ( _backflushState == LampState::Active ) ? true : false;
        bool buttonState = ( _buttonState == LampState::Active ) ? true : false;

        if ( _pdrive != nullptr )
        {
            _pdrive->SetState( driveState );
        }
        if ( _pneutral != nullptr )
        {
            _pneutral->SetState( neutralState );
        }
        if ( _pbackflush != nullptr )
        {
            _pbackflush->SetState( backflushState );
        }
        if ( _pbutton != nullptr )
        {
            _pbutton->SetState( buttonState );
        }
    }

    bool GearboxLamp::TickFlashing()
    {
        bool anythingFlashing = false;
        Indicator* plampToFlash = nullptr;

        if ( _flashTicks == 0 )
        {
            static_assert( 4 * ( _FlashPeriod / _TickPeriod ) <= UINT8_MAX, "Size of GearboxLamp::_flashTicks is too small." );
            _flashTicks = (uint8_t)( 4 * ( _FlashPeriod / _TickPeriod ) );
        }
        if ( _driveState == LampState::Flashing )
        {
            plampToFlash = _pdrive;
        }
        else if ( _neutralState == LampState::Flashing )
        {
            plampToFlash = _pneutral;
        }
        else if ( _backflushState == LampState::Flashing )
        {

            plampToFlash = _pbackflush;
        }
        else
        {
            plampToFlash = nullptr;
        }

        // plampToFlash will be nullptr if there's no lamp to flash
        if ( plampToFlash != nullptr )
        {
            static bool on = false;

            anythingFlashing = true;
            // Toggle every ( _FlashPeriod / _TickPeriod )
            if ( (_flashTicks % ( _FlashPeriod / _TickPeriod )) == 0 )
            {
                on = !on;
            }
            plampToFlash->SetState( on );
            _flashTicks--;
        }
        return anythingFlashing;
    }

}
