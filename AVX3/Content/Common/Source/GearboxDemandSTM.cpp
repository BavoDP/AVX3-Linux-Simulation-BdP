/// Gearbox Demand state-machine
///
/// Based on various inputs this determines the gearbox demand a user is requesting
///

//Includes
#include "GearboxDemandSTM.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols::NMEA2000Protocol;


namespace AVX3
{
    GearboxDemandSTM::~GearboxDemandSTM() /*override*/
    {
        // Only do this for Debug (to find problems) - not required for Release Builds...
        HamJet::RTE::Diagnostics::Debug::WriteLine( __FUNCTION__ );
    }

    /// IStateMachine Changed() function implementation.
    ///
    void GearboxDemandSTM::Changed( State previous, State current ) const
    {
        // Shut gcc up
        (void)previous;
        (void)current;
    }


    GearboxState GearboxDemandSTM::GearboxDemand() const
    {
        GearboxState demand;

        if ( InDemandNeutral() )
        {
            demand = GearboxState::Neutral;
        }
        else if ( InDemandDrive() )
        {
            demand = GearboxState::Drive;
        }
        else if ( InDemandBackflush() )
        {
            demand = GearboxState::Backflush;
        }
        else if ( _state == State::NotFitted )
        {
            demand = GearboxState::NotFitted;
        }
        else
        {
            demand = GearboxState::Unknown;
        }
        return demand;
    }

    void GearboxDemandSTM::CheckExpiry()
    {
        if ( _waitForGearChangeTimer.IsExpired() )
        {
            _waitForGearChangeTimer.Stop();
            WaitForGearChangeTimerExpired();
        }
    }

    void GearboxDemandSTM::HandleGearboxButtonEvent( ButtonEvent gearboxButtonEvent, bool gearboxButtonInactive )
    {
        switch ( gearboxButtonEvent )
        {
        case ButtonEvent::ShortPress:
            GearboxButtonPressed();
            break;
        case ButtonEvent::Held:
            GearboxButtonHeld();
            break;
        case ButtonEvent::LongPress:
            GearboxButtonReleased();
            break;
        case ButtonEvent::Stuck:
            // If the button is stuck, act as though it has been released
            GearboxButtonReleased();
            break;
        default:
            // No event, but kick the state machine out of backflush if required
            // (for example, control transfers will not generate LongPress events, but the button
            // will be released either way)
            if ( gearboxButtonInactive )
            {
                GearboxButtonReleased();
            }
            break;
        }
    }

    void GearboxDemandSTM::Update( GearboxState gearboxFeedbackState,
                                   bool forceNeutral, bool allowForceUnknown )
    {
        if ( gearboxFeedbackState != GearboxState::NotFitted )
        {
            // If the Propulsion Controller says it has a Gearbox, update our Demand STM with that fact
            // This must be done first to bring the STM out of Stopped
            GearboxFitted();
        }

        switch ( gearboxFeedbackState )
        {
        // Manual gearboxes don't support Auto engagement - treat as 'Drive'
        case GearboxState::AutoDrive:
        case GearboxState::Drive:
            FeedbackIsDrive();
            break;
        // Manual gearboxes don't support Auto engagement - treat as 'Neutral'
        case GearboxState::AutoNeutral:
        case GearboxState::Neutral:
            FeedbackIsNeutral();
            break;
        case GearboxState::Backflush:
            FeedbackIsBackflush();
            break;
        case GearboxState::Unknown:
            // Call ForceUnknown with the same criteria as the other "Force" functions, but based on Feedback instead of Output
            if ( allowForceUnknown )
            {
                ForceUnknown();
            }
            break;
        case GearboxState::NotFitted:
            ForceNotFitted();
            break;
        default:
            // Should never happen
            _DEBUG_ASSERT_( false );
            break;
        }

        if ( forceNeutral )
        {
            ForceNeutral();
        }
    }

    void GearboxDemandSTM::Update( GearboxState gearboxOutputState,
                                   bool propulsionLineNotUnderControl )
    {
        if ( gearboxOutputState != GearboxState::NotFitted )
        {
            // If the Propulsion Controller says it has a Gearbox, update our Demand STM with that fact
            // This must be done first to bring the STM out of Stopped
            GearboxFitted();
        }

        // If the propulsion line is not under control of the caller, force the state of the GearboxDemandSTM to match the gearbox output
        if ( propulsionLineNotUnderControl )
        {
            switch ( gearboxOutputState )
            {
            // Manual gearboxes don't support Auto engagement - treat as 'Drive'
            case GearboxState::AutoDrive:
            case GearboxState::Drive:
                ForceDrive();
                break;
            // Manual gearboxes don't support Auto engagement - treat as 'Neutral'
            case GearboxState::AutoNeutral:
            case GearboxState::Neutral:
                ForceNeutral();
                break;
            case GearboxState::Backflush:
                ForceBackflush();
                break;
            case GearboxState::Unknown:
                // Don't call ForceUnknown here, do this based off Feedback instead.
                // This is to avoid a startup race condition
                // http://hamctl/trac/ticket/5463
                break;
            case GearboxState::NotFitted:
                // Do nothing
                break;
            default:
                // Should never happen
                _DEBUG_ASSERT_( false );
                break;
            }
        }
    }

    void GearboxDemandSTM::Update( GearboxState gearboxDemandState )
    {
        switch ( gearboxDemandState )
        {
        // Manual gearboxes don't support Auto engagement - treat as 'Drive'
        case GearboxState::AutoDrive:
        case GearboxState::Drive:
            ForceDrive();
            break;
        // Manual gearboxes don't support Auto engagement - treat as 'Neutral'
        case GearboxState::AutoNeutral:
        case GearboxState::Neutral:
            ForceNeutral();
            break;
        case GearboxState::Backflush:
            ForceBackflush();
            break;
        case GearboxState::Unknown:
            ForceUnknown();
            break;
        case GearboxState::NotFitted:
            // PENDING: Should we check if we think the Gearbox is NotFitted?
            // Or do we just ignore it and do nothing?
            break;
        default:
            // Should never happen
            _DEBUG_ASSERT_( false );
            break;
        }
    }

    void GearboxDemandSTM::Command( GearboxState gearboxCommandState,
                                    AcknowledgeGroupFunction& ack )
    {
        switch ( gearboxCommandState )
        {
        case GearboxState::Neutral:
            ForceNeutral();
            // We don't have time to wait to see if we actually achieved Neutral
            // Leave it up to the Commander to check
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
            break;
        case GearboxState::Drive:
            ForceDrive();
            // We don't have time to wait to see if we actually achieved Drive
            // Leave it up to the Commander to check
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
            break;
        default:
            // Going to Back-flush or other modes is NOT ALLOWED
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
            break;
        }
    }

}
// namespace AVX3
