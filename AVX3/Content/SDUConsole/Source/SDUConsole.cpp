/// SDUConsole-specific HMI
///

// Includes
#include "SDUConsole.h"
#include "StatusLamp.h"
#include "PWMIndicator.h"
#include "Sounder.h"
#include "Context.h"
#include "SDUConsoleButtonMonitor.h"
#include "SDUConsoleParameters.h"
#include "InputAvailabilityLamp.h"
#include "InputAvailabilityManager.h"
#include "AlarmLamp.h"
#include "SDUConsoleIndicatorMap.h"
#include "IlluminationManager.h"
#include "RemoteIlluminationManager.h"
#include "LampTester.h"
#include "FaultMonitor.h"
#include "SDUmainPowerMonitor.h"
#include "ConsoleModelManager.h"
#include "OperatingConditionManager.h"
#include "SDUmainPowerMonitor.h"
#include "MuxManager.h"
#include "PWMFlusher.h"
#include "ConsoleNotificationManager.h"
#include "Utilities.h"

#include "Generated/NetworkMap.h"
#include "HJNetworkComms/NetworkStack.h"
#include "SDUConsoleFrameFilters.h"

#include "Generated/HWMap.h"

#include "AVX3Calibration/SDUmainCalibration.h"

#include "AVX3Population/SDUmainPopulation.h"

#include "AVX3SystemModel/SystemConstraints.h"

#include "AVX3Types/Types.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJDataUtilities/Enum.h"

#include "HJIdentity/NodeIdentity.h"

using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using HamJet::Characteristics::Identity::NodeIdentity;
using HamJet::Types::AVX3Types::SoftkeyInstance;


namespace AVX3
{
    // Local Data
    // ADC Inputs
    ADCInput SDUConsole::_adcInputs[SDUConsoleInputMap::ADCInputCount];

    // Button Inputs
    HamJet::RTE::Collections::ReferenceVector<Button, SDUConsoleInputMap::ButtonCount> SDUConsole::_buttons;

    // Class Implementation
    SDUConsole::SDUConsole() :
        FollowerNode( AVX3Types::Group::Vessel,
                      SDUConsoleNodeRecord::Version, true )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        SDUmainCalibration::Init();
        SDUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ SDUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        SDUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise Inputs
        SDUConsoleInputMap::Init();

        // Initialise Buttons with the compile-time hard-coded values
        // Any values dependent on BindingData will be modified when the SystemModel is updated
        static HamJet::RTE::Patterns::Function<HJTypes::Discrete> buttonPowerIsOK( SDUmainPowerMonitor::PowerButtonsOK );
        for ( uint8_t i = 0; i < SDUConsoleInputMap::ButtonCount; i++ )
        {
            ADCButtonMapping &map = SDUConsoleInputMap::ButtonMap[i];
            _adcInputs[i] = ADCInput( map.Channel, ( HJTypes::Voltage )SDUmainCalibration::InternalADCVREF,
                                        map.PressedThreshold, map.NotPressedThreshold );
            if ( map.Channel != HWMap::ChannelNone )
            {
                _buttons.Add( *( new InputButton( map.Function, _adcInputs[i], &buttonPowerIsOK ) ) );
            }
        }

        // Initialise the SDUConsoleButtonMonitor.
        // Note that we may change the function of a soft button in _buttons when the SystemModel is updated.
        SDUConsoleButtonMonitor::Init( _buttons );

        // -----------------------------------------------------------------------------
        // Initialise indicators
        SDUConsoleIndicatorMap::Init();

        // Status Lamp Indicators
        StatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED );

        // Sounder Indicators
        static PWMIndicator sounderVolume( HWMap::PWMChannel::PWMBEEP_VOL, true );
        // Sounder is just controlled via BEEP_EN - we turn the Sounder Power Supply On or Off depending on the
        static Sounder sounder( HWMap::OutputPin::OutputBEEP_EN, &sounderVolume );

        // Button Indicators
        static PWMIndicator navUpAvailableIndicator( SDUConsoleIndicatorMap::NavUpAvailableMap().pPWMChannels,
                                                     SDUConsoleIndicatorMap::NavUpAvailableMap().PWMChannelCount,
                                                     SDUConsoleIndicatorMap::NavUpAvailableMap().CalibratedLevelMax,
                                                     SDUConsoleIndicatorMap::NavUpAvailableMap().CalibratedLevelMin );
        static PWMIndicator navSelectAvailableIndicator( SDUConsoleIndicatorMap::NavSelectAvailableMap().pPWMChannels,
                                                         SDUConsoleIndicatorMap::NavSelectAvailableMap().PWMChannelCount,
                                                         SDUConsoleIndicatorMap::NavSelectAvailableMap().CalibratedLevelMax,
                                                         SDUConsoleIndicatorMap::NavSelectAvailableMap().CalibratedLevelMin );
        static PWMIndicator navDownAvailableIndicator( SDUConsoleIndicatorMap::NavDownAvailableMap().pPWMChannels,
                                                       SDUConsoleIndicatorMap::NavDownAvailableMap().PWMChannelCount,
                                                       SDUConsoleIndicatorMap::NavDownAvailableMap().CalibratedLevelMax,
                                                       SDUConsoleIndicatorMap::NavDownAvailableMap().CalibratedLevelMin );

        static PWMIndicator softkey1AvailableIndicator( SDUConsoleIndicatorMap::Softkey1AvailableMap().pPWMChannels,
                                                        SDUConsoleIndicatorMap::Softkey1AvailableMap().PWMChannelCount,
                                                        SDUConsoleIndicatorMap::Softkey1AvailableMap().CalibratedLevelMax,
                                                        SDUConsoleIndicatorMap::Softkey1AvailableMap().CalibratedLevelMin );
        static PWMIndicator softkey2AvailableIndicator( SDUConsoleIndicatorMap::Softkey2AvailableMap().pPWMChannels,
                                                        SDUConsoleIndicatorMap::Softkey2AvailableMap().PWMChannelCount,
                                                        SDUConsoleIndicatorMap::Softkey2AvailableMap().CalibratedLevelMax,
                                                        SDUConsoleIndicatorMap::Softkey2AvailableMap().CalibratedLevelMin );
        static PWMIndicator softkey3AvailableIndicator( SDUConsoleIndicatorMap::Softkey3AvailableMap().pPWMChannels,
                                                        SDUConsoleIndicatorMap::Softkey3AvailableMap().PWMChannelCount,
                                                        SDUConsoleIndicatorMap::Softkey3AvailableMap().CalibratedLevelMax,
                                                        SDUConsoleIndicatorMap::Softkey3AvailableMap().CalibratedLevelMin );
        static PWMIndicator softkey4AvailableIndicator( SDUConsoleIndicatorMap::Softkey4AvailableMap().pPWMChannels,
                                                        SDUConsoleIndicatorMap::Softkey4AvailableMap().PWMChannelCount,
                                                        SDUConsoleIndicatorMap::Softkey4AvailableMap().CalibratedLevelMax,
                                                        SDUConsoleIndicatorMap::Softkey4AvailableMap().CalibratedLevelMin );
        static PWMIndicator softkey5AvailableIndicator( SDUConsoleIndicatorMap::Softkey5AvailableMap().pPWMChannels,
                                                        SDUConsoleIndicatorMap::Softkey5AvailableMap().PWMChannelCount,
                                                        SDUConsoleIndicatorMap::Softkey5AvailableMap().CalibratedLevelMax,
                                                        SDUConsoleIndicatorMap::Softkey5AvailableMap().CalibratedLevelMin );

        AdjustableIndicator* softButtonAvailabilityIndicators[] =
        {
            &softkey1AvailableIndicator,
            &softkey2AvailableIndicator,
            &softkey3AvailableIndicator,
            &softkey4AvailableIndicator,
            &softkey5AvailableIndicator
        };

        InputAvailabilityLamp::Init( navUpAvailableIndicator,
                                     navSelectAvailableIndicator,
                                     navDownAvailableIndicator,
                                     softButtonAvailabilityIndicators );

        static PWMIndicator alarmIndicator( SDUConsoleIndicatorMap::AlarmMap().pPWMChannels,
                                            SDUConsoleIndicatorMap::AlarmMap().PWMChannelCount,
                                            SDUConsoleIndicatorMap::AlarmMap().CalibratedLevelMax,
                                            SDUConsoleIndicatorMap::AlarmMap().CalibratedLevelMin );
        static PWMIndicator ackInputAvailableIndicator( SDUConsoleIndicatorMap::AckInputAvailableMap().pPWMChannels,
                                                        SDUConsoleIndicatorMap::AckInputAvailableMap().PWMChannelCount,
                                                        SDUConsoleIndicatorMap::AckInputAvailableMap().CalibratedLevelMax,
                                                        SDUConsoleIndicatorMap::AckInputAvailableMap().CalibratedLevelMin );

        AlarmLamp::Init( alarmIndicator,
                         ackInputAvailableIndicator );

        IlluminationManager::Init();
        InputAvailabilityManager::Init( _buttons );

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise Notification Manager
        ConsoleNotificationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise MuxManager
        constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults(
        {
            AVX3Types::SDUConsoleFaultFlagID::UnitMaturity,
            AVX3Types::SDUConsoleFaultFlagID::LoadedApplication
        } );

        MuxManager::Init( NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputLED_REQ, HWMap::InputPin::InputLED_CTRL,
                          HWMap::InputPin::InputNone, HWMap::InputPin::InputMICRO_RX, HWMap::OutputPin::OutputMICRO_TX,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>() );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational' OR
        // entering 'Operational With Non-Critical Faults' with no Mux-Critical Faults present

        PWMFlusher::Init( MuxManager::HaveMux );
    }

    void SDUConsole::NetworkStackDependentInit()
    {
        // Special SDUConsole Initialisation:

        // Init Cross Bus filter for bus messages
        NetworkStack::BusBridge( BusBridgeID::System )->SetBridgedFrameFilter( SDUConsoleFrameFilters::SystemBusBridgeFrameFilter );
    }

    bool SDUConsole::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( SDUConsoleNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( SDUConsoleNodeRecord::BindingSection::
                       MaximumPropulsionLineCount <= SystemConstraints::MaximumPropulsionLines,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Soft-keys:
            if ( _nodeRecord.Configuration.Vessel.SDUBackupIsFitted )
            {
                for ( uint32_t i = 0; i < _nodeRecord.Binding.PropulsionLineCount; i++ )
                {
                    const auto& propulsionLine = _nodeRecord.Binding.PropulsionLine[i];
                    if ( IsInRange( propulsionLine.ShaftEngagementSoftkey ) )
                    {
                        // There are 5 Soft-keys, so the Soft-key Instance range is 0 to 4.
                        // The first Soft-key is used for SDU Backup if it is Fitted, automatically shifting all Soft-key Instances over by 1.
                        // However we still have only 5 Soft-keys, so Soft-key Instance 4 becomes unusable as a Shaft Engagement Soft-key.
                        constexpr AVX3Types::SoftkeyInstance maximumSoftkeyInstance = AVX3Types::SoftkeyInstance::Maximum - 1;
                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       propulsionLine.ShaftEngagementSoftkey <= maximumSoftkeyInstance,
                                                       "Unsupported: Shaft Engagement Soft-key on the last Soft-key, when SDU Backup is Fitted" );
                    }
                }
            }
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

            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           !_nodeRecord.Context.LocalEngineeringStationIsFitted,
                                           "Unsupported: Engineering Stations not supported yet" );
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 SDUConsole::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void SDUConsole::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        // This will also pull the 'NewParametersLoaded' which (amongst other things) will Enable/Disable the Sounder
        SDUConsoleParameters::Init();

        if ( NodeRecordExists() )
        {
            if ( Context().LocalOperatingPositionIsFitted )
            {
                LampTester::EnableForStationWide( Context().Local.AreaIndex, Context().LocalOperatingPosition.ControlStationIndex );
            }
            else
            {
                LampTester::EnableForStationWide( Context().Local.AreaIndex, HJTypes::ControlStationIndex::None );
            }
        }
        else
        {
            LampTester::DisableForStationWide();
        }
    }

    SDUConsoleNodeRecord::BindingSection& SDUConsole::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<SDUConsoleNodeRecord, SDUConsoleNodeRecord::BindingSection>();
    }

    SDUConsoleNodeRecord::ConfigurationSection& SDUConsole::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<SDUConsoleNodeRecord, SDUConsoleNodeRecord::ConfigurationSection>();
    }

    SDUConsoleNodeRecord::ContextSection& SDUConsole::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<SDUConsoleNodeRecord, SDUConsoleNodeRecord::ContextSection>();
    }

    SDUConsoleNodeRecord::ParametersSection& SDUConsole::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<SDUConsoleNodeRecord, SDUConsoleNodeRecord::ParametersSection>();
    }

    void SDUConsole::HandleSystemModelUpdated()
    {
        // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
        _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                        ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

        // Set default button function for Soft Buttons before configuring them
        // for Gearbox control of the bound Propulsion Lines, or as hybrid control buttons.
        if ( _buttons.Count() < DisplayController::SoftButtonCount )
        {
            // Buttons are not correctly set up for this...
            _DEBUG_ASSERT_( false );
        }
        else
        {
            // Assumes they're all at the beginning.
            for ( uint_fast8_t i = 0; i < DisplayController::SoftButtonCount; i++ )
            {
                _buttons.Item( i ).SetFunction( Button::Function::DisplaySoftButton );
                // Also clean up the gearbox buttons
                SDUConsoleButtonMonitor::SetBoundButtonFunction( i, Button::Function::NoFunction );
            }

            // There are five Soft-keys, but one may be overridden if required for Back, or used for Adjustments if not required as a Gearbox.
            // This code will work with any number of jets up to 5, as it determines the Soft-key from the node record.
            // If SDUBackupIsFitted, it will only work with up to 4 jets.
            static_assert( DisplayController::SoftButtonCount == SoftkeyInstance::Maximum + 1,
                           "Invalid assumption about SoftkeyInstance::Maximum - could access beyond array bounds below" );
            if ( !NodeRecordExists() )
            {
                return;
            }

            if ( Context().LocalOperatingPositionIsFitted )
            {
                const auto role = Context().LocalOperatingPosition.Role;
                if ( role == AVX3Types::OperatorHMIRole::Primary )
                {
                    // Whether the Vessel is a Hybrid or not, the Primary SDU controls the Gearbox Buttons
                    for ( uint_fast8_t i = 0; i < Binding().PropulsionLineCount; i++ )
                    {
                        const auto& propulsionLineData = Binding().PropulsionLine[i];
                        if ( IsInRange( propulsionLineData.ShaftEngagementSoftkey ) )
                        {
                            // The first button is used for SDUBackup/RemoteBackup if fitted. SDUDisplay::HandleSystemModelUpdated()
                            uint32_t index = propulsionLineData.ShaftEngagementSoftkey + ( ( SDUConsoleParameters::SDUBackupIsFitted() ) ? 1 : 0 );
                            if ( IsInRange( static_cast<AVX3Types::SoftkeyInstance>( index ) ) )
                            {
                                const auto buttonFunction = Button::ToFunction( propulsionLineData.Location );
                                _buttons.Item( index ).SetFunction( buttonFunction );

                                SDUConsoleButtonMonitor::SetBoundButtonFunction( index, buttonFunction );
                            }
                            // else: The Node Record Data is invalid: it has requested a Shaft Engagement Soft-key on the last button,
                            // but SDUBackup is fitted, which if left unchecked would push this Function onto the NavUp button!
                        }
                        // else: No Button configured for this Propulsion-Line, don't Set any ButtonFunction
                    }
                }
                else if ( role == AVX3Types::OperatorHMIRole::PrimaryHybrid )
                {
                    // Hybrid SDU buttons control Hybrid Mode, Gearbox buttons are left to the BIUs (Primary Hybrid)
                    // or the Primary SDU (Secondary Hybrid)
                    // For an automatic hybrid with all modes fitted, all five available soft-keys are assigned to hybrid control.
                    // Must match the order of the equivalent code in SDUDisplay.cpp
                    uint32_t index = 0;
                    if ( SDUConsoleParameters::HybridAutomaticModeIsFitted() )
                    {
                        _buttons.Item( index ).SetFunction( Button::Function::HybridAutomatic );
                        SDUConsoleButtonMonitor::SetBoundButtonFunction( index++, Button::Function::HybridAutomatic );
                    }

                    // Always fitted if Hybrid:
                    _buttons.Item( index ).SetFunction( Button::Function::HybridElectric );
                    SDUConsoleButtonMonitor::SetBoundButtonFunction( index++, Button::Function::HybridElectric );

                    if ( SDUConsoleParameters::HybridGenerationModeIsFitted() )
                    {
                        _buttons.Item( index ).SetFunction( Button::Function::HybridGeneration );
                        SDUConsoleButtonMonitor::SetBoundButtonFunction( index++, Button::Function::HybridGeneration );
                    }

                    // Always fitted if Hybrid:
                    _buttons.Item( index ).SetFunction( Button::Function::HybridDiesel );
                    SDUConsoleButtonMonitor::SetBoundButtonFunction( index++, Button::Function::HybridDiesel );

                    if ( SDUConsoleParameters::HybridBoostModeIsFitted() )
                    {
                        _buttons.Item( index ).SetFunction( Button::Function::HybridBoost );
                        SDUConsoleButtonMonitor::SetBoundButtonFunction( index++, Button::Function::HybridBoost );
                    }
                }
                else
                {
                    // Should never happen, is guarded by a Node Record Content check
                    _DEBUG_ASSERT_( false );
                }

            }
            else if ( Context().LocalEngineeringStationIsFitted )
            {
                // All Buttons are Soft Buttons
            }
            else
            {
                // Do nothing
            }
        }
    }

    void SDUConsole::HandleNewParametersLoaded()
    {
        const bool sounderEnabled = !SDUConsoleParameters::SounderIsDisabled();

        // If the Sounder is DISABLED we turn the Power Supply OFF completely - that means that even a hardware fault (such as a short-circuited
        // switching FET) cannot result in any sound. For military vessels, the stakes are indeed that high...
        HAL::WritePin( HWMap::OutputPin::OutputBEEP_PWR_EN, sounderEnabled, true );
        Sounder::HandleParametersUpdated( sounderEnabled );
    }
}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return ( static_cast<HJTypes::NodeNumber>( bNotA ? 1 : 0 ) );
    }
    return HJTypes::NodeNumber::Invalid;
}
