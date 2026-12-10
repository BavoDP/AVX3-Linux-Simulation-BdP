/// Backup Availability Manager
///

// Includes
#include "AVX3Types/Types.h"
#include "AVX3Types/Utilities.h"
#include "HJTypes/Utilities.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJNetworkComms/NetworkService.h"

#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/BackupControlSet.h"
#include "AVX3SystemModel/Caster.h"

#include "BackupModelManager.h"
#include "BackupAvailabilityManager.h"
#include "BackupDemandController.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "Context.h"

#include "BackupIndicationController.h"
#include "LampTester.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Comms;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Models;
using HamJet::DataAccess::FileSystemManager;


namespace AVX3
{
    Network::NetworkPortReference BackupAvailabilityManager::_backupNetworkReference( Network::NoNetwork );

    static_assert( BackupIndex::MaximumBackupControlSetCount == 6,
                   "BackupIndex::MaximumBackupControlSetCount changed. Array initialisers needs to be updated" );

    /// Set the indexes of our State Machines to 0..BackupIndex::MaximumBackupControlSetCount
    /// This results in a 1:1 map of BackupIndex indices to BackupAvailabilitySTM indices.
    BackupAvailabilitySTM BackupAvailabilityManager::_backupAvailabilitySTM[BackupIndex::MaximumBackupControlSetCount] =
    {
        BackupAvailabilitySTM( 0 ), BackupAvailabilitySTM( 1 ), BackupAvailabilitySTM( 2 ),
        BackupAvailabilitySTM( 3 ), BackupAvailabilitySTM( 4 ), BackupAvailabilitySTM( 5 ),
    };

    ButtonStateReceiver BackupAvailabilityManager::_onOffButton[BackupIndex::MaximumBackupControlSetCount];
    ExpiryTimer BackupAvailabilityManager::_lampTestsInProgressTimer;
    bool BackupAvailabilityManager::_stationLampTestInProgress[BackupIndex::MaximumBackupControlSetCount];

    bool BackupAvailabilityManager::_inControlBackupControlSetCommsLost = false;
    bool BackupAvailabilityManager::_allBackupControlSetCommsLost = false;

    static_assert( SystemModels::AVX3::SystemConstraints::MaximumAreas == 6,
        "SystemConstraints::MaximumAreas changed. Array initialisers needs to be updated" );
    BackupAvailabilityManager::NVIlluminationData BackupAvailabilityManager::_nvIlluminationData =
    {
        {
            // Default to Maximum when there's no prior values stored
            IlluminationLevel::Maximum, IlluminationLevel::Maximum, IlluminationLevel::Maximum,
            IlluminationLevel::Maximum, IlluminationLevel::Maximum, IlluminationLevel::Maximum
        },
        // Unlike the actual "Indication Is Enabled" - NV Data defaults to ON.
        // We will *ALWAYS* read this from NV *BEFORE* trying to send it, and if there's nothing in NV then that corresponds
        // to having no Node Record (un-configured) - in which case it is safe to turn ON...
        true
    };

    bool BackupAvailabilityManager::_requestingBackup = false;

    RateLimitedSender BackupAvailabilityManager::_backupAvailabilityIndicationSender[BackupIndex::MaximumBackupControlSetCount];

    PropulsionLineMode BackupAvailabilityManager::_propulsionLineMode = PropulsionLineMode::Initial;

    SystemModels::AVX3::RemoteController* BackupAvailabilityManager::_pactiveRemoteController = nullptr;

    SystemModels::AVX3::ControlStation* BackupAvailabilityManager::_pinControlStation = nullptr;


    void BackupAvailabilityManager::Init()
    {
        // We don't need to default this as we check the version that was loaded in before using them
        NVIlluminationData buffer;

        ErrorNo result = ErrorNo::ErrorUnknown;
        uint8_t storedFileMajorVersion = 0;
        uint8_t storedFileMinorVersion = 0;

        HamJet::DataAccess::NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
        if ( pfileSystem != nullptr )
        {
            result = pfileSystem->ReadFile( _NVDirectoryID, _NVAreaIlluminationID, sizeof( NVIlluminationData ), &buffer,
                                            nullptr, &storedFileMajorVersion, &storedFileMinorVersion );
        }

        // We only have one supported Major version right now
        if ( storedFileMajorVersion != _NVFileMajorVersion )
        {
            result = ErrorVersion;
        }
        if ( result == ErrorOK )
        {
            // Good to go
            for ( uint32_t i = 0; i < SystemModels::AVX3::SystemConstraints::MaximumAreas; i++ )
            {
                _nvIlluminationData.AreaLevels[i] = buffer.AreaLevels[i];
            }
            if ( storedFileMinorVersion == _NVFileMinorVersion )
            {
                _nvIlluminationData.VesselIndicationIsEnabled = buffer.VesselIndicationIsEnabled;
            }
            else
            {
                // ALWAYS default to ON if NV doesn't know...
                _nvIlluminationData.VesselIndicationIsEnabled = true;
            }
        }
        else
        {
            // Leave at static default
        }
    }

    void BackupAvailabilityManager::HandleBackupNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference )
    {
        _backupNetworkReference = networkReference;
    }

    void BackupAvailabilityManager::HandleSystemModelUpdated()
    {
        // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
        _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

        // Set everything back to initial conditions
        for ( uint32_t i = 0; i < BackupIndex::MaximumBackupControlSetCount; i++ )
        {
            _backupAvailabilitySTM[i].Reset();
            (void)_onOffButton[i].Update( ButtonState::IsUnknown );
        }
        _inControlBackupControlSetCommsLost = false;
        _allBackupControlSetCommsLost = false;
        _requestingBackup = false;
        _propulsionLineMode = PropulsionLineMode::Initial;
        _pactiveRemoteController = nullptr;

        // Initialise from the new System Model
        for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
        {
            SystemModels::AVX3::BackupControlSet* pbackupControlSet = BackupIndex::GetBackupControlSet( i );
            pbackupControlSet->SetInputAvailable( false );

            _backupAvailabilitySTM[i].LinkRequestingBackup( &_requestingBackup );
        }
    }

    void BackupAvailabilityManager::Tick()
    {
        bool inControlBIULostComms = false;

        uint32_t lostCommsBIUCount = 0;
        // Check the Console Node of the Backup Input Unit that is bound to the On/Off functionality for loss of comms
        for ( uint32_t backupIndex = 0; backupIndex < BackupIndex::MaximumBackupControlSetCount; backupIndex++ )
        {
            AreaIndex area = AreaIndex::None;
            ControlStationIndex controlStation = ControlStationIndex::None;
            bool isInControl = false;
            if ( BackupControlSetIsMissing( backupIndex, isInControl ) )
            {
                lostCommsBIUCount++;
                if ( isInControl )
                {
                    inControlBIULostComms = true;
                }
            }
        }

        _allBackupControlSetCommsLost = ( lostCommsBIUCount >= BackupIndex::BackupControlSetCount() );
        if ( _allBackupControlSetCommsLost )
        {
            for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
            {
                _backupAvailabilitySTM[i].AllBIUsLostComms();
            }
        }
        else if ( inControlBIULostComms != _inControlBackupControlSetCommsLost )
        {
            // Handle change of in control BIU lost comms event
            _inControlBackupControlSetCommsLost = inControlBIULostComms;
            if ( inControlBIULostComms )
            {
                for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
                {
                    // Everyone is 'in control' when in control BIU lost comms
                    _backupAvailabilitySTM[i].SetInControl( true );
                }
            }
            else
            {
                // Re-gained comms to in control BIU
                uint32_t inControlBackupControlSetIndex = BackupIndex::FindIndex( _pinControlStation->ParentArea()->Index(),
                                                                                  _pinControlStation->Index() );
                for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
                {
                    _backupAvailabilitySTM[i].SetInControl( i == inControlBackupControlSetIndex );
                }
            }
        }
        else
        {
            // Have neither lost all nor the In Control BIU.
            // Nothing special to do here.
        }
    }

    void BackupAvailabilityManager::HandleAreaIlluminationUpdated( SystemModels::AVX3::RemoteController& remoteController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Ignore Operating Condition - Area Illumination may be updated at any time.
        // We can only get this far if we got updated by a Trusted Active Leader of the Remote System - and that's plenty good enough!

        // We only ever get Updates from the active RemoteController - check that Expiries are also
        // coming from the active one...
        if ( eventFlags.LatchedSourceUpdated || (&remoteController == _pactiveRemoteController) )
        {
            _pactiveRemoteController = &remoteController;

            // The fallback value only matters for an Expiry - for Updates, a boolean Source CANNOT be Out-Of-Range or invalid.
            // So let's fall-back to 'Enabled'...
            bool indicationIsEnabled = remoteController.VesselIndicationIsEnabled().Value( true );
            bool enableChanged = _nvIlluminationData.VesselIndicationIsEnabled != indicationIsEnabled;
            _nvIlluminationData.VesselIndicationIsEnabled = indicationIsEnabled;
            // Let's drink our own Kool-Aid...
            Indicator::EnableIndication( indicationIsEnabled );

            bool levelChanged = false;
            // Now look for changes to Illumination Levels and pass on to the Backup network if required...
            for ( uint32_t i = 0; i < SystemModels::AVX3::SystemConstraints::MaximumAreas; i++ )
            {
                bool thisOneChanged = false;
                if ( const auto illuminationLevel = ( remoteController.AreaIlluminationLevel( i ) != nullptr ) ?
                                                      remoteController.AreaIlluminationLevel( i )->Latched() : std::nullopt;
                     illuminationLevel.has_value() )
                {
                    if ( illuminationLevel.value() != _nvIlluminationData.AreaLevels[i] )
                    {
                        _nvIlluminationData.AreaLevels[i] = illuminationLevel.value();
                        thisOneChanged = true;
                    }
                }
                else
                {
                    // SID-5-2284: Remain at current level
                }
                if ( enableChanged || thisOneChanged )
                {
                    // Update this Area's indication now
                    SendBackupAvailabilityIndication( i, true );
                    levelChanged = levelChanged || thisOneChanged;
                }
            }

            if ( enableChanged || levelChanged )
            {
                // Save the change to NV
                ErrorNo result = ErrorNo::ErrorNotInitialised;
                HamJet::DataAccess::NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
                if ( pfileSystem != nullptr )
                {
                    result = pfileSystem->WriteFile( _NVDirectoryID, _NVAreaIlluminationID,
                                                     sizeof( NVIlluminationData ), &_nvIlluminationData,
                                                     _NVFileMajorVersion, _NVFileMinorVersion );
                }
                if ( result == ErrorNoEntry )
                {
                    (void)pfileSystem->CreateFile( _NVDirectoryID, _NVAreaIlluminationID,
                                                   sizeof( NVIlluminationData ), &( _nvIlluminationData ),
                                                   _NVFileMajorVersion, _NVFileMinorVersion );
                }
                else
                {
                    // Either we have no FileSystem, there was an unrecoverable error, or it all went OK.
                    // Do nothing.
                }
            }
        }
    }

    void BackupAvailabilityManager::HandleBackupOnOffInputUpdated( SystemModels::AVX3::BackupControlSet& backupControlSet,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // If we've lost the Backup Control Set then update the On/Off button with IsUnknown so that a press->lost comms->up doesn't count as a press
        const auto buttonState = backupControlSet.OnOff().Value( ButtonState::IsUnknown );
        SystemModels::AVX3::ControlStation* pcontrolStation = backupControlSet.ParentControlStation();
        if ( pcontrolStation == nullptr )
        {
            // This backupControlSet isn't bound to a ControlStation
        }
        else
        {
            uint32_t backupIndex = BackupIndex::FindIndex( pcontrolStation->ParentArea()->Index(), pcontrolStation->Index() );
            if ( backupIndex < BackupIndex::MaximumBackupControlSetCount )
            {
                switch ( _onOffButton[backupIndex].Update( buttonState ) )
                {
                case ButtonEvent::ShortPress:
                case ButtonEvent::LongPress:
                    _backupAvailabilitySTM[backupIndex].OnOffPressed();
                    break;
                case ButtonEvent::Stuck:
                case ButtonEvent::Unstuck:
                    // PENDING: Need to work out what to do here. Maybe nothing.
                    break;
                default:
                    // Do nothing.
                    break;
                }
            }
        }
    }

    void BackupAvailabilityManager::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        PropulsionLineMode priorMode = _propulsionLineMode;
        _propulsionLineMode = propulsionLine.Mode().Value( PropulsionLineMode::Unknown );

        if ( ( priorMode != _propulsionLineMode ) && ( OperatingConditionManager::IsOperational() ) )
        {
            SendAllBackupAvailabilityIndication(true);
        }
    }

    void BackupAvailabilityManager::HandleControlTransferLockedUpdated( SystemModels::AVX3::RemoteController& remoteController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // We only ever get Updates from the active RemoteController - check that Expiries are
        // coming from the active one...
        if ( eventFlags.LatchedSourceUpdated || (&remoteController == _pactiveRemoteController) )
        {
            bool controlTransferIsLocked = ( ( _pactiveRemoteController->ControlStationInControl() != nullptr ) &&
                                             ( remoteController.ControlTransferLocked().Equals( true ) ) );
            SetLockedOut( controlTransferIsLocked );
        }
    }


    void BackupAvailabilityManager::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
            const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // We only ever get Updates from the active RemoteController - check that Expiries are
        // coming from the active one...
        if ( eventFlags.LatchedSourceUpdated || (&remoteController == _pactiveRemoteController) )
        {
            _pactiveRemoteController = &remoteController;

            SystemModels::AVX3::ControlStation* ppriorinControlStation = _pinControlStation;
            _pinControlStation = _pactiveRemoteController->ControlStationInControl();
            bool inControlStationChanged = ( ppriorinControlStation != _pinControlStation );

            // We act as though we're in Control if no ControlStation is in Control or
            // the in control backup control set lost comms
            if ( ( _pinControlStation == nullptr ) || _inControlBackupControlSetCommsLost )
            {
                for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
                {
                    _backupAvailabilitySTM[i].SetInControl( true );
                }
            }
            else if ( inControlStationChanged )
            {
                // If the _pinControlStation is not nullptr, then the call to this function
                // should have come from the SourceManager rather than following an expiry.
                // We assume the sourceManager will only update the sources and pull the trigger when we are Operational.
                _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

                uint32_t inControlBackupControlSetIndex = BackupIndex::FindIndex( _pinControlStation->ParentArea()->Index(),
                                                                                  _pinControlStation->Index() );
                for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
                {
                    _backupAvailabilitySTM[i].SetInControl( i == inControlBackupControlSetIndex );
                }
            }
            else
            {
                // Nothing to do
            }
        }
    }

    /// Handle Lamp Test Indication parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTestIndication)
    ///
    void BackupAvailabilityManager::HandleLampTestIndicationMessage( const LampTestIndication& message,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            // Only update if operational
            return;
        }

        // We expect LampTestIndication Messages at least every second while a LampTest is running.
        // If they go missing for the Minimum Test Duration, we cancel any running tests.
        // This aligns with the LampTester behaviour that the CIU/MBU/Helms have
        _lampTestsInProgressTimer.Start( LampTester::Duration::Minimum * 1000 );

        // Detect additional Lamp Tests
        static_assert( LampTestIndication::AreaCapacity == LampTestIndication::ControlStationCapacity,
                       "Below loop assumes AreaCapacity == ControlStationCapacity" );
        for ( uint_fast8_t messageIndex = 0; messageIndex < LampTestIndication::AreaCapacity; ++messageIndex )
        {
            auto area = message.Area[messageIndex];
            auto station = message.ControlStation[messageIndex];

            if ( ( area != AreaIndex::None ) &&
                 ( station != ControlStationIndex::None ) )
            {
                uint32_t backupIndex = BackupIndex::FindIndex( area, station );

                if ( backupIndex < BackupIndex::MaximumBackupControlSetCount )
                {
                    if ( !_stationLampTestInProgress[backupIndex] )
                    {
                        _stationLampTestInProgress[backupIndex] = true;
                        SendBackupAvailabilityIndication( backupIndex, true );
                    }
                }
            }
        }

        // Detect finished Lamp Tests
        for ( uint_fast8_t backupIndex = 0; backupIndex < BackupIndex::MaximumBackupControlSetCount; ++backupIndex )
        {
            if ( _stationLampTestInProgress[backupIndex] )
            {
                SystemModels::AVX3::BackupControlSet* pbackupControlSet = BackupIndex::GetBackupControlSet( backupIndex );
                SystemModels::AVX3::ControlStation* pcontrolStation = ( pbackupControlSet != nullptr ) ? pbackupControlSet->ParentControlStation()
                                                                                                       : nullptr;
                SystemModels::AVX3::Area* parea = ( pcontrolStation != nullptr ) ? pcontrolStation->ParentArea() : nullptr;

                _DEBUG_ASSERT_INFO_( parea != nullptr, "Lamp test in progress ... but we can't find the station!" );
                if ( parea != nullptr )
                {
                    uint32_t areaIndex = parea->Index();
                    uint32_t controlStationIndex = pcontrolStation->Index();

                    bool found = false;
                    static_assert( LampTestIndication::AreaCapacity == LampTestIndication::ControlStationCapacity,
                                   "Below loop assumes AreaCapacity == ControlStationCapacity" );
                    for ( uint_fast8_t messageIndex = 0; messageIndex < LampTestIndication::AreaCapacity; ++messageIndex )
                    {
                        if ( ( areaIndex == message.Area[messageIndex] ) &&
                            ( controlStationIndex == message.ControlStation[messageIndex] ) )
                        {
                            found = true;
                            break;
                        }
                    }

                    if ( !found )
                    {
                        // The Lamp Test is no longer running
                        _stationLampTestInProgress[backupIndex] = false;
                        SendBackupAvailabilityIndication( backupIndex, true );
                    }
                }
            }
        }
    }

    void BackupAvailabilityManager::HandleBackupAvailabilitySTMSignal( uint8_t index, AVX3::BackupAvailabilitySTM::Signal signal )
    {
        (void)index;
        switch ( signal )
        {
        case AVX3::BackupAvailabilitySTM::Signal::EnteredActive:
        {
            // We shouldn't have done anything that caused an EnteredActive when not Operational
            _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

            // Start requesting backup control of the propulsion-line
            // if any BackupAvailabilitySTM enters Active
            _requestingBackup = true;
            break;
        }
        case AVX3::BackupAvailabilitySTM::Signal::EnteredStandby:
            // Decide whether to stop requesting backup on this Propulsion-Line - only if Operational
            if ( OperatingConditionManager::IsOperational() )
            {
                if ( _requestingBackup )
                {
                    // Only stop requesting backup if ALL BackupAvailabilitySTMs are not active
                    bool allBackupAreNotActive = true;
                    for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
                    {
                        if ( _backupAvailabilitySTM[i].InActive() )
                        {
                            // At least one BackupAvailabilitySTM still wants backup
                            allBackupAreNotActive = false;
                            break;
                        }
                    }
                    if ( allBackupAreNotActive )
                    {
                        _requestingBackup = false;
                    }
                }
            }
            break;
        case AVX3::BackupAvailabilitySTM::Signal::InControlStationDeactivatedBackup:
            for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
            {
                _backupAvailabilitySTM[i].InControlStationDeactivatedBackup();
            }
            break;
        case AVX3::BackupAvailabilitySTM::Signal::AnyStationActivatedBackup:
            for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
            {
                _backupAvailabilitySTM[i].AnyStationActivatedBackup();
            }
            break;
        default:
            // Unhandled signal
            _DEBUG_ASSERT_( false );
            // There is currently no EnteredInactive signal, if this gets added we will re-enter this function if we need to set a fault!
            // Tread with caution.
            break;
        }

    }

    void BackupAvailabilityManager::HandleBackupAvailabilitySTMStateChanged( uint8_t index, AVX3::BackupAvailabilitySTM::State previous,
                                                                                            AVX3::BackupAvailabilitySTM::State current )
    {
        (void) previous;
        (void) current;
        if ( OperatingConditionManager::IsOperational() )
        {
            // Update on STM state changed
            SendBackupAvailabilityIndication(index, true);
        }
    }

    void BackupAvailabilityManager::SendAllBackupAvailabilityIndication( bool changed/*=false*/ )
    {
        // Don't send anything if not Operational and an active leader
        if ( ( !OperatingConditionManager::IsOperational() ) || ( !LeadershipManager::IsLeading( Group::Backup ) ) )
        {
            return;
        }

        // Periodically sends indication messages for all backup control sets
        for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
        {
            SendBackupAvailabilityIndication( i, changed );
        }
    }

    bool BackupAvailabilityManager::BackupControlSetIsMissing( uint8_t index, bool& isInControl )
    {
        SystemModels::AVX3::BackupControlSet* pbackupControlSet = BackupIndex::GetBackupControlSet( index );
        if ( pbackupControlSet == nullptr )
        {
            // No BackupControlSet at this index, this is fine
            isInControl = false;
            return false;
        }
        bool isMissing = false;
        const SystemModels::AVX3::Unit* punit = pbackupControlSet->BoundUnit();
        const SystemModels::AVX3::BackupInputUnit* pbiu = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::BackupInputUnit>( punit );

        isInControl = ( ( pbiu != nullptr ) &&
                        ( pbiu->ControlStation()->IsInControl() ) );
        if ( pbiu != nullptr )
        {
            isMissing = ( pbiu->ConsoleNode().NetworkInfo( 0 )->Present == false ) ||
                        !AVX3Types::Utilities::IsOperational( pbiu->ConsoleNode().OperatingCondition() );
        }
        else
        {
            // No bound BIU for the Backup Control Set
            // Can happen if it hasn't been seen yet so hasn't had a chance to bind.
            isMissing = true;

        }
        return isMissing;
    }

    void BackupAvailabilityManager::SendBackupAvailabilityIndication( uint8_t index, bool changed )
    {
        SystemModels::AVX3::BackupControlSet* pbackupControlSet = BackupIndex::GetBackupControlSet( index );
        SystemModels::AVX3::ControlStation* pcontrolStation = ( pbackupControlSet != nullptr ) ? pbackupControlSet->ParentControlStation() : nullptr;
        SystemModels::AVX3::Area* parea = ( pcontrolStation != nullptr ) ? pcontrolStation->ParentArea() : nullptr;

        if ( parea != nullptr )
        {
            if ( _lampTestsInProgressTimer.IsExpired() )
            {
                _lampTestsInProgressTimer.Stop();
            }

            uint32_t areaIndex = parea->Index();
            uint32_t controlStationIndex = pcontrolStation->Index();
            IlluminationLevel illumination = _nvIlluminationData.AreaLevels[areaIndex];
            bool stationLampTestInProgress = _lampTestsInProgressTimer.IsRunning() && _stationLampTestInProgress[index];

            BackupAvailabilitySTM::State state = _backupAvailabilitySTM[index].GetState();

            bool onOffIsAvailable = ( ( state == BackupAvailabilitySTM::State::Standby ) ||
                                      ( state == BackupAvailabilitySTM::State::ActiveAndStationInControl ) );

            // Assume we can control it in the event of a loss of comms with the PCUmain.
            // This is mainly to keep the BIU panel indication turned off when in Local.
            // The BIU can still become active (just as Stations can still Take Control while in Backup),
            // it will just wait and become in control after Local is exited.
            bool propulsionLineIsBackupControllable = ( _propulsionLineMode == PropulsionLineMode::Backup ) ||
                                                      ( _propulsionLineMode == PropulsionLineMode::Unknown );

            bool inputIsAvailable = propulsionLineIsBackupControllable &&
                                      ( ( state == BackupAvailabilitySTM::State::ActiveAndStationInControl ) ||
                                      ( state == BackupAvailabilitySTM::State::ActiveAndStationNotInControl ) );
            bool steeringInputAvailability = inputIsAvailable && HJTypes::Utilities::RoleHasSteering( Context::JetRole() );
            bool reverseInputAvailability = inputIsAvailable && HJTypes::Utilities::RoleHasReverse( Context::JetRole() );

            // Update the system model then send the message
            pbackupControlSet->SetInputAvailable( inputIsAvailable );

            HamJet::Protocols::AVX3Protocol::BackupAvailabilityIndication indicationMessage( areaIndex,
                                                                                             controlStationIndex,
                                                                                             onOffIsAvailable,
                                                                                             inputIsAvailable,
                                                                                             illumination,
                                                                                             stationLampTestInProgress,
                                                                                             _nvIlluminationData.VesselIndicationIsEnabled,
                                                                                             steeringInputAvailability, reverseInputAvailability );

            if ( _backupAvailabilityIndicationSender[index].Send( &indicationMessage, changed, _backupNetworkReference ) )
            {
                // PENDING: Count success
            }
            else
            {
                // PENDING: Count failure
            }
        }
    }

    void BackupAvailabilityManager::SetLockedOut( bool locked )
    {
        for ( uint32_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
        {
            SystemModels::AVX3::ControlStation* pcontrolStation = BackupIndex::GetBackupControlSet( i )->ParentControlStation();
            if ( _pinControlStation == nullptr || pcontrolStation->IsInControl() || _inControlBackupControlSetCommsLost )
            {
                // We act as though we're in Control if no ControlStation is in Control or
                // the in control backup control set lost comms.
                // In Control, station cannot be locked out.
                _backupAvailabilitySTM[i].Unlocked();
            }
            else
            {
                if ( locked )
                {
                    _backupAvailabilitySTM[i].LockedOut();
                }
                else
                {
                    _backupAvailabilitySTM[i].Unlocked();
                }
            }
        }
    }

}
