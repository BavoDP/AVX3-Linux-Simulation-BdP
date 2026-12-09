/// VCUGateKeeper-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "StatusLamp.h"
#include "VCUGateKeeper.h"
#include "VCUgatePowerMonitor.h"
#include "FaultMonitor.h"
#include "RecordedAddressesReporter.h"
#include "GateKeeperFrameFilters.h"

#include "AVX3Population/VCUgatePopulation.h"
#include "AVX3Calibration/VCUgateCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJDataLinkComms/NodeMonitor.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HamRTime/Patterns/Functor.h"

#include "Generated/NetworkMap.h"

using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::Types;
using namespace HamJet::RTE::Patterns;


namespace AVX3
{
    // Class Implementation
    VCUGateKeeper::VCUGateKeeper() :
        InfrastructureNode( VCUGateKeeperNodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        VCUgateCalibration::Init();
        VCUgatePopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ VCUgateCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );
        VCUgatePowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise RecordedAddresses request handler
        RecordedAddressesReporter::Init( HWMap::CANPortCount );

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN_SG, HWMap::OutputLED_RED_SG );

        FaultMonitor::Init();
    }

    void VCUGateKeeper::NetworkStackDependentInit()
    {
        // Init Bus Bridge filter to filter out certain messages
        NetworkStack::BusBridge( BusBridgeID::System )->SetBridgedFrameFilter( GateKeeperFrameFilters::SystemBusBridgeFrameFilter );
    }

    bool VCUGateKeeper::CheckNodeRecordContent()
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

    HJTypes::Key32 VCUGateKeeper::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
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
