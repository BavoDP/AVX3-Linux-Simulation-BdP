/// Automatic Gearbox Demand StateMachine
///
/// Based on various inputs this determines the automatic gearbox demand a user is requesting
///

//Includes
#include "AutomaticGearboxDemandSTM.h"
#include "MembershipManager.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols::NMEA2000Protocol;


namespace AVX3
{
    AutomaticGearboxDemandSTM::~AutomaticGearboxDemandSTM() /*override*/
    {
        // Only do this for Debug (to find problems) - not required for Release Builds...
        HamJet::RTE::Diagnostics::Debug::WriteLine( __FUNCTION__ );
    }

    /// IStateMachine Changed() function implementation.
    ///
    void AutomaticGearboxDemandSTM::Changed( State previous, State current ) const
    {
        StateChanged( previous, current );
    }


    GearboxState AutomaticGearboxDemandSTM::GearboxDemand() const
    {
        GearboxState demand = GearboxState::Unknown;

        if ( InDemandNeutral() )
        {
            demand = GearboxState::Neutral;
        }
        else if ( InDemandDrive() )
        {
            demand = GearboxState::Drive;
        }
        else if ( InDemandDriveAuto() )
        {
            demand = GearboxState::AutoDrive;
        }
        else if ( InDemandNeutralAuto() )
        {
            demand = GearboxState::AutoNeutral;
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
            // Leave as Unknown
        }
        return demand;
    }

    void AutomaticGearboxDemandSTM::CheckExpiry()
    {
        if ( _waitForGearChangeTimer.IsExpired() )
        {
            _waitForGearChangeTimer.Stop();
            WaitForGearChangeTimerExpired();
        }
    }


    void AutomaticGearboxDemandSTM::HandleGearboxButtonEvent( ButtonEvent gearboxButtonEvent, bool gearboxButtonInactive )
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

    void AutomaticGearboxDemandSTM::Update( GearboxState gearboxFeedbackState,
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
        case GearboxState::AutoDrive:
            FeedbackIsDriveAuto();
            break;
        case GearboxState::AutoNeutral:
            FeedbackIsNeutralAuto();
            break;
        case GearboxState::Drive:
            // NOTE: Only relevant for Auto-Gearbox STM when being Commanded while Overridden in Remote
            FeedbackIsDrive();
            break;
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

    void AutomaticGearboxDemandSTM::Update( GearboxState gearboxOutputState,
                                            bool propulsionLineNotUnderControl )
    {
        if ( ( gearboxOutputState != GearboxState::Unknown ) &&
             ( gearboxOutputState != GearboxState::NotFitted ) )
        {
            // If the Propulsion Controller says it has a Gearbox, update our Demand STM with that fact
            // This must be done first to bring the STM out of Stopped
            GearboxFitted();
        }

        // If the propulsion line is not in remote, force the state of the GearboxDemandSTM to match the gearbox output
        if ( propulsionLineNotUnderControl )
        {
            switch ( gearboxOutputState )
            {
            case GearboxState::AutoDrive:
                // Should not happen when not in Remote, but may occur during transitions to Backup/Local - so just to be safe...
                HamJet::RTE::Diagnostics::Debug::WriteLine( "%s: %s: SHOULDN'T HAPPEN! But it did...", __FUNCTION__, ToString( gearboxOutputState ) );
                ForceDriveAuto();
                break;
            case GearboxState::AutoNeutral:
                // Should not happen when not in Remote, but may occur during transitions to Backup/Local - so just to be safe...
                HamJet::RTE::Diagnostics::Debug::WriteLine( "%s: %s: SHOULDN'T HAPPEN! But it did...", __FUNCTION__, ToString( gearboxOutputState ) );
                ForceNeutralAuto();
                break;
            case GearboxState::Drive:
                // Not allowed for Auto-Gearbox STM - only for non-Auto (manual).
                // The only way into Drive for an Auto-Gearbox is via Backup/Local OR via a Command while Overridden in Remote.
                // So 'cos `propulsionLineNotUnderControl` we must be in Backup/Local so we force the STM to Neutral NOW ready
                // for when we come back to Remote...
                ForceNeutral();
                break;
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

    void AutomaticGearboxDemandSTM::Update( GearboxState gearboxDemandState )
    {
        switch ( gearboxDemandState )
        {
        case GearboxState::AutoDrive:
            ForceDriveAuto();
            break;
        case GearboxState::AutoNeutral:
            ForceNeutralAuto();
            break;
        case GearboxState::Drive:
            // The only way into Drive for an Auto-Gearbox is via Backup/Local OR via a Command while Overridden in Remote.
            // Here we are synchronising to the Leader so it MUST be from a Command... That is OK.
            ForceDrive();
            break;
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

    void AutomaticGearboxDemandSTM::Command( GearboxState gearboxCommandState, AcknowledgeGroupFunction& ack )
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
            // The only way into Drive for an Auto-Gearbox is via Backup/Local OR via a Command while Overridden in Remote.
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

    void AutomaticGearboxDemandSTM::SetAutoEngage( bool engage, bool disableAutoEngage )
    {
        _autoEngageIsDisabled = disableAutoEngage;

        // If auto engage is disabled, we should be forced neutral
        if ( _autoEngageIsDisabled )
        {
            ForceNeutral();
        }
        else
        {
            // Otherwise, engage or disengage normally
            if ( engage )
            {
                EngageDriveAuto();
            }
            else
            {
                DisengageDriveAuto();
            }
        }
    }

    void AutomaticGearboxDemandSTM::SetDisengageDelayTime( TimeInterval delayTime )
    {
        if ( delayTime != _disengageDelayTime )
        {
            // On a bung value set to 0 (no delay). This should never ever happen here as this comes from Parameters - which
            // *ALWAYS* guarantees an in-range value for this particular Parameter.
            // But we leave the check here for consistency and just in case Unit Tests try something evil...
            // There is very little run-time cost as this check is only being applied when the value is *written* (not every
            // single time it is read) and only on change...
            _disengageDelayTime = static_cast<uint32_t>( AVX3::Utilities::InRangeValueOrFallback( delayTime, { TimeInterval::Minimum } ) );
            if ( _waitForGearChangeTimer.IsActive() )
            {
                // Re-start with the new time. Should never happen for this value as it is not changed during normal operation - only
                // when Parameters change - but that will all change for CAP!!! So, In some cases, this may extend the timeout a little,
                // but this should only happen during hybrid mode transitions, when things will take a little longer anyway...
                StartWaitForGearChangeTimer();
            }
        }
    }

    void AutomaticGearboxDemandSTM::SetGearChangeWaitTime( TimeInterval waitTime )
    {
        if ( waitTime != _waitTime )
        {
            // Limit to some kind of a sensible value... All cases can be escaped with a Button Press
            // in the case that the Gearbox does not follow up
            _waitTime = static_cast<uint32_t>( AVX3::Utilities::InRangeValueOrFallback( waitTime, { TimeInterval::Maximum } ) );
            if ( _waitForGearChangeTimer.IsActive() )
            {
                // Re-start with the new time. In some cases, this may extend the timeout a little,
                // but this should only happen during hybrid mode transitions, when things will take a little longer anyway...
                StartWaitForGearChangeTimer();
            }
        }
    }


    bool AutomaticGearboxDemandSTM::IsStoppedOrNotOverridden() /*override*/
    {
        // This STM can only be commanded if we are Overridden but NOT Stopped (while Stopped the PCU should be commanded directly).
        // And we must be Commanded to go to 'Drive' (vs Auto-Drive). So if we're in Drive and we're Stopped or NOT Overridden
        // then we want to fall back to 'N'...
        return !MembershipManager::IsOverridden() || MembershipManager::IsStopped();
    }

}
// namespace AVX3
