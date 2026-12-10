/// CIUConsole-specific HMI
///

// Includes
#include "CIUConsole.h"
#include "StatusLamp.h"
#include "ControlLamp.h"
#include "PWMIndicator.h"
#include "CIUConsoleIndicatorMap.h"
#include "IlluminationManager.h"
#include "RemoteIlluminationManager.h"
#include "LampTester.h"
#include "AxisMonitor.h"
#include "FaultMonitor.h"
#include "CIUmainPowerMonitor.h"
#include "PWMFlusher.h"
#include "MuxManager.h"
#include "NodeIdentity.h"

#include "Generated/HWMap.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/CIUmainPopulation.h"
#include "AVX3Calibration/CIUmainCalibration.h"
#include "AVX3Types/Types.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet;
using namespace HamJet::Drivers;
using namespace HamJet::RTE;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms;
using namespace HamJet::Characteristics;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;

using HamJet::RTE::Collections::FixedSizeArray;


namespace AVX3
{
    // Local data

    // ADC Inputs
    ADCInput CIUConsole::_adcInputs[CIUConsoleInputMap::ADCInputCount];

    // Button Inputs
    InputButton CIUConsole::_buttons[CIUConsoleInputMap::ButtonCount];

    // Class Implementation
    CIUConsole::CIUConsole() :
        FollowerNode( AVX3Types::Group::Vessel,
                      CIUConsoleNodeRecord::Version, true )
    {
        // Minimum amount the integrated field value must change to count as moved.
        constexpr auto _MovedLimit = Convert::ConstantTo< HJTypes::FieldValue>( 80 );

        // The number of samples for filtering ADC readings
        const uint16_t _FilterSampleCount = 2;

        // The number of samples for burst reading ADC values. NOTE: MLX driver does not support burst reading
        const uint16_t _BurstSampleCount = 1;

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        CIUmainCalibration::Init();
        CIUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ CIUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        CIUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        CIUConsoleIndicatorMap::Init();

        // Status Lamp Indicators
        StatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED );

        // Control Lamp Indicators
        static PWMIndicator inControlIndicator = PWMIndicator(CIUConsoleIndicatorMap::InControlMap().pPWMChannels,
                                                              CIUConsoleIndicatorMap::InControlMap().PWMChannelCount,
                                                              CIUConsoleIndicatorMap::InControlMap().CalibratedLevelMax,
                                                              CIUConsoleIndicatorMap::InControlMap().CalibratedLevelMin);
        static PWMIndicator lockedIndicator = PWMIndicator(CIUConsoleIndicatorMap::LockedMap().pPWMChannels,
                                                           CIUConsoleIndicatorMap::LockedMap().PWMChannelCount,
                                                           CIUConsoleIndicatorMap::LockedMap().CalibratedLevelMax,
                                                           CIUConsoleIndicatorMap::LockedMap().CalibratedLevelMin);
        static PWMIndicator takeControlAvailableIndicator = PWMIndicator(CIUConsoleIndicatorMap::TakeControlAvailableMap().pPWMChannels,
                                                                         CIUConsoleIndicatorMap::TakeControlAvailableMap().PWMChannelCount,
                                                                         CIUConsoleIndicatorMap::TakeControlAvailableMap().CalibratedLevelMax,
                                                                         CIUConsoleIndicatorMap::TakeControlAvailableMap().CalibratedLevelMin);

        ControlLamp::Init( inControlIndicator,
                           lockedIndicator,
                           takeControlAvailableIndicator );
        IlluminationManager::AddIndicators( FixedSizeArray<AdjustableIndicator*, 3>
                                            { &inControlIndicator, &lockedIndicator, &takeControlAvailableIndicator } );

        IlluminationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise Input Map - must be done *after* Calibration/Population Services
        CIUConsoleInputMap::Init();

        // -----------------------------------------------------------------------------
        // Initialise Buttons - must be done after CIUConsoleInputMap
        // Note while doing this we'll keep a special eye out for the take control button: this is handled by AxisMonitor
        static HamJet::RTE::Patterns::Function<HamJet::Types::HJTypes::Discrete> buttonPowerIsOK( CIUmainPowerMonitor::PowerButtonsOK );
        Button* ptakeControl = nullptr;
        uint8_t fittedButtonCount = 0;
        for ( uint8_t i = 0; i < CIUConsoleInputMap::ButtonCount; i++ )
        {
            ADCButtonMapping &map = CIUConsoleInputMap::ButtonMap[i];
            _adcInputs[i] = ADCInput(map.Channel, (HJTypes::Voltage)CIUmainCalibration::InternalADCVREF,
                                        map.PressedThreshold, map.NotPressedThreshold);
            _buttons[i] = InputButton( map.Function, _adcInputs[i], &buttonPowerIsOK );
            if ( map.Channel != HWMap::ChannelNone )
            {
                fittedButtonCount++;
            }
            if ( map.Function == Button::Function::TakeControl )
            {
                ptakeControl = &_buttons[i];
            }
        }
        // Here is where the ButtonMonitor would be initialised if the CIU had any buttons other than the TakeControl button.

        // -----------------------------------------------------------------------------
        // Initialise Axes - must be done after CIUConsoleInputMap
        static Axis* padcAxes[CIUConsoleInputMap::AxisCount] = { nullptr, nullptr };
        for ( uint_fast8_t i = 0; i < CIUConsoleInputMap::AxisCount; i++)
        {
            AxisMapping &map = CIUConsoleInputMap::AxisMap[i];
            if (map.Channel != HWMap::ChannelNone)
            {
                // Assume all axes are not Ratiometric
                _DEBUG_ASSERT_( !map.IsRatiometric );
                padcAxes[i] = new ADCAxis( map.Channel, map.RangeLow, map.RangeHigh, map.Calibration,
                                            _MovedLimit, _FilterSampleCount, _BurstSampleCount );
            }
            else
            {
                break;
            }
        }
        AxisMonitor::Init( padcAxes, CIUConsoleInputMap::AxisCount, ptakeControl );

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise MuxManager
        if ( CIUmainPopulation::MuxFitted )
        {
            constexpr HamJet::RTE::Collections::Flags nonMuxCriticalFaults(
            {
                AVX3Types::CIUConsoleFaultFlagID::UnitMaturity,
                AVX3Types::CIUConsoleFaultFlagID::LoadedApplication
            } );

            MuxManager::Init( Identity::NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputLED_REQ, HWMap::InputPin::InputLED_CTRL,
                              HWMap::InputPin::InputNone, HWMap::InputPin::InputMICRO_TX, HWMap::OutputPin::OutputMICRO_RX,
                              nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>() );

            // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational' OR
            // entering 'Operational With Non-Critical Faults' with no Mux-Critical Faults present

            PWMFlusher::Init( MuxManager::HaveMux );
        }
    }

    bool CIUConsole::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( CIUConsoleNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( CIUConsoleNodeRecord::ContextSection::
                       MaximumExtendedCount <= SystemConstraints::MaximumSharedDualInputSecondaryParents,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Nothing else to check
        }


        if ( NodeIdentity::UnitType() != AVX3Types::UnitType::DLU )
        {
            // Only DLU's may be shared and have Extended Context
            PerformNodeRecordContentCheck( nodeRecordIsValid, ( _nodeRecord.Context.ExtendedCount == 0 ), "Unsupported: !DLU Extended Context" );
        }
        return nodeRecordIsValid;
    }

    HJTypes::Key32 CIUConsole::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void CIUConsole::HandleNewNodeRecord()
    {
        // This is needed for common classes that need to handle a new node record
        //
        HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext* plocalContext = nullptr;

        if ( NodeRecordExists() )
        {
            LampTester::EnableForStationWide( Context().Local.AreaIndex, Context().Local.ControlStationIndex );

            HJTypes::ControlSetIndex secondaryControlSetIndexArray[SystemConstraints::MaximumSharedDualInputSecondaryParents];
            for ( uint_fast8_t i = 0; i < Context().ExtendedCount; i++ )
            {
                secondaryControlSetIndexArray[i] = Context().Extended[i].SecondaryStandardControlSetIndex;
            }
            _localContext = ExtendedControlSetContext( Context().Local.AreaIndex,
                                                       Context().Local.ControlStationIndex,
                                                       Context().Local.OperatingPositionIndex,
                                                       Context().Local.PrimaryStandardControlSetIndex,
                                                       secondaryControlSetIndexArray,
                                                       Context().ExtendedCount,
                                                       HJTypes::ControlSetType::Standard );
            plocalContext = &_localContext;

            for ( uint_fast8_t i = 0; i < Configuration().Local.InputCount; i++ )
            {
                AxisMonitor::SetIsInverted( Configuration().Local.Input[i].PositionInputIsInverted, i );
            }
        }
        else
        {
            LampTester::DisableForStationWide();
        }

        ControlLamp::SetLocalContext( plocalContext );
        AxisMonitor::ConfigureForBoundNode( plocalContext );
    }

    CIUConsoleNodeRecord::BindingSection& CIUConsole::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<CIUConsoleNodeRecord, CIUConsoleNodeRecord::BindingSection>();
    }

    CIUConsoleNodeRecord::ConfigurationSection& CIUConsole::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<CIUConsoleNodeRecord, CIUConsoleNodeRecord::ConfigurationSection>();
    }

    CIUConsoleNodeRecord::ContextSection& CIUConsole::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<CIUConsoleNodeRecord, CIUConsoleNodeRecord::ContextSection>();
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
