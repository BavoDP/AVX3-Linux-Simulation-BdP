/// xJUConsole-specific Node App class
///

// Includes
#include "xJUCommon/xJUCommon.h"
#include "xJUCommon/xJUConsoleInputMap.h"
#include "xJUCommon/xJUConsoleIndicatorMap.h"
#include "AVX3Population/xJUmainPopulation.h"
#include "xJUConsole.h"
#include "ControlLamp.h"
#include "AdvancedControlsLamp.h"
#include "RemoteIlluminationManager.h"
#include "xJUCommon/xJUConsoleButtonMonitor.h"
#include "AxisMonitor.h"
#include "LampTester.h"
#include "xJUConsoleParameters.h"
#include "xJUModelManager.h"
#include "NotificationLamp.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Types;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Data::Utilities;


namespace AVX3
{
    // Class Implementation
    xJUConsole::xJUConsole() :
        FollowerNode( AVX3Types::Group::Vessel,
                      xJUConsoleNodeRecord::Version, true )
    {
        // -----------------------------------------------------------------------------
        // Initialise Common Stuff (Calibration, Population, Input Maps, Lamps, Buttons, Axes, PowerMonitor, FaultMonitor, etc, etc)
        xJUCommon::Init();

        ControlLamp::Init( xJUConsoleIndicatorMap::InControlIndicator(),
                           xJUConsoleIndicatorMap::LockedIndicator(),
                           xJUConsoleIndicatorMap::TakeControlAvailableIndicator() );

        // Only initialise the Advanced Controls Lamps if there are any Advanced Controls Inputs fitted.
        // This means that even on a vessel with Advanced Controls, an SJU without any JETanchor buttons
        // fitted will never illuminate the lamp!
        // This requirement is brought to you by a casual mention during a conversation with Mike Van Ee...
        if ( xJUmainPopulation::BTNSKFitted || xJUmainPopulation::BTNVAFitted )
        {
            AdvancedControlsLamp::Init( xJUConsoleIndicatorMap::VirtualAnchorAvailableIndicator(),
                                        xJUConsoleIndicatorMap::StationKeepingAvailableIndicator(),
                                        xJUConsoleIndicatorMap::VirtualAnchorActiveIndicator(),
                                        xJUConsoleIndicatorMap::StationKeepingActiveIndicator(),
                                        xJUConsoleIndicatorMap::VesselIndicator(),
                                        xJUConsoleIndicatorMap::TextIndicator() );

            NotificationLamp::Init( xJUConsoleIndicatorMap::AlarmIndicator() );
        }
    }

    xJUConsoleNodeRecord::BindingSection& xJUConsole::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<xJUConsoleNodeRecord, xJUConsoleNodeRecord::BindingSection>();
    }

    xJUConsoleNodeRecord::ConfigurationSection& xJUConsole::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<xJUConsoleNodeRecord, xJUConsoleNodeRecord::ConfigurationSection>();
    }

    xJUConsoleNodeRecord::ContextSection& xJUConsole::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<xJUConsoleNodeRecord, xJUConsoleNodeRecord::ContextSection>();
    }

    void xJUConsole::HandleNewParametersLoaded()
    {
        // Axis Inversion:
        AxisMonitor::SetIsInverted( xJUConsoleParameters::SurgeInputIsInverted(),
                                    Enum::Value( HJTypes::ThreeAxisInput::Surge ) );
        AxisMonitor::SetIsInverted( xJUConsoleParameters::SwayInputIsInverted(),
                                    Enum::Value( HJTypes::ThreeAxisInput::Sway ) );
        AxisMonitor::SetIsInverted( xJUConsoleParameters::YawInputIsInverted(),
                                    Enum::Value( HJTypes::ThreeAxisInput::Yaw ) );


        // Advanced Controls Inputs:
        {
            bool skIsFitted = xJUConsoleParameters::StationKeepingInputIsFitted();
            bool vaIsFitted = xJUConsoleParameters::VirtualAnchorInputIsFitted();
            AdvancedControlsLamp::HandleParametersUpdated( skIsFitted, vaIsFitted );
            xJUConsoleButtonMonitor::HandleParametersUpdated( skIsFitted, vaIsFitted );
        }
    }

    bool xJUConsole::CheckNodeRecordContent()
    {
        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorNo::ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            if ( _nodeRecord.Configuration.Local.StationKeepingModeInputIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               xJUmainPopulation::BTNSKFitted,
                                               "Unsupported by HW: StationKeepingModeInputIsFitted" );
            }
            if ( _nodeRecord.Configuration.Local.VirtualAnchorModeInputIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               xJUmainPopulation::BTNVAFitted,
                                               "Unsupported by HW: VirtualAnchorModeInputIsFitted" );
            }
        }

        return nodeRecordIsValid;
    }

    void xJUConsole::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        xJUConsoleParameters::Init();

        // This is needed for common classes that need to handle a new node record
        //
        // xJUs are never actually shared, so don't actually have an Extended Control Set Context,
        // but it keeps the common AxisMonitor interface happy
        HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext* plocalContext = nullptr;
        if ( NodeRecordExists() )
        {
            LampTester::EnableForStationWide( Context().Local.AreaIndex, Context().Local.ControlStationIndex );
            _localContext = HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext( Context().Local.AreaIndex,
                                                                                           Context().Local.ControlStationIndex,
                                                                                           Context().Local.OperatingPositionIndex,
                                                                                           Context().Local.ControlSetIndex,
                                                                                           nullptr, 0,
                                                                                           Context().Local.ControlSetType );
            plocalContext = &_localContext;
        }
        else
        {
            LampTester::DisableForStationWide();
        }

        ControlLamp::SetLocalContext( plocalContext );
        AxisMonitor::ConfigureForBoundNode( plocalContext );
        AdvancedControlsLamp::SetLocalContext( plocalContext );
        xJUConsoleButtonMonitor::ConfigureForBoundNode( plocalContext );
    }

    HJTypes::Key32 xJUConsole::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    // Implementation of xJUCommon:
    bool xJUCommon::NodeRecordVersionFaultIsPresent()
    {
        return xJUConsole::NodeRecordVersionFaultIsPresent();
    }

    bool xJUCommon::NodeRecordContentFaultIsPresent()
    {
        return xJUConsole::NodeRecordContentFaultIsPresent();
    }

    bool xJUCommon::SourceFunctionalityFaultIsPresent()
    {
        return xJUModelManager::GetInstance()->LostFunctionality();
    }

    bool xJUCommon::SystemConstraintsExceeded()
    {
        return xJUConsole::SystemConstraintsExceeded();
    }
}
// namespace AVX3
