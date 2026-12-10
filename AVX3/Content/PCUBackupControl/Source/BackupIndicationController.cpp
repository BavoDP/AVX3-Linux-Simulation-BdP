/// Backup Indication Controller
///
/// Static class to send Indication messages to the Backup network
///
/// Periodically sends various Backup Indication messages.
///

// Includes
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Layout/Area/Area.h"

#include "BackupAvailabilityManager.h"
#include "BackupDemandController.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "Context.h"

#include "BackupIndicationController.h"
#include "BackupNotificationController.h"
#include "Utilities.h"
#include "HJTypes/Utilities.h"

using namespace HamJet::Comms;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities;

namespace AVX3
{
    Network::NetworkPortReference BackupIndicationController::_backupNetworkReference( Network::NoNetwork );

    AVX3Types::PropulsionLineMode BackupIndicationController::_propulsionLineMode = AVX3Types::PropulsionLineMode::Initial;

    HJTypes::GearboxState BackupIndicationController::_shaftEngagementFeedback = HJTypes::GearboxState::Unknown;
    HJTypes::GearboxState BackupIndicationController::_shaftEngagementOutput = HJTypes::GearboxState::Unknown;
    bool BackupIndicationController::_remoteGearboxControlAvailable = false;
    bool BackupIndicationController::_backupGearboxControlAvailable = false;

    HJTypes::IncDec BackupIndicationController::_steeringPulse( HJTypes::IncDec::None );
    HJTypes::IncDec BackupIndicationController::_reversePulse( HJTypes::IncDec::None );
    HJTypes::PercentageBipolarShortish BackupIndicationController::_steeringPosition = 0;
    HJTypes::PercentageBipolarShortish BackupIndicationController::_reversePosition = 0;

    RateLimitedSender BackupIndicationController::_propulsionLineIndicationSender;

    RateLimitedSender BackupIndicationController::_gearboxIndicationSender[BackupIndex::MaximumBackupControlSetCount];
    RateLimitedSender BackupIndicationController::_jetAxesIndicationSender;

    void BackupIndicationController::HandleBackupNetworkEstablished( Network::NetworkPortReference networkReference )
    {
        _backupNetworkReference = networkReference;
    }

    void BackupIndicationController::HandleSystemModelUpdated()
    {
        // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
        _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

        // Set everything back to initial conditions
        _propulsionLineMode = AVX3Types::PropulsionLineMode::Initial;
        _shaftEngagementFeedback = HJTypes::GearboxState::Unknown;
        _shaftEngagementOutput = HJTypes::GearboxState::Unknown;
        _steeringPosition = 0;
        _reversePosition = 0;
    }

    void BackupIndicationController::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine &propulsionLine,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        AVX3Types::PropulsionLineMode priorPropulsionLineMode = _propulsionLineMode;
        bool priorRemoteGearboxControlAvailable = _remoteGearboxControlAvailable;
        bool priorBackupGearboxControlAvailable = _backupGearboxControlAvailable;

        _propulsionLineMode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );
        _remoteGearboxControlAvailable = propulsionLine.RemoteGearboxControlStatus().Equals( AVX3Types::GearboxControlStatus::Available );
        _backupGearboxControlAvailable = propulsionLine.BackupGearboxControlAvailable().Value( false );

        if ( !OperatingConditionManager::IsOperational() )
        {
            // Don't send when not operational
            return;
        }
        if ( ( priorPropulsionLineMode != _propulsionLineMode ) ||
             ( priorRemoteGearboxControlAvailable != _remoteGearboxControlAvailable ) ||
             ( priorBackupGearboxControlAvailable != _backupGearboxControlAvailable ) )
        {
            // Mode has changed so send PropulsionLineIndication message
            SendPropulsionLineIndication(true);

            // The Gearbox Demand field of the GearboxIndication message will change depending on Mode
            SendGearboxIndication( true );
        }
    }

    void BackupIndicationController::HandleIndicationFeedbackUpdated( SystemModels::AVX3::PropulsionLine &propulsionLine,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only update and send if Operational
        if ( OperatingConditionManager::IsOperational() )
        {
            auto priorSteeringPulse = _steeringPulse;
            auto priorReversePulse = _reversePulse;
            auto priorSteeringPosition = _steeringPosition;
            auto priorReversePosition = _reversePosition;

            _steeringPulse = propulsionLine.IndicationOpenLoopSteeringFeedback().Value( HJTypes::IncDec::Invalid );
            _reversePulse = propulsionLine.IndicationOpenLoopReverseFeedback().Value( HJTypes::IncDec::Invalid );
            _steeringPosition = propulsionLine.IndicationSteeringFeedback().Value( HJTypes::PercentageBipolarShortish::Error );
            if ( HJTypes::Utilities::IsBoostRole( Context::JetRole() ) )
            {
                // Boost Jet? Switch to 'Derived' Feedback...
                _reversePosition = propulsionLine.BoostJetDerivedReverseFeedback();
            }
            else
            {
                _reversePosition = propulsionLine.IndicationReverseFeedback().Value( HJTypes::PercentageBipolarShortish::Error );
            }
            if ( ( _steeringPulse != priorSteeringPulse ) ||
                 ( _reversePulse != priorReversePulse ) ||
                 ( _steeringPosition != priorSteeringPosition ) ||
                 ( _reversePosition != priorReversePosition ) )
            {
                SendJetAxesIndication( true );
            }
        }
    }

    void BackupIndicationController::HandleControlShaftEngagementFeedbackUpdated( SystemModels::AVX3::PropulsionLine &propulsionLine,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only update and send if Operational
        if ( OperatingConditionManager::IsOperational() )
        {
            auto priorShaftEngagementFeedback = _shaftEngagementFeedback;

            _shaftEngagementFeedback = propulsionLine.ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown );

            if ( _shaftEngagementFeedback != priorShaftEngagementFeedback )
            {
                SendGearboxIndication( true );
            }
        }
    }

    void BackupIndicationController::HandlePowertrainOutputUpdated( const SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only THIS Propulsion-Line is bound so this MUST be for us...

        // If the source is functional (not expired or invalid), then the call to this function
        // should have come from the SourceManager, which we assume will only update the sources
        // and pull the trigger when we are Operational.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() || !propulsionOutputController.ShaftEngagementOutput().Latched().has_value() );

        HJTypes::GearboxState priorShaftEngagementOutput = _shaftEngagementOutput;
        _shaftEngagementOutput = propulsionOutputController.ShaftEngagementOutput().Value( HJTypes::GearboxState::Unknown );

        // Only send if:
        //   * Operational AND
        //   * not in Backup (because in backup the BackupDemandController demand is used directly)
        if ( ( _shaftEngagementOutput != priorShaftEngagementOutput ) &&
            ( _propulsionLineMode != AVX3Types::PropulsionLineMode::Backup) &&
            ( OperatingConditionManager::IsOperational() ) )
        {
            SendGearboxIndication( true );
        }
    }

    void BackupIndicationController::SendPropulsionLineIndication( bool changed )
    {
        // Don't send anything if not Operational and an Active leader
        if ( !OperatingConditionManager::IsOperational() || ( LeadershipManager::IsLeading( AVX3Types::Group::Backup ) == false ) )
        {
            return;
        }

        bool requestingBackup = BackupAvailabilityManager::RequestingBackup();
        bool fault = BackupNotificationController::HasActiveNotification();
        bool inLocal = ( _propulsionLineMode == AVX3Types::PropulsionLineMode::Local );

        PropulsionLineIndication propulsionLineIndicationMessage( requestingBackup, fault, inLocal );

        if ( _propulsionLineIndicationSender.Send( &propulsionLineIndicationMessage, changed, _backupNetworkReference ) )
        {
            // PENDING: Count success
        }
        else
        {
            // PENDING: Count failure
        }
    }

    // Send gearbox state message. When the BIU gearbox button is "shared"
    // it is available on BIUs associated with the in control ControlStation.
    // We therefore have to send one GearboxIndication message per Area/ControlStation
    void BackupIndicationController::SendGearboxIndication( bool changed )
    {
        // Don't send anything if not Operational and an Active leader
        if ( !OperatingConditionManager::IsOperational() || ( LeadershipManager::IsLeading( AVX3Types::Group::Backup ) == false ) )
        {
            return;
        }

        HJTypes::GearboxState gearboxDemand = HJTypes::GearboxState::Unknown;

        // As we are part of the Backup System, show the Backup Demand if the Propulsion-Line
        // is in Backup, otherwise just trust the Propulsion-Line Output, using shaft-engagement output
        // to get the correct behaviour for hybrid vessels.
        if ( _propulsionLineMode == AVX3Types::PropulsionLineMode::Backup )
        {
            gearboxDemand = BackupDemandController::GearboxDemand();
        }
        else
        {
            // Send the "demand" as what the Gearbox is currently changing to.
            gearboxDemand = _shaftEngagementOutput;
        }

        for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
        {
            SystemModels::AVX3::BackupControlSet* pbackupControlSet = BackupIndex::GetBackupControlSet( i );
            bool inControl = pbackupControlSet->ParentControlStation()->IsInControl();
            HJTypes::AreaIndex areaIndex = pbackupControlSet->ParentControlStation()->ParentArea()->Index();
            HJTypes::ControlStationIndex controlStationIndex = pbackupControlSet->ParentControlStation()->Index();

            // Determine the gearbox input availability
            bool sharedGearboxAvailable = ( _remoteGearboxControlAvailable && inControl && pbackupControlSet->GearboxButtonIsShared() );
            bool backupGearboxControlAvailable = pbackupControlSet->InputAvailable() && _backupGearboxControlAvailable;
            bool gearboxInputAvailability = ( _shaftEngagementFeedback != HJTypes::GearboxState::NotFitted &&
                                            ( backupGearboxControlAvailable || sharedGearboxAvailable ) );

            GearboxIndication gearboxIndicationMessage( _shaftEngagementFeedback, gearboxDemand, areaIndex, controlStationIndex, gearboxInputAvailability );

            if ( _gearboxIndicationSender[i].Send( &gearboxIndicationMessage, changed, _backupNetworkReference ) )
            {
                // PENDING: Count success
            }
            else
            {
                // PENDING: Count failure
            }
        }

    }


    void BackupIndicationController::SendJetAxesIndication( bool changed /*=false*/ )
    {
        // Don't send anything if not Operational and an Active leader
        if ( !OperatingConditionManager::IsOperational() || ( LeadershipManager::IsLeading( AVX3Types::Group::Backup ) == false ) )
        {
            return;
        }

        if ( const auto location = Context::PropulsionLineLocation();
             IsValid( location ) )
        {
            // Send a JetAxesIndication message for the steering and reverse feedback
            AVX3Types::TrackbarAxisFeedback steeringFeedback = Utilities::MapToFourSectionTrackbarAxisFeedback( _steeringPosition );
            AVX3Types::TrackbarAxisFeedback reverseFeedback = Utilities::MapToThreeSectionTrackbarAxisFeedback( _reversePosition );

            JetAxesIndication jetAxesIndication = JetAxesIndication( location,
                                                                     steeringFeedback, reverseFeedback, _steeringPulse, _reversePulse );
            if ( _jetAxesIndicationSender.Send( &jetAxesIndication, changed, _backupNetworkReference ) )
            {
                // PENDING: Count success
            }
            else
            {
                // PENDING: Count failure
            }
        }

    }

    void BackupIndicationController::HandleBackupAvailabilitySTMStateChanged( uint8_t index,
                                                                              BackupAvailabilitySTM::State previous,
                                                                              BackupAvailabilitySTM::State current )
    {
        ( void )previous;
        ( void )current;
        ( void )index;
        if ( OperatingConditionManager::IsOperational() )
        {
            // Update on BackupAvailabilitySTM state changed
            SendGearboxIndication( true );
        }
    }

}
