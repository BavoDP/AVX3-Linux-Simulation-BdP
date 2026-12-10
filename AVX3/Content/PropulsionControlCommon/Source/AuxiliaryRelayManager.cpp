/// AuxiliaryRelayManager
///

// Includes
#include "AuxiliaryRelayManager.h"
#include "PropulsionControlParameters.h"
#include "GearboxManager.h"
#include "EngineStateManager.h"
#include "FeedbackManager.h"

#include "Context.h"
#include "DIO.h"
#include "ErrorCategorisation.h"
#include "NotificationDataUtilities.h"
#include "OperatingConditionManager.h"
#include "PropulsionOutputController.h"
#include "SystemModelManager.h"
#include "ThrottleManager.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Drivers;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;


// Defines & Macros

namespace AVX3
{
    // Types

    // External Functions & Data

    // Global data

    // Local data
    bool AuxiliaryRelayManager::_standardControlSetIsInControl = false;

    // Constant data

    // Local Functions

    template<uint32_t size>
    bool CheckForSystemErrors( const RemoteErrorID( &remoteErrors )[size] )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            return false;
        }

        bool isActive = false;

        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& remoteControllers = systemModel.RemoteControllers();

        for ( uint_fast8_t i = 0; ( i < remoteControllers.Count() ) && !isActive; i++ )
        {
            RemoteController& remoteController = remoteControllers.Item( i );
            if ( remoteController.RemoteErrorController() != nullptr )
            {
                const Collections::List<ErrorListItem>& list = remoteController.RemoteErrorController()->RemoteErrorList().Value();
                // PENDING - This should use ErrorList::CheckForErrors instead of re-implementing the same logic here.
                for ( uint_fast8_t j = 0; ( j < list.Count() ) && !isActive; j++ )
                {
                    const ErrorListItem* perror = list.Item( j );
                    if ( perror != nullptr )
                    {
                        const RemoteErrorID activeErrorID = static_cast<RemoteErrorID>( perror->ID );
                        for ( auto error : remoteErrors )
                        {
                            if ( activeErrorID == error )
                            {
                                isActive = true;
                                break;
                            }
                        }
                    }
                }
            }
        }
        return isActive;
    }


    /// Generic 'Check for Errors' function that cycles through the System Model until it finds
    /// THIS Propulsion-Line, and then checks for specified Propulsion-Line Errors.
    /// Returns true if it detects an Error present.
    bool CheckForErrors( HamJet::RTE::Collections::Span<const HamJet::Types::AVX3Types::PropulsionLineErrorID*> plineErrors )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            return false;
        }

        const SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        const auto* pmyPropulsionLine = systemModel.FindPropulsionLine( Context::PropulsionLineLocation() );

        return ( pmyPropulsionLine != nullptr ) ?
            NotificationDataUtilities::CheckForPropulsionLineErrors( *pmyPropulsionLine, plineErrors ) :
            false;
    }


    // Class Implementation

    void AuxiliaryRelayManager::HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // When this Source goes Non-Functional due to a loss of Remote Demand Controller this will also cause the
        // Propulsion-Line Mode to go to Throttle Shutdown (after a delay). So either way the Trim Tabs will be parked.
        const auto context = remoteController.InControlSetContext().Latched();
        _standardControlSetIsInControl = ( ( context.has_value() ) &&
                                           ( context.value().Type() ==
                                             HamJet::Types::HJTypes::ControlSetType::Standard ) );
    }

    void AuxiliaryRelayManager::Tick()
    {
        auto alwaysOn = []() -> bool
        {
            // This is for Always Active. This is expected to be always ON regardless of PCU/CCU state.
            return true;
        };

        auto inIdleThrottle = []() -> bool
        {
            return IsInRange( ThrottleManager::ThrottleOutput() ) ?
                ThrottleManager::ThrottleOutput() < PropulsionControlParameters::ThrottleOutputIdleSwitchThreshold() :
                false;
        };

        auto inHighThrottle = []() -> bool
        {
            return IsInRange( ThrottleManager::ThrottleOutput() ) ?
                ThrottleManager::ThrottleOutput() > PropulsionControlParameters::ThrottleOutputHighSwitchThreshold() :
                false;
        };

        auto inLocalControl = []() -> bool
        {
            return PropulsionOutputController::Mode() == PropulsionLineMode::Local;
        };

        auto inBackupControl = []() -> bool
        {
            return PropulsionOutputController::Mode() == PropulsionLineMode::Backup;
        };

        auto parkTrimTab = []() -> bool
        {
            // Trim Tabs are only required when the vessel is planing, which is only usually done
            // when driving "normally". When not required, we set this pin as active to signal that the
            // tabs should be parked. This is both for convenience (automatically retracting when docking or
            // parking the vessel) as well as avoiding a hard reverse thrust damaging the trim tabs.
            // If anyone asks, we have identical criteria to MECS:
            // Trim Tab Enable =>
            // if ( ( fbkGear == GB_DRIVE )
            //      && ( sysMode == SYS_MODE_OPERATING )
            //      && ( reverseFbk > 0xf0 ) && ( reverseFbk < 0xff )
            //      && ( dockingIsActive() == FALSE ) )

            // MECS has no "GB_NOT_FITTED" so a NotFitted Gearbox is treated as GB_DRIVE. This is dependent on the exact Powertrain
            // configuration, so defer to the Powertrain Output Controller.
            bool jetShaftIsGeneratingThrust = PowertrainOutput::Controller().ExpectForwardJetShaftRotation();

            // MECS SYS_MODE_OPERATING includes both not in Setup and also not in Backup/Local etc.
            // This also protects us from the case where we have lost Jet Reverse Feedback, where it will still be
            // possible to thrust in reverse using Open Loop Backup or Local.
            // By design the PropulsionLineMode goes to Throttle Shutdown when not Operational, so we can just check that.
            bool isInRemote = ( PropulsionOutputController::Mode() == PropulsionLineMode::Remote );

            // MECS dockingIsActive() refers to the three axis controller, so !dockingIsActive() === inStandardControl
            bool inStandardControl = _standardControlSetIsInControl;

            // MECS Feedback between 0xf0 and 0xff means "out of stream".
            // In the case where it cannot be calculated, assume the worst (that we are In Stream)
            bool reverseIsOutOfStream = !FeedbackManager::ReverseIsInStream( true );

            bool trimTabEnable = ( jetShaftIsGeneratingThrust &&
                                   isInRemote &&
                                   reverseIsOutOfStream &&
                                   inStandardControl );

            // Note this logical inversion is the same as !A || !B ||... for the above conditions
            // Park the Trim Tabs when we are not driving "normally" for ANY of the above criteria.
            return !trimTabEnable;
        };

        auto runLubePump = []() -> bool
        {
            return PowertrainOutput::Controller().ExpectJetShaftRotation();
        };

        // We expect and are OK with any or all of these failing due to not being routed.
        // Note that this is a potential performance regression, as these functions would previously only be called if the RelayFunction was Fitted
        // (which means the worst case was just 4). Now they will all be called in one big sequence, right here. If this becomes a bottleneck,
        // DIO could have a form of this function that takes function pointers, which would defer the call until just before passing to HAL.
        (void)DIO::WriteMultipleOutputsDeferred(
            {
                { OutputFunction::AlwaysActive, alwaysOn() },
                { OutputFunction::IdleSwitch, inIdleThrottle() },
                { OutputFunction::HighThrottleSwitch, inHighThrottle() },
                { OutputFunction::PropulsionLineInLocalControl, inLocalControl() },
                { OutputFunction::TrimTabPark, parkTrimTab() },
                { OutputFunction::RunLubricationPump, runLubePump() },
                { OutputFunction::PropulsionLineFault, AuxiliaryRelayManager::PropulsionLineFaultIsPresent() },
                { OutputFunction::JetFault, AuxiliaryRelayManager::JetFaultIsPresent() },
                { OutputFunction::SystemFault, AuxiliaryRelayManager::SystemFaultIsPresent() },
                { OutputFunction::EngineIgnition, EngineStateManager::EngineIgnitionRelayIsActive() },
                { OutputFunction::EngineStart, EngineStateManager::EngineStartRelayIsActive() },
                { OutputFunction::PropulsionLineInBackupControl, inBackupControl() },
                { OutputFunction::PropulsionLineInBackupOrLocalControl, ( inBackupControl() || inLocalControl() ) },
                { OutputFunction::EngineRunning, EngineStateManager::EngineIsRunning() }
            } );
    }

    bool AuxiliaryRelayManager::PropulsionLineFaultIsPresent()
    {
        return CheckForErrors( ErrorCategorisation::PropulsionLineFaultErrors );
    }

    bool AuxiliaryRelayManager::JetFaultIsPresent()
    {
        return CheckForErrors( ErrorCategorisation::JetFaultErrors );
    }

    bool AuxiliaryRelayManager::SystemFaultIsPresent()
    {
        // PENDING: TODO!!! (ALM) Discuss/Review with AdamL the Errors raised for System Fault.
        return CheckForSystemErrors( ErrorCategorisation::SystemFaultErrors );
    }
}
