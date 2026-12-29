/// SDUDisplay-specific HMI
///

// Includes
#include "BacklightIndicator.h"
#include "SDUDisplay.h"
#include "DisplayModelManager.h"
#include "DisplaySourceManager.h"
#include "SDUcomPowerMonitor.h"
#include "SDUDisplayAdjustmentsBackup.h"
#include "SDUDisplayParameters.h"
#include "SplashScreenSelector.h"
#include "DisplayButtonManager.h"
#include "DisplayNotificationManager.h"
#include "DisplaySourceManager.h"
#include "DisplayExpiryWatcher.h"
#include "WifiAccessPoint.h"
#include "SupportFunctionsLock.h"
#include "FaultMonitor.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"
#include "GUI/DisplaySystemFaultTrackerConfiguration.h"
#include "GUI/GUIManager.h"
#include "GUI/IndicatorArea/IndicatorAreaManager.h"
#include "GUI/MainArea/MainAreaManager.h"
#include "GUI/NotificationArea/NotificationAreaManager.h"
#include "GUI/SoftkeyArea/SoftkeyAreaManager.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "Button.h"
#include "FaultMonitor.h"
#include "IlluminationManager.h"
#include "Logger.h"
#include "NodeIdentity.h"
#include "RemoteIlluminationManager.h"
#include "SystemFaultTracker.h"
#include "TimeServer.h"
#include "VesselIdentityManager.h"
#include "MeasurementsBackupManager.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJIdentity/NodeIdentity.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Drivers;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Characteristics;
using namespace HamJet::RTE;

namespace
{
    AVX3::DisplayButtonManager::Function ToDisplayButtonFunction( HJTypes::PropulsionLineLocation location )
    {
        // NOTE - although this is very similar to the mapping in Button::ToFunction( location )
        // they use different types ( Button::Function vs DisplayButtonManager::Function ) so can't be shared.
        // We *could* use Button::Function instead here, but then SDUButtonManager would need a lot of checks
        // that only valid entries are used as Button::Function describes all of the system's buttons, not just the SDU's.
        using AVX3::DisplayButtonManager;
        switch ( location )
        {
        case HJTypes::PropulsionLineLocation::PortOuter:
            return DisplayButtonManager::Function::GearboxPortOuter;
        case HJTypes::PropulsionLineLocation::PortInner:
            return DisplayButtonManager::Function::GearboxPortInner;
        case HJTypes::PropulsionLineLocation::Centre:
            return DisplayButtonManager::Function::GearboxCentre;
        case HJTypes::PropulsionLineLocation::StarboardInner:
            return DisplayButtonManager::Function::GearboxStarboardInner;
        case HJTypes::PropulsionLineLocation::StarboardOuter:
            return DisplayButtonManager::Function::GearboxStarboardOuter;
        case HJTypes::PropulsionLineLocation::CentrePort:
        case HJTypes::PropulsionLineLocation::CentreStarboard:
        default:
            // Unknown or not supported location
            _DEBUG_ASSERT_( false );
            return DisplayButtonManager::Function::None;
        }
    }
}

namespace AVX3
{
    // This has to be provided due to a weirdness in how C++11 handles constexpr strings
    // In C++17 we could just declare it in-line, but for now we have to 'define' it here,
    // even though it already has a value in the .h
    constexpr char SDUDisplay::SDUWifiBackdoorKey[];
    Timing::ExpiryTimer SDUDisplay::_checkForProgrammingTimer;

    // Class Implementation
    SDUDisplay::SDUDisplay() :
        FollowerNode( AVX3Types::Group::Vessel,
                      SDUDisplayNodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        SDUcomPowerMonitor::Init();

        // Initialise Adjustments
        SDUDisplayAdjustmentsBackup::Init();

        // We don't want to set the level of the back-light on startup as it will
        // have already started up with the correct level from the last run.
        IlluminationManager::AddIndicator( _backlight, false );
        IlluminationManager::Init();

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise the logger
        Logger::Init( HAL::PipePort( HWMap::PipePort::EventLog ) );

        // -----------------------------------------------------------------------------
        // Initialise the ButtonManager.
        DisplayButtonManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise Notifications
        DisplayNotificationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise Time Server
        static const HamJet::RTE::Patterns::Function<bool> isOperational( &OperatingConditionManager::IsOperational );
        TimeServer::Init( isOperational );

        // -----------------------------------------------------------------------------
        // Initialise GUI Elements. Must Init Fault Tracker and GUIManager first.
        // LatchFaults = ON
        SystemFaultTracker::Init( DisplaySystemFaultTrackerConfiguration::FaultyNodeHeap() );

        GUIManager::Init();

        HamJet::Drivers::PipeDriver* pguiPipeDriver = HAL::PipePort( HamJet::Drivers::HWMap::PipePort::GUI );
        if ( pguiPipeDriver != nullptr )
        {
            BaseGUIAttribute::Init( *pguiPipeDriver );
        }
        SplashScreenSelector::Init();
        MainAreaManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise WifiAccessPoint.
        WifiAccessPoint::Init( Identity::NodeIdentity::UnitGUID(), NodeIdentity::UnitType() );
        WifiAccessPoint::Configure();
    }

    void SDUDisplay::NetworkStackDependentInit()
    {
        // Enable Node Tracker optimisation for this Node
        static AddressBook addressBook( NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ),
                                        NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
        NodeTracker::EnableAddressBookOptimisation( addressBook );
    }

    bool SDUDisplay::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( SDUDisplayNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( SDUDisplayNodeRecord::BindingSection::
                       MaximumPropulsionLineCount <= SystemConstraints::MaximumPropulsionLines,
                       "Node record constraints exceed System Constraints" );

        static_assert( SDUDisplayNodeRecord::BindingSection::
                       MaximumAreaCount <= SystemConstraints::MaximumAreas,
                       "Node record constraints exceed System Constraints" );

        static_assert( SDUDisplayNodeRecord::BindingSection::
                       MaximumControlStationCount <= SystemConstraints::MaximumControlStations,
                       "Node record constraints exceed System Constraints" );

        static_assert( SDUDisplayNodeRecord::BindingSection::
                       MaximumOperatingPositionCount <= SystemConstraints::MaximumOperatingPositions,
                       "Node record constraints exceed System Constraints" );

        static_assert( SDUDisplayNodeRecord::BindingSection::
                       MaximumStandardControlSetCount <= SystemConstraints::MaximumStandardControlSets,
                       "Node record constraints exceed System Constraints" );

        static_assert( SDUDisplayNodeRecord::BindingSection::
                       MaximumThreeAxisControlSetCount <= SystemConstraints::MaximumThreeAxisControlSets,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorNo::ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Binding
            PerformNodeRecordContentCheck( nodeRecordIsValid, RemoteModelIsValid( _nodeRecord.Binding ),
                                           "Unsupported: Remote Model" );

            // Validate Configuration
            // PENDING: The "WithBatteryFeedback" Screen only supports 2 or 4 jets (no centre bars), which is the reason for this check.
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( ( _nodeRecord.Configuration.Vessel.PropulsionType ==
                                               HJTypes::VesselPropulsionType::InternalCombustion ) ||
                                             _nodeRecord.Binding.PropulsionLineCount == 2 ||
                                             _nodeRecord.Binding.PropulsionLineCount == 4 ),
                                           "Unsupported: Non-Internal Combustion Vessel with a Jet Configuration that is not Twin or Quad" );

            // Validate Context
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( ( _nodeRecord.Context.LocalOperatingPositionIsFitted !=
                                               _nodeRecord.Context.LocalEngineeringStationIsFitted ) &&
                                             ( _nodeRecord.Context.LocalOperatingPositionIsFitted ||
                                               _nodeRecord.Context.LocalEngineeringStationIsFitted ) ),
                                           "Nonsense: SDU must either be at an Operating Position or an Engineering Station" );

            if ( _nodeRecord.Context.LocalOperatingPositionIsFitted )
            {
                const auto role = _nodeRecord.Context.LocalOperatingPosition.Role;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               ( ( role == AVX3Types::OperatorHMIRole::Primary ) ||
                                                 ( role == AVX3Types::OperatorHMIRole::PrimaryHybrid ) ),
                                               "Unsupported: Operator HMI Role" );

                if ( role == AVX3Types::OperatorHMIRole::PrimaryHybrid )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   Utilities::VesselPowerModeControlIsFitted( _nodeRecord.Configuration.Vessel.PropulsionType ),
                                                   "Nonsense: Hybrid Operator HMI Role on non-Hybrid vessel" );
                }
            }

            if ( _nodeRecord.Configuration.Vessel.SDUBackupIsFitted )
            {
                for ( uint32_t i = 0; i < _nodeRecord.Binding.PropulsionLineCount; i++ )
                {
                    const auto& propulsionController = _nodeRecord.Binding.PropulsionLine[i].PropulsionController;
                    if ( IsInRange( propulsionController.ShaftEngagementSoftkey ) )
                    {
                        // There are 5 Softkeys, so the Softkey Instance range is 0 to 4.
                        // The first Softkey is used for SDU Backup if it is Fitted, automatically shifting all Softkey Instances over by 1.
                        // However we still have only 5 Softkeys, so Softkey Instance 4 becomes unusable as a Shaft Engagement Softkey.
                        constexpr AVX3Types::SoftkeyInstance maximumSoftkeyInstance = AVX3Types::SoftkeyInstance::Maximum - 1;
                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       propulsionController.ShaftEngagementSoftkey <= maximumSoftkeyInstance,
                                                       "Unsupported: Shaft Engagement Softkey on the last Softkey, when SDU Backup is Fitted" );
                    }
                }
            }

            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           !_nodeRecord.Context.LocalEngineeringStationIsFitted,
                                           "Unsupported: Engineering Stations not yet supported" );
        }

        return nodeRecordIsValid;

    }

    HJTypes::Key32 SDUDisplay::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void SDUDisplay::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        SDUDisplayParameters::Init();

        // -----------------------------------------------------------------------------
        // Load Adjustments
        SDUDisplayAdjustmentsBackup::Load();

        if ( NodeRecordExists() )
        {
            TimeServer::SetOrder( Context().TimeServer.SourceOrder );

            const auto& binding = Binding();
            // PENDING - (NE) - Ideally we'd use ElectricalSystemLookup for this, but that doesn't get initialised
            //           until after the system model is built, which hasn't happened yet.
            //           MainAreaManager::Configure could determine everything it needs from the model
            //           directly, so it might be better for it to handle SystemModelUpdated directly rather than being poked here
            //           We'd still need to make sure it gets cleared out if there is no valid node record though.
            bool shoreChargingIsFitted = std::any_of( binding.ElectricalSystemInterface, binding.ElectricalSystemInterface + binding.ElectricalSystemInterfaceCount,
                                                      [] ( const auto& esInterface ) {
                                                          return esInterface.ElectricalSystem.Configuration.ShoreChargingIsFitted;
                                                      } );

            MainAreaManager::Configure( binding.PropulsionLineCount, binding.ThreeAxisControlSetCount, shoreChargingIsFitted );

            // PENDING CAP: Potentially temporary. We'll have another look at this soon.
            // Enable if we are the local time master in a single remote controller system
            MeasurementsBackupManager::Enable( ( binding.RemoteControllerCount == 1 ) &&
                                               ( Context().TimeServer.SourceOrder == HJTypes::TimeSourceOrder::HighestLocal ) );

            // PENDING:-NVIS: SDUBackup may one day be present in non-AVXexpress vessel - so using SDUBackupIsFitted is a bit fragile.
            // For now, we have nothing else - so assume that when SDUBackup is fitted, this is an AVXexpress vessel...
            //
            // PENDING:-EHX: EHX is the combination of AVX with Hybrid/Electric Interface (the feature), and a full integration project.
            // We have AVX with Hybrid/Electric Interface without it being "EHX": the customer does the integration themselves.
            // This means the seemingly obvious way of checking the Vessel Propulsion Type actually won't work.
            // For now, the only EHX exclusive feature we know about here in the SDU is Electrical System Start/Stop, so we'll use that as a heuristic.
            //
            // We could resolve both of these PENDINGs and allow for future extension by exposing the Splash Screen selection in the Node Record directly.
            SplashScreenSelector::SelectScreen( Configuration().Vessel.SDUBackupIsFitted, Configuration().ElectricalSystem.StopIsFitted );
        }
        else
        {
            TimeServer::SetOrder( HJTypes::TimeSourceOrder::None );

            MainAreaManager::Configure( 0, 0, false );

            MeasurementsBackupManager::Enable( false );

            SplashScreenSelector::SelectScreen( false, false );
        }
    }


    SDUDisplayNodeRecord::BindingSection& SDUDisplay::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<SDUDisplayNodeRecord, SDUDisplayNodeRecord::BindingSection>();
    }

    SDUDisplayNodeRecord::ConfigurationSection& SDUDisplay::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<SDUDisplayNodeRecord, SDUDisplayNodeRecord::ConfigurationSection>();
    }

    SDUDisplayNodeRecord::ContextSection& SDUDisplay::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<SDUDisplayNodeRecord, SDUDisplayNodeRecord::ContextSection>();
    }

    SDUDisplayNodeRecord::ParametersSection& SDUDisplay::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<SDUDisplayNodeRecord, SDUDisplayNodeRecord::ParametersSection>();
    }

    void SDUDisplay::HandleSystemModelUpdated()
    {
        // Clear/Release gearbox binding authority
        for ( int32_t i = (int32_t)DisplayButtonManager::Button::SoftButton0;
            i < (int32_t)DisplayButtonManager::Button::SoftButtonCount; i++ )
        {
            DisplayButtonManager::ReleaseAuthority( ( DisplayButtonManager::Button )i, DisplayButtonManager::Authority::Binding );
        }

        if ( !NodeRecordExists() )
        {
            return;
        }

        // There are five softkeys, but one may be overridden if required for Back, or used for Adjustments if not required as a Gearbox.
        // This code will work with any number of jets up to 5, as it determines the softkey from the node record.
        // If SDUBackupIsFitted, it will only work with up to 4 jets.
        static_assert( DisplayController::SoftButtonCount == AVX3Types::SoftkeyInstance::Maximum + 1,
                       "Invalid assumption about SoftkeyInstance::Maximum - could access beyond array bounds below" );

        if ( Context().LocalOperatingPositionIsFitted )
        {
            const auto role = Context().LocalOperatingPosition.Role;
            if ( role == AVX3Types::OperatorHMIRole::Primary )
            {
                for ( uint_fast8_t i = 0; i < Binding().PropulsionLineCount; i++ )
                {
                    const auto& propulsionControllerData = Binding().PropulsionLine[i].PropulsionController;

                    if ( IsInRange( propulsionControllerData.ShaftEngagementSoftkey ) )
                    {
                        // The first button is used for SDUBackup/RemoteBackup if fitted. Should match with SDUConsole::HandleSystemModelUpdated()
                        uint32_t index = propulsionControllerData.ShaftEngagementSoftkey + ( ( SDUDisplayParameters::SDUBackupIsFitted() ) ? 1 : 0 );
                        if ( IsInRange( static_cast<AVX3Types::SoftkeyInstance>( index ) ) )
                        {
                            const auto button = static_cast<DisplayButtonManager::Button>( index );
                            const auto function = ToDisplayButtonFunction( propulsionControllerData.Location );
                            DisplayButtonManager::SetButtonFunction( button, function, DisplayButtonManager::Authority::Binding );
                        }
                        // else: The Node Record Data is invalid: it has requested a Shaft Engagement Softkey on the last button,
                        // but SDUBackup is fitted, which if left unchecked would push this Function onto the NavUp button!
                    }
                    // else: No Button configured for this Propulsion-Line, don't Set any ButtonFunction
                }
            }
            else if ( role == AVX3Types::OperatorHMIRole::PrimaryHybrid )
            {
                // Hybrid SDU buttons control Hybrid Mode, Gearbox buttons are left to the BIUs (Primary Hybrid)
                // or the Primary SDU (Secondary Hybrid)
                // For an automatic hybrid with all modes fitted, all five available softkeys are assigned to hybrid control.
                // Must match the order of the equivalent code in SDUConsole.cpp
                uint32_t index = 0;
                if ( SDUDisplayParameters::HybridAutomaticModeIsFitted() )
                {
                    DisplayButtonManager::SetButtonFunction( static_cast<AVX3::DisplayButtonManager::Button>( index++ ),
                                                             DisplayButtonManager::Function::HybridAutomatic, DisplayButtonManager::Authority::Binding );
                }

                // Always fitted if Hybrid:
                DisplayButtonManager::SetButtonFunction( static_cast<AVX3::DisplayButtonManager::Button>( index++ ),
                                                         DisplayButtonManager::Function::HybridElectric, DisplayButtonManager::Authority::Binding );

                if ( SDUDisplayParameters::HybridGenerationModeIsFitted() )
                {
                    DisplayButtonManager::SetButtonFunction( static_cast<AVX3::DisplayButtonManager::Button>( index++ ),
                                                             DisplayButtonManager::Function::HybridGeneration, DisplayButtonManager::Authority::Binding );
                }

                // Always fitted if Hybrid:
                DisplayButtonManager::SetButtonFunction( static_cast<AVX3::DisplayButtonManager::Button>( index++ ),
                                                         DisplayButtonManager::Function::HybridDiesel, DisplayButtonManager::Authority::Binding );

                if ( SDUDisplayParameters::HybridBoostModeIsFitted() )
                {
                    DisplayButtonManager::SetButtonFunction( static_cast<AVX3::DisplayButtonManager::Button>( index++ ),
                                                             DisplayButtonManager::Function::HybridBoost, DisplayButtonManager::Authority::Binding );
                }
            }
            else
            {
                // Should never happen, is guarded by a Node Record Content check
                _DEBUG_ASSERT_( false );
            }
        }
        else
        {
            // Do nothing
        }

        if ( Binding().AssociatedAlarmAckOrSilenceHMIIsFitted )
        {
            // We have an associated Alarm Ack Or Silence input
            // We handle this as another button, which can also fire AlarmAcknowledge events
            DisplayButtonManager::SetButtonFunction( DisplayButtonManager::Button::AssociatedAlarmButton,
                                                     DisplayButtonManager::Function::AlarmAcknowledge, DisplayButtonManager::Authority::Binding );
        }
    }

    void SDUDisplay::HandleBootMessage( HamJet::Protocols::HJProtocol::BootMessage& message,
                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        bool enableWifi = false;
        bool useRandomKey = true;
        bool showSupportScreen = false;

        // Note that Linux SDUDisplay uses a different ResetUnlockKey than the rest of the system, but
        // this is still handled in the CommonCommandHandler.
        // This EXTRA Handler is for enabling WiFi when either the special unlock key is received or when the
        // system is being externally programmed.
        // If the special unlock key is received the WiFi is enabled with a fixed passkey (the lower 4 digits
        // of the unit GUID mashed with the private algorithm) otherwise it uses the randomly generated passkey.
        if ( message.MessageID == HJTypes::BootMessageID::CommandResetProcessor )
        {
            // Determine if the Reset Command is a:
            //    - WiFi request, or
            //    - reboot for reprogramming request
            if ( ( message.Data.Count() == sizeof(SDUWifiBackdoorKey) - 1 ) &&
                 ( strncmp( (const char *)message.Data.Data(), SDUWifiBackdoorKey, sizeof( SDUWifiBackdoorKey ) - 1 ) == 0 ) )
            {
                if ( AllowWifiBackdoor )
                {
                    useRandomKey = false;
                    enableWifi = true;
                }
            }
            else if ( ( ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonFunctional ) ||
                        ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating ) ) &&
                      ( SupportOperationsController::Operation() == AVX3Types::SupportOperation::None ) )
            {
                // We have heard an external reset command while not operational, this may be used to prepare the system for programming
                // and therefore we should start watching for programming boot messages
                _checkForProgrammingTimer.Start( _CheckForProgrammingTime );
                DisplayExpiryWatcher::RebootingForProgramming( true );
            }
        }


        if ( _checkForProgrammingTimer.IsRunning() ||
             ( ( ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonFunctional ) ||
                 ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating ) ) &&
               ( SupportOperationsController::Operation() == AVX3Types::SupportOperation::None ) ) )
        {
            // Boot messages related to programming
            static const HJTypes::BootMessageID programmingMessages[] = { HJTypes::BootMessageID::CommandStartWrite, HJTypes::BootMessageID::ResponseStarted,
                                                                          HJTypes::BootMessageID::CommandWrite, HJTypes::BootMessageID::CommandGetCRC, HJTypes::BootMessageID::ResponseCRC,
                                                                          HJTypes::BootMessageID::CommandGo, HJTypes::BootMessageID::ResponseDone };
            bool bootMessageForProgramming = false;
            for ( const auto programmingMessage : programmingMessages )
            {
                if ( message.MessageID == programmingMessage )
                {
                    bootMessageForProgramming = true;
                    break;
                }
            }
            if ( bootMessageForProgramming )
            {
                // Still seeing programming messages, keep resetting the timer
                _checkForProgrammingTimer.Start( _CheckForProgrammingTime );
                DisplayExpiryWatcher::RebootingForProgramming( true );
                enableWifi = true;
                showSupportScreen = true;
            }
        }

        if ( enableWifi )
        {
            // Enable WiFi with a fixed passkey
            if ( WifiAccessPoint::DemandingEnabled() )
            {
                // A user is already turning on/has turned on WiFi. Don't reconfigure it.
            }
            else
            {
                if ( !useRandomKey )
                {
                    // Create a fixed passkey from the lowest 5 digits of the GUID
                    char passkey[6];
                    uint32_t guid = static_cast<uint32_t>( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID() );
                    HamJet::RTE::Utilities::StringHelper::Format( passkey, 6, "%05u", guid % 100000 );
                    WifiAccessPoint::Configure( nullptr, passkey );
                }

                // We need to unlock the WiFi to start it: this is a bit of a kludge but it's
                // better to have the kludge here than in the WifiAccessPoint code.
                SupportFunctionsLock::Unlock( HJTypes::FourDigitPIN::NotFitted );
                WifiAccessPoint::Start();
                // Starting the Lock timer won't really do much for security:
                // someone turning on WiFi through this mechanism doesn't need the PIN anyway
                // However if it gets left running afterwards we might as well keep the behaviour the same to avoid confusion.
                SupportFunctionsLock::StartLockTimer();
            }

            if ( showSupportScreen )
            {
                MainAreaManager::SetExternalProgrammingIsInProgress( true );
            }
        }

    }

    void SDUDisplay::HandleAreaIlluminationUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries).
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }

        // The fallback value is irrelevant here - we've filtered out everything except Updates; and a boolean
        // Source CANNOT be Out-Of-Range or invalid.
        bool vesselIndicationIsEnabled = remoteController.VesselIndicationIsEnabled().Value( true );

        // If Indication is DISABLED - that means we *DO* want NVIS colours
        SplashScreenSelector::SelectColours( !vesselIndicationIsEnabled );
    }

    void SDUDisplay::Tick()
    {
        if ( _checkForProgrammingTimer.IsExpired() )
        {
            _checkForProgrammingTimer.Stop();
            DisplayExpiryWatcher::RebootingForProgramming( false );
            WifiAccessPoint::Stop();
            MainAreaManager::SetExternalProgrammingIsInProgress( false );
        }
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // SDUDisplay is always node 2!
    return static_cast<HamJet::Types::HJTypes::NodeNumber>( 2 );
}
