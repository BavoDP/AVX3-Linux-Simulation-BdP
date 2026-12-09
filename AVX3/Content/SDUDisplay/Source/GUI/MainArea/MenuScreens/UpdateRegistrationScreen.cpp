/// Class to manage the Update Registration Menu Screen in the MainScreen area
///

// Includes
#include "UpdateRegistrationScreen.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Caster.h"
#include "DisplayModelManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;
using HamJet::Models::SystemModels::AVX3::SystemModel;

namespace AVX3
{
    // Local data
    RemoteController* UpdateRegistrationScreen::_pactiveRemoteController = nullptr;
    RegistrationCommander UpdateRegistrationScreen::_registrationCommanders[ SystemConstraints::MaximumRemoteControllers];
    bool UpdateRegistrationScreen::_commandersAreConfigured( false );

    // Constant data

    // Local Functions

    // Class Implementation
    UpdateRegistrationScreen::UpdateRegistrationScreen( ExitHandler* pregistrationOK ) :
        PasscodeScreen( _updateRegistrationPasscodeViewModel ),
        _registrationOK( *pregistrationOK )
    {}

    void UpdateRegistrationScreen::Refresh()
    {
        if ( !_commandersAreConfigured )
        {
            ConfigureRegistrationCommanders();
        }

        AVX3Types::RegistrationStatus registrationStatus = ActiveRegistrationStatus();

        // Registration is up to date or exempt OR
        // active registration status is unknown OR
        // we lost a Remote Controller - ABORT!
        if ( ( registrationStatus == AVX3Types::RegistrationStatus::UpToDate ) ||
             ( registrationStatus == AVX3Types::RegistrationStatus::NotFitted ) ||
             ( registrationStatus == AVX3Types::RegistrationStatus::Unknown ) ||
             !RemoteControllerNodesAreVisible() )
        {
            _registrationOK();
        }
        else if ( RegistrationFailedDelivery() )
        {
            // Sent and failed or timed out so we need to try again
            NotifyFailed();
            CancelRegistrationCommanding();
        }
        else if ( ( HasCommandingController() || HasIdlingController() ) ||
                  ( registrationStatus == AVX3Types::RegistrationStatus::Mismatch ) ||
                  ( registrationStatus == AVX3Types::RegistrationStatus::UpdateRequired ) ||
                  ( registrationStatus == AVX3Types::RegistrationStatus::RegistrationRequired ) )
        {
            // Wait, Either are currently Commanding or still need to enter a new registration code
            // Also wait if mismatched so if a registration failed to update all Remote Controllers we can try again
        }
        else
        {
            // Shouldn't be here
        }

        PasscodeScreen::Refresh();
    }

    void UpdateRegistrationScreen::HandleVesselStatusUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
    {
        // This trigger is only pulled for our leader
        _pactiveRemoteController = &remoteController;
    }

    void UpdateRegistrationScreen::HandleSystemModelUpdated()
    {
        _pactiveRemoteController = nullptr;

        CancelRegistrationCommanding();
        _commandersAreConfigured = false;
    }

    AVX3Types::RegistrationStatus UpdateRegistrationScreen::ActiveRegistrationStatus()
    {
        AVX3Types::RegistrationStatus status = AVX3Types::RegistrationStatus::Unknown;

        if ( _pactiveRemoteController != nullptr )
        {
            status = _pactiveRemoteController->RegistrationStatus().Value( AVX3Types::RegistrationStatus::Unknown );
        }
        else
        {
            // Unsure of Active Remote Controller's registration status.
            // Leave Not-required as a fail-safe.
        }

        return status;
    }

    bool UpdateRegistrationScreen::RegistrationFailedDelivery()
    {
        bool failedDelivery = false;

        for ( auto& commander : _registrationCommanders )
        {
            if ( commander.HasRemoteController() )
            {
                failedDelivery = ( failedDelivery || commander.FailedDelivery() );
            }
        }

        return failedDelivery;
    }

    bool UpdateRegistrationScreen::HasCommandingController()
    {
        bool hasCommandingController = false;

        for ( auto& commander : _registrationCommanders )
        {
            if ( commander.HasRemoteController() )
            {
                hasCommandingController = ( hasCommandingController || commander.IsRunning() );
            }
        }

        return hasCommandingController;
    }

    bool UpdateRegistrationScreen::HasIdlingController()
    {
        bool hasIdlingController = false;

        for ( auto& commander : _registrationCommanders )
        {
            if ( commander.HasRemoteController() )
            {
                hasIdlingController = ( hasIdlingController || commander.IsIdle() );
            }
        }

        return hasIdlingController;
    }

    void UpdateRegistrationScreen::ValidPasscodeEntryAction( uint32_t passcode )
    {
        _registrationFields.Clear();
        _registrationFields.RegistrationCode.SetValue( ( HJTypes::FiveDigitPIN )passcode );

        if ( !HasCommandingController() )
        {
            for ( auto& commander : _registrationCommanders )
            {
                if ( commander.HasRemoteController() )
                {
                    commander.CommandRegistration( _registrationFields );
                }
            }
        }
    }

    bool UpdateRegistrationScreen::RemoteControllerNodesAreVisible()
    {
        bool remoteControllerNodesAreVisible = true;

        for ( auto& commander : _registrationCommanders )
        {
            if ( commander.HasRemoteController() )
            {
                remoteControllerNodesAreVisible = ( remoteControllerNodesAreVisible && commander.AllRemoteControllerNodesAreVisible() );
            }
        }

        return remoteControllerNodesAreVisible;
    }

    void UpdateRegistrationScreen::ConfigureRegistrationCommanders()
    {
        for ( auto& commander : _registrationCommanders )
        {
            commander.SetRemoteController( nullptr );
        }

        SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
        const auto* pfirstRemoteController = systemModel.RemoteControllers().ItemIfExists( 0 );

        if ( pfirstRemoteController != nullptr )
        {
            const auto* punit = pfirstRemoteController->BoundUnit();

            uint32_t expectedRemoteControllerCount = 0;

            if ( const auto* pvcu = Caster::Cast<VesselControlUnit>( punit );
                 pvcu != nullptr )
            {
                // If the unit is a VCU there should always be 'MaximumVCUs' remote controllers
                expectedRemoteControllerCount = SystemConstraints::MaximumVCUs;
            }
            else if ( const auto* pccu = Caster::Cast<CombinedControlUnit>( punit );
                      pccu != nullptr )
            {
                // If the unit is a CCU, there is one remote controller per p-line
                expectedRemoteControllerCount = systemModel.PropulsionLines().Count();
            }
            else
            {
                // No bound unit yet, or unsupported unit
            }

            Debug::Assert( expectedRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers );
            Debug::Assert( expectedRemoteControllerCount <= NUM_ELEMS( _registrationCommanders ) );

            expectedRemoteControllerCount = Min( expectedRemoteControllerCount, NUM_ELEMS( _registrationCommanders ) );

            if ( expectedRemoteControllerCount > 0 )
            {
                // if we managed to figure out how many remote controllers we should be seeing, we can assign them to commanders
                for ( uint_fast8_t i = 0; i < expectedRemoteControllerCount; i++ )
                {
                    _registrationCommanders[i].SetRemoteController( systemModel.RemoteControllers().ItemIfExists( i ) );
                }

                _commandersAreConfigured = true;
            }
        }
    }

    void UpdateRegistrationScreen::CancelRegistrationCommanding()
    {
        for ( auto& commander : _registrationCommanders )
        {
            if ( commander.HasRemoteController() )
            {
                commander.CancelCommanding();
            }
        }
    }
}
