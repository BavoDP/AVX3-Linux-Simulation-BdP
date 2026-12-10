/// MBUConsole-specific HMI
///

// Includes
#include "MBUConsole.h"
#include "StatusLamp.h"
#include "ControlLamp.h"
#include "PWMIndicator.h"
#include "MBUConsoleIndicatorMap.h"
#include "IlluminationManager.h"
#include "RemoteIlluminationManager.h"
#include "LampTester.h"
#include "AxisMonitor.h"
#include "MuxManager.h"
#include "FaultMonitor.h"
#include "MBUmainPowerMonitor.h"
#include "MouseBoatLamp.h"
#include "AdvancedControlsLamp.h"
#include "NotificationLamp.h"
#include "MBUConsoleButtonMonitor.h"
#include "PWMFlusher.h"
#include "MBUConsoleParameters.h"

#include "Generated/HWMap.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/MBUmainPopulation.h"
#include "AVX3Calibration/MBUmainCalibration.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet;
using namespace HamJet::Drivers;
using namespace HamJet::RTE;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;

using HamJet::RTE::Collections::FixedSizeArray;
using HamJet::Characteristics::Identity::NodeIdentity;


namespace AVX3
{
    // Local data

    // Hardware Inputs
    ADCInput MBUConsole::_adcInputs[MBUConsoleInputMap::ADCInputCount];
    GPIOInput MBUConsole::_gpioInputs[MBUConsoleInputMap::GPIOInputCount];

    // Button Inputs
    InputButton MBUConsole::_takeControlButton;
    HamJet::RTE::Collections::ReferenceVector<Button,
        (uint32_t)MBUConsoleInputMap::ADCButtonCount + (uint32_t)MBUConsoleInputMap::GPIOButtonCount - 1> MBUConsole::_otherButtons;


    // Class Implementation

    MBUConsole::MBUConsole() :
        FollowerNode( AVX3Types::Group::Vessel,
                      MBUConsoleNodeRecord::Version, true )
    {
        // Minimum amount the integrated field value must change to count as moved.
        constexpr auto _MovedLimit = Convert::ConstantTo<FieldValue>( 270 );

        // The number of samples for filtering ADC readings
        const uint16_t _FilterSampleCount = 8;

        // Nominal supply voltage in mV
        const int32_t _NominalSupplyVoltage = 5000;

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        MBUmainCalibration::Init();
        MBUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ MBUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        MBUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        MBUConsoleIndicatorMap::Init();

        // Status Lamp Indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        // Control Lamp Indicators
        static PWMIndicator inControlIndicator
        {
            MBUConsoleIndicatorMap::InControlMap().pPWMChannels,
            MBUConsoleIndicatorMap::InControlMap().PWMChannelCount,
            MBUConsoleIndicatorMap::InControlMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::InControlMap().CalibratedLevelMin
        };
        static PWMIndicator lockedIndicator
        {
            MBUConsoleIndicatorMap::LockedMap().pPWMChannels,
            MBUConsoleIndicatorMap::LockedMap().PWMChannelCount,
            MBUConsoleIndicatorMap::LockedMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::LockedMap().CalibratedLevelMin
        };
        static PWMIndicator takeControlAvailableIndicator
        {
            MBUConsoleIndicatorMap::TakeControlAvailableMap().pPWMChannels,
            MBUConsoleIndicatorMap::TakeControlAvailableMap().PWMChannelCount,
            MBUConsoleIndicatorMap::TakeControlAvailableMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::TakeControlAvailableMap().CalibratedLevelMin
        };

        ControlLamp::Init( inControlIndicator,
                           lockedIndicator,
                           takeControlAvailableIndicator );
        IlluminationManager::AddIndicators( FixedSizeArray<AdjustableIndicator*, 3>
                                            { &inControlIndicator, &lockedIndicator, &takeControlAvailableIndicator } );

        // Mouse Boat Lamp Indicators
        static PWMIndicator gainDecrementAvailableIndicator
        {
            MBUConsoleIndicatorMap::GainMinusAvailableMap().pPWMChannels,
            MBUConsoleIndicatorMap::GainMinusAvailableMap().PWMChannelCount,
            MBUConsoleIndicatorMap::GainMinusAvailableMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::GainMinusAvailableMap().CalibratedLevelMin
        };
        static PWMIndicator gainIncrementAvailableIndicator
        {
            MBUConsoleIndicatorMap::GainPlusAvailableMap().pPWMChannels,
            MBUConsoleIndicatorMap::GainPlusAvailableMap().PWMChannelCount,
            MBUConsoleIndicatorMap::GainPlusAvailableMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::GainPlusAvailableMap().CalibratedLevelMin
        };
        static PWMIndicator holdActiveIndicator
        {
            MBUConsoleIndicatorMap::HoldActiveMap().pPWMChannels,
            MBUConsoleIndicatorMap::HoldActiveMap().PWMChannelCount,
            MBUConsoleIndicatorMap::HoldActiveMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::HoldActiveMap().CalibratedLevelMin
        };

        MouseBoatLamp::Init( gainDecrementAvailableIndicator,
                             gainIncrementAvailableIndicator,
                             holdActiveIndicator );

        // Advanced Controls Lamp Indicators
        static PWMIndicator virtualAnchorAvailableIndicator
        {
            MBUConsoleIndicatorMap::VirtualAnchorAvailableMap().pPWMChannels,
            MBUConsoleIndicatorMap::VirtualAnchorAvailableMap().PWMChannelCount,
            MBUConsoleIndicatorMap::VirtualAnchorAvailableMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::VirtualAnchorAvailableMap().CalibratedLevelMin
        };
        static PWMIndicator stationKeepingAvailableIndicator
        {
            MBUConsoleIndicatorMap::StationKeepingAvailableMap().pPWMChannels,
            MBUConsoleIndicatorMap::StationKeepingAvailableMap().PWMChannelCount,
            MBUConsoleIndicatorMap::StationKeepingAvailableMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::StationKeepingAvailableMap().CalibratedLevelMin
        };
        static PWMIndicator virtualAnchorActiveIndicator
        {
            MBUConsoleIndicatorMap::VirtualAnchorActiveMap().pPWMChannels,
            MBUConsoleIndicatorMap::VirtualAnchorActiveMap().PWMChannelCount,
            MBUConsoleIndicatorMap::VirtualAnchorActiveMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::VirtualAnchorActiveMap().CalibratedLevelMin
        };
        static PWMIndicator stationKeepingActiveIndicator
        {
            MBUConsoleIndicatorMap::StationKeepingActiveMap().pPWMChannels,
            MBUConsoleIndicatorMap::StationKeepingActiveMap().PWMChannelCount,
            MBUConsoleIndicatorMap::StationKeepingActiveMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::StationKeepingActiveMap().CalibratedLevelMin
        };
        static PWMIndicator vesselIndicator
        {
            MBUConsoleIndicatorMap::VesselMap().pPWMChannels,
            MBUConsoleIndicatorMap::VesselMap().PWMChannelCount,
            MBUConsoleIndicatorMap::VesselMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::VesselMap().CalibratedLevelMin
        };
        static PWMIndicator textIndicator
        {
            MBUConsoleIndicatorMap::TextMap().pPWMChannels,
            MBUConsoleIndicatorMap::TextMap().PWMChannelCount,
            MBUConsoleIndicatorMap::TextMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::TextMap().CalibratedLevelMin
        };

        AdvancedControlsLamp::Init( virtualAnchorAvailableIndicator,
                                    stationKeepingAvailableIndicator,
                                    virtualAnchorActiveIndicator,
                                    stationKeepingActiveIndicator,
                                    vesselIndicator,
                                    textIndicator );
        IlluminationManager::AddIndicators( FixedSizeArray<AdjustableIndicator*, 6>
                                            { &virtualAnchorAvailableIndicator, &stationKeepingAvailableIndicator,
                                              &virtualAnchorActiveIndicator, &stationKeepingActiveIndicator,
                                               &vesselIndicator, &textIndicator } );

        // Notification Lamp Indicators
        static PWMIndicator alarmIndicator
        {
            MBUConsoleIndicatorMap::AlarmMap().pPWMChannels,
            MBUConsoleIndicatorMap::AlarmMap().PWMChannelCount,
            MBUConsoleIndicatorMap::AlarmMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::AlarmMap().CalibratedLevelMin
        };
        static PWMIndicator warningIndicator
        {
            MBUConsoleIndicatorMap::WarningMap().pPWMChannels,
            MBUConsoleIndicatorMap::WarningMap().PWMChannelCount,
            MBUConsoleIndicatorMap::WarningMap().CalibratedLevelMax,
            MBUConsoleIndicatorMap::WarningMap().CalibratedLevelMin
        };

        NotificationLamp::Init( alarmIndicator, warningIndicator );
        IlluminationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise Input Map - must be done *after* Calibration/Population Services
        MBUConsoleInputMap::Init();

        // -----------------------------------------------------------------------------
        // Initialise Buttons - must be done after MBUConsoleInputMap
        // Note while doing this we'll keep a special eye out for the take control button: this is handled by AxisMonitor
        uint_fast8_t mouseBoatButtonCount = 0;

        for ( uint_fast8_t i = 0; i < MBUConsoleInputMap::ADCButtonCount; i++)
        {
            ADCButtonMapping &map = MBUConsoleInputMap::ADCButtonMap[i];
            // TakeControl button is handled by AxisMonitor, whereas the other mouse boat buttons are handled by
            // MBUConsoleButtonMonitor. We need a contiguous array of buttons to pass into MBUConsoleButtonMonitor,
            // so force TakeControl to be the first entry and pass into ButtonMonitor every entry after that
            static_assert( MBUConsoleInputMap::MBUADCButton::TakeControlButton == 0, "Take Control MUST be the first button" );
            if (map.Channel != HWMap::ChannelNone)
            {
                _adcInputs[mouseBoatButtonCount] = ADCInput( map.Channel, (Voltage)MBUmainCalibration::InternalADCVREF,
                                                                map.PressedThreshold, map.NotPressedThreshold );

                if ( map.Function == Button::Function::TakeControl )
                {
                    // Take Control MUST be the first button
                    _TRACE_ASSERT_( mouseBoatButtonCount == 0 );
                    _takeControlButton = { map.Function, _adcInputs[mouseBoatButtonCount] };
                }
                else
                {
                    _otherButtons.Add( *( new InputButton( map.Function, _adcInputs[mouseBoatButtonCount] ) ) );
                }
                mouseBoatButtonCount++;
            }
        }

        uint_fast8_t firstGPIOButtonIndex = mouseBoatButtonCount;
        for ( uint_fast8_t i = 0; i < MBUConsoleInputMap::GPIOButtonCount; i++ )
        {
            GPIOButtonMapping &map = MBUConsoleInputMap::GPIOButtonMap[i];
            // The take control button is always an ADC Button so we shouldn't have to handle it here
            _DEBUG_ASSERT_( map.Function != Button::Function::TakeControl );
            if ( map.Channel != HWMap::ChannelNone )
            {
                const uint_fast8_t gpioInputIndex = mouseBoatButtonCount - firstGPIOButtonIndex;
                _gpioInputs[gpioInputIndex] = GPIOInput( map.Channel );
                _otherButtons.Add( *( new InputButton( map.Function, _gpioInputs[gpioInputIndex] ) ) );
                mouseBoatButtonCount++;
            }
        }

        // Initialise the MBUConsoleButtonMonitor.
        MBUConsoleButtonMonitor::Init( _otherButtons );

        // -----------------------------------------------------------------------------
        // Initialise Axes - must be done after MBUConsoleInputMap
        HamJet::Drivers::HWMap::ADCChannel referenceChannel = HamJet::Drivers::HWMap::ADCMON_5V_MS;

        FieldValue referenceNominal = (uint32_t)(
                    ( (uint64_t)_NominalSupplyVoltage * (uint64_t)MBUmainPopulation::MON5VMSRLow * (uint64_t)ADCDriver::BaseFSD ) /
                                        ( (uint64_t)MBUmainCalibration::InternalADCVREF *
                                        ( (uint64_t)MBUmainPopulation::MON5VMSRLow + (uint64_t)MBUmainPopulation::MON5VMSRHigh ) ) );


        static Axis* padcRatiometricAxes[MBUConsoleInputMap::AxisCount] = { nullptr, nullptr, nullptr };
        for ( uint_fast8_t i = 0; i < MBUConsoleInputMap::AxisCount; i++ )
        {
            AxisMapping &map = MBUConsoleInputMap::AxisMap[i];

            if (map.Channel != HWMap::ChannelNone)
            {
                // Assume all axes are Ratiometric
                _DEBUG_ASSERT_( map.IsRatiometric );
                padcRatiometricAxes[i] = new RatiometricADCAxis( map.Channel,
                                                                 referenceChannel,
                                                                 map.RangeLow, map.RangeHigh,
                                                                 map.Calibration, _MovedLimit,
                                                                 _FilterSampleCount,
                                                                 referenceNominal );
            }
            else
            {
                break;
            }
        }

        AxisMonitor::Init( padcRatiometricAxes, MBUConsoleInputMap::AxisCount, &_takeControlButton );
        // NOTE that AxisMonitor is ENABLED by default...

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise MuxManager
        constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults(
        {
            AVX3Types::MBUConsoleFaultFlagID::UnitMaturity,
            AVX3Types::MBUConsoleFaultFlagID::LoadedApplication
        } );

        MuxManager::Init( NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON,
                          HWMap::InputPin::InputMUX_NOREQ, HWMap::InputPin::InputMICRO_RX, HWMap::OutputPin::OutputMICRO_TX,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>() );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational'

        PWMFlusher::Init( MuxManager::HaveMux );
    }

    bool MBUConsole::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( MBUConsoleNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorNo::ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Configuration
            // MBU must have these inputs fitted.
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Configuration.Local.GainInputsAreFitted == true ),
                                           "Unsupported: !GainInputsAreFitted" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( _nodeRecord.Configuration.Local.ThrustHoldModeInputIsFitted == true ),
                                           "Unsupported: !ThrustHoldModeInputIsFitted" );

            if ( _nodeRecord.Configuration.Local.StationKeepingModeInputIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               MBUmainPopulation::BTNSKFitted,
                                               "Unsupported by HW: StationKeepingModeInputIsFitted" );
        }

            if ( _nodeRecord.Configuration.Local.VirtualAnchorModeInputIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               MBUmainPopulation::BTNVAFitted,
                                               "Unsupported by HW: VirtualAnchorModeInputIsFitted" );
            }
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 MBUConsole::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }


    void MBUConsole::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        MBUConsoleParameters::Init();

        // This is needed for common classes that need to handle a new node record
        //
        // MBUs are never actually shared, so don't actually have an Extended Control Set Context,
        // but it keeps the common AxisMonitor interface happy
        HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext* plocalContext = nullptr;
        if ( NodeRecordExists() )
        {
            LampTester::EnableForStationWide( Context().Local.AreaIndex, Context().Local.ControlStationIndex );
            _localContext = HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext( Context().Local.AreaIndex,
                                                                                        Context().Local.ControlStationIndex,
                                                                                        Context().Local.OperatingPositionIndex,
                                                                                        Context().Local.ThreeAxisControlSetIndex,
                                                                                        nullptr, 0,
                                                                                        ControlSetType::ThreeAxis );
            plocalContext = &_localContext;

        }
        else
        {
            LampTester::DisableForStationWide();
        }

        ControlLamp::SetLocalContext( plocalContext );
        MouseBoatLamp::SetLocalContext( plocalContext );
        AdvancedControlsLamp::SetLocalContext( plocalContext );
        AxisMonitor::ConfigureForBoundNode( plocalContext );
    }

    void MBUConsole::HandleNewParametersLoaded()
    {
        AxisMonitor::SetIsInverted( MBUConsoleParameters::SurgeAndSwayInputsAreInverted(), MBUConsoleInputMap::MBUAxis::Surge );
        AxisMonitor::SetIsInverted( MBUConsoleParameters::SurgeAndSwayInputsAreInverted(), MBUConsoleInputMap::MBUAxis::Sway );

        AdvancedControlsLamp::HandleParametersUpdated( MBUConsoleParameters::StationKeepingInputIsFitted(),
                                                       MBUConsoleParameters::VirtualAnchorInputIsFitted() );

    }

    MBUConsoleNodeRecord::BindingSection& MBUConsole::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<MBUConsoleNodeRecord, MBUConsoleNodeRecord::BindingSection>();
    }

    MBUConsoleNodeRecord::ContextSection& MBUConsole::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<MBUConsoleNodeRecord, MBUConsoleNodeRecord::ContextSection>();
    }

    MBUConsoleNodeRecord::ConfigurationSection& MBUConsole::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<MBUConsoleNodeRecord, MBUConsoleNodeRecord::ConfigurationSection>();
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return (static_cast<HamJet::Types::HJTypes::NodeNumber>(bNotA ? 1 : 0));
    }
    return HamJet::Types::HJTypes::NodeNumber::Invalid;
}
