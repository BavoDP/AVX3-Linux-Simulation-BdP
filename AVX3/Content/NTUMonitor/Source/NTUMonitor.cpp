/// NTUMonitor-specific HMI
///

// Includes
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "NTUMonitor.h"
#include "NTUMonitorFrameFilters.h"
#include "DualPortStatusLamp.h"
#include "ExtensionFrameFilters.h"
#include "NTUmainPowerMonitor.h"
#include "FaultMonitor.h"
#include "RecordedAddressesReporter.h"
#include "CANTerminator.h"
#include "NTUMonitorParameters.h"

#include "AVX3Population/NTUmainPopulation.h"
#include "AVX3Calibration/NTUmainCalibration.h"

#include "HamRTime/Patterns/Functor.h"

#include "HJDataLinkComms/NodeMonitor.h"

#include "HJIdentity/NodeIdentity.h"

#include "HJNetworkComms/NetworkStack.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::SystemModels::AVX3;


namespace AVX3
{
    // Class Implementation
    NTUMonitor::NTUMonitor() :
        InfrastructureNode( NTUMonitorNodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise the Terminator
        CANTerminator::Init( HWMap::OutputPin::OutputTERM_EN );

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        NTUmainCalibration::Init();
        NTUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ NTUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise RecordedAddresses request handler
        RecordedAddressesReporter::Init( HWMap::CANPortCount );

        // -----------------------------------------------------------------------------
        // Initialise indicators
        DualPortStatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED,
                                  HWMap::OutputLED_XGREEN, HWMap::OutputLED_XRED );

        NTUmainPowerMonitor::Init();
        FaultMonitor::Init();
    }

    void NTUMonitor::NetworkStackDependentInit()
    {
        // Special NTUMonitor Initialisation:

        NetworkStack::BusBridge( BusBridgeID::System )->SetReceivedFrameFilter( NTUMonitorFrameFilters::System0BusFrameIsReceivedFilter );
        // Init Bus Bridge filter to filter out CANTermination messages
        NetworkStack::BusBridge( BusBridgeID::System )->SetBridgedFrameFilter( ExtensionFrameFilters::System0BusBridgeFrameFilter );
    }

    NTUMonitorNodeRecord::ConfigurationSection& NTUMonitor::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<NTUMonitorNodeRecord, NTUMonitorNodeRecord::ConfigurationSection>();
    }

    NTUMonitorNodeRecord::ContextSection & NTUMonitor::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<NTUMonitorNodeRecord, NTUMonitorNodeRecord::ContextSection>();
    }

    NTUMonitorNodeRecord::ExpectedUnitsSection& NTUMonitor::ExpectedUnits()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetExpectedUnits<NTUMonitorNodeRecord, NTUMonitorNodeRecord::ExpectedUnitsSection>();
    }

    uint8_t NTUMonitor::GetCrossBusAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        return NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus, HamJet::Drivers::HWMap::CANPort::Cross );
    }

    void NTUMonitor::HandleNewParametersLoaded()
    {
        CANTerminator::Set( NTUMonitorParameters::CANTermination() );
    }

    bool NTUMonitor::CheckNodeRecordContent()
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

    HJTypes::Key32 NTUMonitor::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void NTUMonitor::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        NTUMonitorParameters::Init();

    }

}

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
