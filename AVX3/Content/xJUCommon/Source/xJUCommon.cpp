/// A set of free functions and function declarations that allow the xJUCommon library to be used with
/// multiple different Node Apps. It exists both to initialise the static classes provided by this library,
/// and to provide declarations of functions usually provided by a Node App class, so that consumers can
/// implement them to route calls inside this library to the actual Node App class.
///

#include "xJUCommon/xJUCommon.h"
#include "AVX3Calibration/xJUmainCalibration.h"
#include "AVX3Population/xJUmainPopulation.h"
#include "xJUCommon/xJUConsoleIndicatorMap.h"
#include "xJUCommon/xJUmainPowerMonitor.h"
#include "xJUCommon/xJUConsoleButtonMonitor.h"
#include "StatusLamp.h"
#include "PWMIndicator.h"
#include "IlluminationManager.h"
#include "Sounder.h"
#include "ADCInput.h"
#include "InputSwitch.h"
#include "RatiometricADCAxis.h"
#include "AxisMonitor.h"
#include "MuxManager.h"
#include "PWMFlusher.h"
#include "FaultMonitor.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Enum.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJHAL/HAL.h"
#include "xJUCommon/Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Characteristics;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Types;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;

using HamJet::RTE::Collections::FixedSizeArray;
InputButton xJUCommon::_takeControlButton;
HamJet::RTE::Collections::ReferenceVector<Button, xJUConsoleInputMap::ButtonCount - 1> xJUCommon::_otherButtons;


void xJUCommon::Init()
{
    // Initialise Basic Stuff (Calibration, Population, Inputs and Indicators)
    xJUmainCalibration::Init();
    xJUmainPopulation::Init();
    HAL::SetInternalADCVref( HJTypes::Voltage{ xJUmainCalibration::InternalADCVREF } );

    xJUConsoleIndicatorMap::Init();
    xJUConsoleInputMap::Init();

    // Status Lamp Indicators
    StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

    // Control Lamp Indicators
    IlluminationManager::AddIndicators( FixedSizeArray<AdjustableIndicator*, 3>
                                        { &(xJUConsoleIndicatorMap::InControlIndicator()), &(xJUConsoleIndicatorMap::LockedIndicator()),
                                          &(xJUConsoleIndicatorMap::TakeControlAvailableIndicator()) } );
    // Advanced Controls Lamp Indicators
    // Only initialise the Advanced Controls Lamps if there are any Advanced Controls Inputs fitted.
    // This means that even on a vessel with Advanced Controls, an SJU without any JETanchor buttons
    // fitted will never illuminate the lamp!
    // This requirement is brought to you by a casual mention during a conversation with Mike Van Ee...
    if ( xJUmainPopulation::BTNSKFitted || xJUmainPopulation::BTNVAFitted )
    {
        IlluminationManager::AddIndicators( FixedSizeArray<AdjustableIndicator*, 6>
                                            { &(xJUConsoleIndicatorMap::VirtualAnchorAvailableIndicator()),
                                              &(xJUConsoleIndicatorMap::StationKeepingAvailableIndicator()),
                                              &(xJUConsoleIndicatorMap::VirtualAnchorActiveIndicator()),
                                              &(xJUConsoleIndicatorMap::StationKeepingActiveIndicator()),
                                              &(xJUConsoleIndicatorMap::VesselIndicator()),
                                              &(xJUConsoleIndicatorMap::TextIndicator()) } );
    }

    // Notification Lamp Indicator
    IlluminationManager::AddIndicator( xJUConsoleIndicatorMap::AlarmIndicator() );

    IlluminationManager::Init();

    // -----------------------------------------------------------------------------
    // Initialise Sounder Indicator
    if ( xJUmainPopulation::BEEPFitted )
    {
        // NOTE - No Volume Control for xJU...
        static Sounder sounder( HWMap::OutputPin::OutputBEEP_EN );
    }

    // -----------------------------------------------------------------------------
    // Initialise Buttons
    // Note while doing this we'll keep a special eye out for the take control button: this is handled by AxisMonitor
    uint_fast8_t buttonCount = 0;
    static ADCInput adcInputs[xJUConsoleInputMap::ButtonCount];

    for ( ADCButtonMapping& map : xJUConsoleInputMap::ADCButtonMap )
    {
        // TakeControl button is handled by AxisMonitor, whereas the other buttons are handled by
        // the ButtonMonitor. We need a contiguous array of buttons to pass into the ButtonMonitor,
        // so force TakeControl to be the first entry and pass into ButtonMonitor every entry after that
        static_assert(xJUConsoleInputMap::ADCButton::TakeControlButton == 0, "Take Control MUST be the first button");
        if ( map.Channel != HWMap::ChannelNone )
        {
            adcInputs[buttonCount] =
            {
                map.Channel,
                (HJTypes::Voltage)xJUmainCalibration::InternalADCVREF,
                map.PressedThreshold, map.NotPressedThreshold
            };

            if ( map.Function == Button::Function::TakeControl )
            {
                // Take Control MUST be the first button
                _TRACE_ASSERT_( buttonCount == 0 );
                _takeControlButton = { map.Function, adcInputs[buttonCount] };
            }
            else
            {
                _otherButtons.Add( *( new InputButton{ map.Function, adcInputs[buttonCount] } ) );
            }

            buttonCount++;
        }
    }

    // -----------------------------------------------------------------------------
    // Initialise Switches
    if ( xJUmainPopulation::DMSWFitted )
    {
        // PENDING:(WLF:) Exact operation TBD
        // Switch ENGAGED (ON) means the Man is ALIVE
        // Switch DISENGAGED (OFF) means the Man is DEAD
        static ADCInput deadMansInput = { HamJet::Drivers::HWMap::ADCChannel::ADCDM_SW, (HJTypes::Voltage)xJUmainCalibration::InternalADCVREF,
                                          (HJTypes::Voltage)xJUmainCalibration::DMSWEngagedThreshold,
                                          (HJTypes::Voltage)xJUmainCalibration::DMSWDisengagedThreshold };
        static InputSwitch deadMansSwitch = { deadMansInput };
    }

    // Initialise the ButtonMonitor.
    // Note that the TakeControl button is first in the buttons array and is handled elsewhere
    // Note therefore that the button count for the ButtonMonitor is one fewer than the actual count
    // Don't Init (and therefore don't send any RemoteButtonInput messages) if we have no buttons other than the take control button fitted.
    if ( _otherButtons.Count() > 1 )
    {
        xJUConsoleButtonMonitor::Init( _otherButtons );
    }

    // -----------------------------------------------------------------------------
    // Initialise Axes - must be done after xJUConsoleInputMap
    // Minimum amount the integrated field value must change to count as moved.
    // PENDING: What should this value be? Should it be different for the Ratiometric vs non-ratiometric?
    constexpr HJTypes::FieldValue _MovedLimit = 270;
    // The number of samples for filtering ADC readings
    constexpr uint16_t _FilterSampleCount = 8;
    // Nominal supply voltage (same type as InternalADCVREF)
    constexpr auto _NominalSupplyVoltage = Convert::ConstantTo<HJTypes::Voltage>( 5 );

    HJTypes::FieldValue referenceNominal = (uint32_t)(
        ( (uint64_t)_NominalSupplyVoltage * (uint64_t)xJUmainPopulation::BUF5VCRLow * (uint64_t)ADCDriver::BaseFSD ) /
        ((uint64_t)xJUmainCalibration::InternalADCVREF * ((uint64_t)xJUmainPopulation::BUF5VCRLow + (uint64_t)xJUmainPopulation::BUF5VCRHigh)));

    static Axis* paxes[xJUConsoleInputMap::MaximumAxisCount] = { nullptr, nullptr, nullptr };
    uint_fast8_t i = 0;
    for ( AxisMapping& map : xJUConsoleInputMap::AxisMap )
    {
        if ( map.Channel != HWMap::ChannelNone )
        {
            if ( map.IsRatiometric )
            {
                paxes[i] = new RatiometricADCAxis( map.Channel,
                                                   HamJet::Drivers::HWMap::ADCBUF_5VC,
                                                   // For HRJU and (S)MJU we have a very limited travel - and the standard Warning and Fault Thresholds
                                                   // of 5 and 10 degrees are effectively useless.
                                                   // So instead we set thresholds at 115% and 120% - so says Adam (#7214)
                                                   // Note that for the HRJU, the ExternalAxis in the HRIU has the same Thresholds - so the behaviour
                                                   // is consistent.
                                                   Convert::ConstantTo<HJTypes::SignalBipolar>( 115 ),
                                                   Convert::ConstantTo<HJTypes::SignalBipolar>( 120 ),
                                                   map.Calibration,
                                                   _MovedLimit,
                                                   _FilterSampleCount,
                                                   referenceNominal );
            }
            else
            {
                paxes[i] = new ADCAxis( map.Channel,
                                        map.RangeLow,
                                        map.RangeHigh,
                                        map.Calibration,
                                        _MovedLimit,
                                        _FilterSampleCount, 1 );
            }
        }
        else
        {
            // Not fitted axis. Move on to next.
        }
        i++;
    }

    // All xJUs always report their Axes, even the HRJU and even when the Failsafe is disconnected.
    AxisMonitor::Init( paxes, xJUConsoleInputMap::MaximumAxisCount, &_takeControlButton );

    // -----------------------------------------------------------------------------
    // Initialise MuxManager
    constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults(
    {
            AVX3Types::xJUConsoleFaultFlagID::UnitMaturity,
            AVX3Types::xJUConsoleFaultFlagID::LoadedApplication
    } );
    MuxManager::Init( Identity::NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON,
                      HWMap::InputPin::InputMUX_IS_REQD, HWMap::InputPin::InputMICRO_TX, HWMap::OutputPin::OutputMICRO_RX,
                      nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>() );
    // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational'

    PWMFlusher::Init( MuxManager::HaveMux );

    xJUmainPowerMonitor::Init();
    FaultMonitor::Init();
}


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


bool xJUCommon::ButtonIsOk( Button::Function function )
{
    if ( function == Button::Function::TakeControl )
    {
        // Note that if the TakeControlButton is NotFitted, then it will remain default-initialised, which will return "OK".
        return _takeControlButton.ButtonIsOk();
    }
    else
    {
        return Button::ButtonIsOk( _otherButtons, function );
    }
}

bool xJUCommon::FailsafeIsConnected()
{
    if ( xJUmainPopulation::DMSWFitted )
    {
        // If the DMSW is Fitted - then Switch::Get() CANNOT return nullptr - see above...
        // NOTE: The switch is fetched by INDEX - therefore as the Dead-Man Switch may be 'Not Fitted' - this only works when there is ONE switch.
        // If there is a second switch the Index breaks down as the Dead-Man Switch may be present or not.
        // If future switches are ALWAYS fitted, add them BEFORE this one. If they also may be 'Not Fitted', then we need a better plan...
        // PENDING:(WLF:) Exact operation TBD - Fix this once we know...
        // Switch ENGAGED (ON) means the Failsafe is CONNECTED (the Man is ALIVE)
        // Switch DISENGAGED (OFF) means the Failsafe is DISCONNECTED (the Man is DEAD)
        // If the Switch is something else, presumably his name is Schrodinger (or he may be a cat)
        return ( Switch::Get( SwitchID::DeadMan )->State() == HJTypes::Discrete::On ) && Switch::Get( SwitchID::DeadMan )->IsOk();
    }
    // ALWAYS 'Connected' ('Alive') if switch Not Fitted...
    return true;
}