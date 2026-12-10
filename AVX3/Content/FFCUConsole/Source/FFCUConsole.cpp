/// FFCUConsole-specific Node App class
///

// Includes
#include "FFCUConsole.h"
#include "FFCUConsoleInputMap.h"
#include "FFCUConsoleIndicatorMap.h"
#include "FFCUConsoleInputMonitor.h"
#include "FFCUModelManager.h"
#include "FireFightingLamps.h"

#include "NotificationLamp.h"
#include "StatusLamp.h"
#include "LampTester.h"
#include "MuxManager.h"
#include "PWMIndicator.h"
#include "PWMFlusher.h"
#include "FaultMonitor.h"
#include "ADCInput.h"
#include "AngularOrthogonalADCAxis.h"
#include "IlluminationManager.h"
#include "RemoteIlluminationManager.h"
#include "InputButton.h"
#include "MembershipManager.h"
#include "Context.h"

#include "xJUCommon/xJUmainPowerMonitor.h"

#include "AVX3Calibration/xJUmainCalibration.h"
#include "AVX3Population/xJUmainPopulation.h"
#include "HJDataUtilities/Enum.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJHAL/HAL.h"

using namespace HamJet::Types;
using namespace HamJet::Drivers;
using namespace HamJet::Characteristics;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;

using HamJet::RTE::Collections::FixedSizeArray;


namespace AVX3
{
    // Local data
    // Button Inputs
    HamJet::RTE::Collections::ReferenceVector<Button, FFCUConsoleInputMap::ButtonCount> FFCUConsole::_buttons;


    // Class Implementation
    FFCUConsole::FFCUConsole() :
        FollowerNode( AVX3Types::Group::Vessel, FFCUConsoleNodeRecord::Version, true )
    {
        // Initialise Basic Stuff (Calibration, Population, Inputs and Indicators)
        xJUmainCalibration::Init();
        xJUmainPopulation::Init();
        FFCUConsoleIndicatorMap::Init();
        FFCUConsoleInputMap::Init();

        // Status Lamp Indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        // Control Lamp Indicators
        IlluminationManager::AddIndicators( FixedSizeArray<AdjustableIndicator*, 4>{ &(FFCUConsoleIndicatorMap::PumpStationActiveIndicator()),
                                                                                     &(FFCUConsoleIndicatorMap::JETfighterModeIndicator()),
                                                                                     &(FFCUConsoleIndicatorMap::JETfighterAvailableIndicator()),
                                                                                     &(FFCUConsoleIndicatorMap::ThrottleIdleAvailableIndicator()) } );
        FireFightingLamps::Init( FFCUConsoleIndicatorMap::PumpStationActiveIndicator(),
                                 FFCUConsoleIndicatorMap::JETfighterModeIndicator(),
                                 FFCUConsoleIndicatorMap::JETfighterAvailableIndicator(),
                                 FFCUConsoleIndicatorMap::ThrottleIdleAvailableIndicator() );

        // Notification Lamp Indicator (automagically adds to IlluminationManager)
        NotificationLamp::Init( FFCUConsoleIndicatorMap::AlarmIndicator() );

        IlluminationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise Inputs (Buttons and Throttle Dial)
        uint_fast8_t buttonCount = 0;
        static ADCInput adcInputs[FFCUConsoleInputMap::ButtonCount];

        _buttons.Clear();
        for ( ADCButtonMapping& map : FFCUConsoleInputMap::ADCButtonMap )
        {
            // There is no "TakeControl" button *OR* AxisMonitor in the FFCU, and it uses the *Secondary* Control Input message.
            // So ALL buttons are handled by the Input Monitor
            if ( map.Channel != HWMap::ChannelNone )
            {
                adcInputs[buttonCount] =
                {
                    map.Channel,
                    (HJTypes::Voltage)xJUmainCalibration::InternalADCVREF,
                    map.PressedThreshold, map.NotPressedThreshold
                };
                _buttons.Add( *(new InputButton{ map.Function, adcInputs[buttonCount] }) );
                buttonCount++;
            }
        }

        const auto& xInput = FFCUConsoleInputMap::AxisInputMap[FFCUConsoleInputMap::ADCAxis::MAG_0Input];
        const auto& yInput = FFCUConsoleInputMap::AxisInputMap[FFCUConsoleInputMap::ADCAxis::MAG_1Input];
        static AngularOrthogonalADCAxis throttleDial( xInput.Channel, yInput.Channel, 12,
                                                      xInput.Calibration, yInput.Calibration );
        // Initialise the Input Monitor
        FFCUConsoleInputMonitor::Init( _buttons, throttleDial );

        // -----------------------------------------------------------------------------
        // Initialise MuxManager
        constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults( { AVX3Types::FFCUConsoleFaultFlagID::UnitMaturity,
                                                                          AVX3Types::FFCUConsoleFaultFlagID::LoadedApplication } );
        MuxManager::Init( Identity::NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON,
                          HWMap::InputPin::InputMUX_IS_REQD, HWMap::InputPin::InputMICRO_TX, HWMap::OutputPin::OutputMICRO_RX,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>() );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational'

        PWMFlusher::Init( MuxManager::HaveMux );

        xJUmainPowerMonitor::Init();
        FaultMonitor::Init();
    }

    FFCUConsoleNodeRecord::BindingSection& FFCUConsole::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<FFCUConsoleNodeRecord, FFCUConsoleNodeRecord::BindingSection>();
    }

    FFCUConsoleNodeRecord::ContextSection& FFCUConsole::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<FFCUConsoleNodeRecord, FFCUConsoleNodeRecord::ContextSection>();
    }

    bool FFCUConsole::CheckNodeRecordContent()
    {
        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorNo::ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // All good.
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 FFCUConsole::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void FFCUConsole::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        // None yet...

        if ( NodeRecordExists() )
        {
            LampTester::EnableForStationWide( Context::AreaIndex(), Context::ControlStationIndex() );
        }
        else
        {
            LampTester::DisableForStationWide();
        }
    }

    void FFCUConsole::HandleInControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
    {
        // Only follow our current Leader...
        if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
        {
            bool inControl = false;
            if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
                 inControlSet.has_value() )
            {
                // If the source is functional (not expired or invalid), then the call to this function
                // should have come via an Update from the SourceManager.
                // We assume that SourceManager checks the OperatingCondition is Operational before updating
                // Sources and triggering this Trigger, and it will also have filtered out any Triggers that
                // aren't from OUR Leader.
                _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );
                inControl = inControlSet.value().ControlStationMatches( Context::AreaIndex(),
                                                                        Context::ControlStationIndex() );
            }
            else
            {
                // Default to not in control
            }
            _thisStationIsInControl = inControl;
        }
    }

    void FFCUConsole::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                               OperatingConditionSTM::State previous,
                                                               OperatingConditionSTM::State current )
    {
        if ( !psignallingSTM->SubstateOfOperational( current ) )
        {
            // Not operational - no one is in control
            _thisStationIsInControl = false;
        }
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HJTypes::NodeNumber Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return static_cast<HJTypes::NodeNumber>( bNotA ? 1 : 0 );
    }
    return HJTypes::NodeNumber::Invalid;
}
