/// XIUExternalInterface-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "HamRTime/Diagnostics/Debug.h"

#include "StatusLamp.h"
#include "XIUExternalInterface.h"
#include "XIUExternalInterfaceParameters.h"
#include "FaultMonitor.h"
#include "XIUxiPowerMonitor.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/XIUxiPopulation.h"
#include "AVX3Calibration/XIUxiCalibration.h"
#include "HJIdentity/NodeIdentity.h"

using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;


namespace AVX3
{
    // Class Implementation
    XIUExternalInterface::XIUExternalInterface() :
        FollowerNode( AVX3Types::Group::Vessel,
                      XIUExternalInterfaceNodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        XIUxiCalibration::Init();
        XIUxiPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ XIUxiCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        XIUxiPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED );

        FaultMonitor::Init();
    }

    bool XIUExternalInterface::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( XIUExternalInterfaceNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( XIUExternalInterfaceNodeRecord::BindingSection::
                       MaximumPropulsionLineCount <= SystemConstraints::MaximumPropulsionLines,
                       "Node record constraints exceed System Constraints" );

        static_assert( XIUExternalInterfaceNodeRecord::BindingSection::
                       MaximumAreaCount <= SystemConstraints::MaximumAreas,
                       "Node record constraints exceed System Constraints" );

        static_assert( XIUExternalInterfaceNodeRecord::BindingSection::
                       MaximumControlStationCount <= SystemConstraints::MaximumControlStations,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorNo::ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Requires extending XCPManager::ToAddress for single or more than twin configurations
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           _nodeRecord.Binding.PropulsionLineCount == 2,
                                           "Unsupported: Only Twin Configurations are currently supported by XCP" );
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 XIUExternalInterface::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void XIUExternalInterface::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        XIUExternalInterfaceParameters::Init();
    }


    XIUExternalInterfaceNodeRecord::BindingSection& XIUExternalInterface::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<XIUExternalInterfaceNodeRecord, XIUExternalInterfaceNodeRecord::BindingSection>();
    }

    XIUExternalInterfaceNodeRecord::ContextSection& XIUExternalInterface::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<XIUExternalInterfaceNodeRecord, XIUExternalInterfaceNodeRecord::ContextSection>();
    }

    XIUExternalInterfaceNodeRecord::ParametersSection& XIUExternalInterface::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<XIUExternalInterfaceNodeRecord, XIUExternalInterfaceNodeRecord::ParametersSection>();
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // XIUExternalInterface node is always 2
    return HamJet::Types::HJTypes::NodeNumber( 2 );
}
