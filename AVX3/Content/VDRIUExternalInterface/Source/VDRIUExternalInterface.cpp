/// VDRIUExternalInterface-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "HamRTime/Diagnostics/Debug.h"

#include "StatusLamp.h"
#include "ExternalInterfaceLamp.h"
#include "VDRIUExternalInterface.h"
#include "VDRIUExternalInterfaceParameters.h"
#include "FaultMonitor.h"
#include "OperatingConditionManager.h"
#include "TimeServer.h"
#include "ACUacPowerMonitor.h"
#include "SystemFaultTracker.h"
#include "VoyageDataFaultTrackerConfiguration.h"
#include "VoyageDataInterfaceManager.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/ACUacPopulation.h"
#include "AVX3Calibration/ACUacCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


namespace AVX3
{
    // Class Implementation
    VDRIUExternalInterface::VDRIUExternalInterface() :
        FollowerNode( AVX3Types::Group::Vessel,
                      VDRIUExternalInterfaceNodeRecord::Version, false )
    {

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        ACUacCalibration::Init();
        ACUacPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ ACUacCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        ACUacPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise Time Server
        static const HamJet::RTE::Patterns::Function<bool> isOperational( &OperatingConditionManager::IsOperational );
        TimeServer::Init( isOperational );
        // VDRIUExternalInterface is ALWAYS a Time "Client"
        TimeServer::SetOrder( TimeSourceOrder::Lowest );

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN_C, HWMap::OutputLED_RED_C );
        ExternalInterfaceLamp::Init( HWMap::OutputLED_GRN_D, HWMap::OutputLED_RED_D );

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise SystemFaultTracker ( before Voyage Data )
        SystemFaultTracker::Init( VoyageDataFaultTrackerConfiguration::FaultyNodeHeap(),
                                  VoyageDataFaultTrackerConfiguration::FaultCountTrackingIsRequired,
                                  VoyageDataFaultTrackerConfiguration::LatchFaults,
                                  VoyageDataFaultTrackerConfiguration::TimeTrackingIsRequired );

        VoyageDataInterfaceManager::InitComms();
    }

    bool VDRIUExternalInterface::CheckNodeRecordContent()
    {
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

    HJTypes::Key32 VDRIUExternalInterface::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void VDRIUExternalInterface::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        VDRIUExternalInterfaceParameters::Init();

    }


    VDRIUExternalInterfaceNodeRecord::BindingSection& VDRIUExternalInterface::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<VDRIUExternalInterfaceNodeRecord, VDRIUExternalInterfaceNodeRecord::BindingSection>();
    }

    VDRIUExternalInterfaceNodeRecord::ParametersSection& VDRIUExternalInterface::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<VDRIUExternalInterfaceNodeRecord, VDRIUExternalInterfaceNodeRecord::ParametersSection>();
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // VDRIUExternalInterface node is always 2
    return HamJet::Types::HJTypes::NodeNumber( 2 );
}
