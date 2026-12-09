/// ACUControl-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "HamRTime/Diagnostics/Debug.h"

#include "StatusLamp.h"
#include "GPSLamp.h"
#include "ACUControl.h"
#include "VesselIdentityManager.h"
#include "FaultMonitor.h"
#include "OperatingConditionManager.h"
#include "TimeServer.h"
#include "ACUacPowerMonitor.h"
#include "ACUControlMeasurements.h"
#include "VesselDynamicsManager.h"
#include "ACUControlAdjustmentsCache.h"

#include "ExternalInterfacesManager.h"
#include "VesselKinematicsMonitor.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/ACUacPopulation.h"
#include "AVX3Calibration/ACUacCalibration.h"
#include "HJIdentity/NodeIdentity.h"

using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


namespace AVX3
{
    // Class Implementation
    ACUControl::ACUControl() :
        FollowerNode( AVX3Types::Group::Vessel,
                      ACUControlNodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise Adjustments
        ACUControlAdjustmentsCache::Init();

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        ACUacCalibration::Init();
        ACUacPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ ACUacCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Measurements (just initialises the *class* - doesn't load any Measurements)
        ACUControlMeasurements::Init();

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        ACUacPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN_C, HWMap::OutputLED_RED_C );
        GPSLamp::Init( HWMap::OutputLED_GRN_D, HWMap::OutputLED_RED_D );

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise Time Server
        static const HamJet::RTE::Patterns::Function<bool> isOperational( &OperatingConditionManager::IsOperational );
        TimeServer::Init( isOperational );

        // -----------------------------------------------------------------------------
        // Initialise External Interface hardware
        ExternalInterfacesManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise the Vessel Kinematics Monitor
        // Must be done BEFORE the Node Record is loaded so that this gets overwritten with Parameters - not the other way round.
        // Currently, Node::LoadNodeRecord() is triggered by MainTask::InitialiseNodeApp() AFTER the Node App is constructed.
        VesselKinematicsMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise the VesselDynamicsManager
        VesselDynamicsManager::Init();
    }


    bool ACUControl::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( ACUControlNodeRecord::BindingSection::
                        MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( ACUControlNodeRecord::BindingSection::
                        MaximumAreaCount <= SystemConstraints::MaximumAreas,
                       "Node record constraints exceed System Constraints" );

        static_assert( ACUControlNodeRecord::BindingSection::
                        MaximumControlStationCount <= SystemConstraints::MaximumControlStationsPerArea,
                       "Node record constraints exceed System Constraints" );

        static_assert( ACUControlNodeRecord::BindingSection::
                        MaximumOperatingPositionCount <= SystemConstraints::MaximumOperatingPositions,
                       "Node record constraints exceed System Constraints" );

        static_assert( ACUControlNodeRecord::BindingSection::
                        MaximumThreeAxisControlSetCount <= SystemConstraints::MaximumThreeAxisControlSets,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Nothing extra to check
        }

        return nodeRecordIsValid;
    }

    Key32 ACUControl::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return Key32::None;
    }

    void ACUControl::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        // Do this BEFORE Measurements as for ACUControl some Measurements will default to Parameters
        ACUControlParameters::Init();

        // -----------------------------------------------------------------------------
        // Load Measurements
        // For ACUControl must be done AFTER Parameters as some Measurements depend on it
        // ( for example, see ACUControlMeasurements::Surge/Sway/YawGains() )
        ACUControlMeasurements::Setup();
        Measurements::Load();

        // -----------------------------------------------------------------------------
        // Load Adjustments
        ACUControlAdjustmentsCache::Load();

        if ( NodeRecordExists() )
        {
            TimeServer::SetOrder( Context().TimeServer.SourceOrder );
        }
        else
        {
            TimeServer::SetOrder( HJTypes::TimeSourceOrder::None );
        }
    }


    ACUControlNodeRecord::BindingSection& ACUControl::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<ACUControlNodeRecord, ACUControlNodeRecord::BindingSection>();
    }

    ACUControlNodeRecord::ConfigurationSection& ACUControl::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<ACUControlNodeRecord, ACUControlNodeRecord::ConfigurationSection>();
    }

    ACUControlNodeRecord::ParametersSection& ACUControl::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<ACUControlNodeRecord, ACUControlNodeRecord::ParametersSection>();
    }

    ACUControlNodeRecord::ContextSection& ACUControl::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<ACUControlNodeRecord, ACUControlNodeRecord::ContextSection>();
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // ACUControl node is always 2
    return HJTypes::NodeNumber( 2 );
}
