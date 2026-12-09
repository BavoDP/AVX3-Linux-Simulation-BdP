/// PCUBackupControl-v2-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "StatusLamp.h"
#include "PCUBackupControl.h"
#include "PCUBackupControlParameters.h"
#include "RecordedAddressesReporter.h"
#include "FaultMonitor.h"
#include "PCUbackupPowerMonitor.h"
#include "ErrorController.h"
#include "LeadershipManager.h"
#include "BackupNotificationController.h"
#include "BackupAvailabilityManager.h"
#include "FrameTunnelManager.h"
#include "BackupErrorControllerData.h"
#include "Generated/NetworkMap.h"

#include "HJDataLinkComms/NodeMonitor.h"

#include "HJIdentity/NodeIdentity.h"
#include "AVX3Population/PCUbackupV2Population.h"
#include "AVX3Calibration/PCUbackupV2Calibration.h"
#include "AVX3SystemTracking/GroupMemberNodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Collections/List.h"

#include "ISO11783Protocol/Protocol.h"
#include "ISO11783Comms/AddressClaimSTM.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Patterns/Functor.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Comms::Network;
using namespace HamJet::SystemAccess::AVX3;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


namespace AVX3
{
    // Class Implementation
    PCUBackupControl::PCUBackupControl() :
        LeaderNode( AVX3Types::Group::PropulsionLine, PCUBackupControlNodeRecord::Version, false,
                    AVX3Types::Group::Backup )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        PCUbackupV2Calibration::Init();
        PCUbackupV2Population::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ PCUbackupV2Calibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        PCUbackupPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN_BK, HWMap::OutputLED_RED_BK );

        // -----------------------------------------------------------------------------
        // Initialise RecordedAddresses request handler with our special function for getting
        // the Addresses of BIUs from our own AddressClaims on their behalf:
        static RecordedAddressesReporter::GetRecordedAddressesFunction getRecordedAddresses( &GetRecordedAddresses );
        RecordedAddressesReporter::Init( HWMap::CANPortCount, &getRecordedAddresses );
        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise GroupMemberNodeTracker with application type
        GroupMemberNodeTracker::Init( HamJet::Types::AVX3Types::AppType::PCUBackupControlNode );

        auto shouldSend = Function<bool>( [] () { return LeadershipManager::IsLeading( AVX3Types::Group::Backup ); } );
        const auto makeFaultCache = []() {
            return BackupFaultCache( HamJet::SystemAccess::AVX3::NodeTracker::Nodes(),
                                     HamJet::Characteristics::Identity::NodeIdentity::UnitGUID() );
        };
        static BackupErrorControllerData errorControllerData( shouldSend, makeFaultCache );
        ErrorController::Init( ErrorController::DataVector( errorControllerData ) );

        static BackupNotificationController backupNotificationController;

        // -----------------------------------------------------------------------------
        // Initialise Backup Availability Manager for managing the availability of Backup Inputs
        BackupAvailabilityManager::Init();
    }

    void PCUBackupControl::NetworkStackDependentInit()
    {
        // Special PCUBackupControl Initialisation:
        FrameTunnel* psystem0Tunnel = NetworkStack::FrameTunnel( FrameTunnelID::SystemNetwork0 );
        FrameTunnel* psystem1Tunnel = NetworkStack::FrameTunnel( FrameTunnelID::SystemNetwork1 );
        FrameTunnel* pbackupTunnel = NetworkStack::FrameTunnel( FrameTunnelID::BackupNetwork );

        FrameTunnelManager::Init( psystem0Tunnel, psystem1Tunnel, pbackupTunnel );
    }

    bool PCUBackupControl::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( PCUBackupControlNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( PCUBackupControlNodeRecord::BindingSection::
                       MaximumAreaCount <= SystemConstraints::MaximumAreas,
                       "Node record constraints exceed System Constraints" );

        static_assert( PCUBackupControlNodeRecord::BindingSection::
                       MaximumControlStationCount <= SystemConstraints::MaximumControlStations,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Binding
            // The bound PropulsionLine Design Reference should be the same as OUR Design Reference (we should be in the same unit, after all)
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( NodeDataManager::BindingDesignReference() == _nodeRecord.Binding.PropulsionLine.UnitDesignReference ),
                                           "Nonsense: Bound PropulsionLine GUID" );
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 PCUBackupControl::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void PCUBackupControl::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        PCUBackupControlParameters::Init();

    }

    PCUBackupControlNodeRecord::BindingSection& PCUBackupControl::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<PCUBackupControlNodeRecord, PCUBackupControlNodeRecord::BindingSection>();
    }

    PCUBackupControlNodeRecord::ConfigurationSection& PCUBackupControl::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<PCUBackupControlNodeRecord, PCUBackupControlNodeRecord::ConfigurationSection>();
    }

    PCUBackupControlNodeRecord::ParametersSection& PCUBackupControl::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<PCUBackupControlNodeRecord, PCUBackupControlNodeRecord::ParametersSection>();
    }

    PCUBackupControlNodeRecord::ContextSection& PCUBackupControl::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<PCUBackupControlNodeRecord, PCUBackupControlNodeRecord::ContextSection>();
    }

    bool PCUBackupControl::GetRecordedAddresses( HamJet::Drivers::HWMap::CANPort port,
                                                 uint8_t portIndex,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                 RecordedAddressesReporter::AddressArray& recordedAddresses,
                                                 uint8_t& recordedAddressesCount )
    {
        // Not used.
        (void) portIndex;

        bool canReply = false;

        recordedAddressesCount = 0;

        // PCUBackup - send the list of proxy addresses for nodes on the backup bus, claimed on the same network as the request came from.
        if ( port != HWMap::CANPort::Backup )
        {
            // Do nothing. PCUBackup can only report recorded addresses on the backup bus
        }
        else
        {
            List<ISO11783Protocol::NodeAddress>& claimedAddresses = AddressClaimSTM::ClaimedAddressesList();
            ISO11783Protocol::Address localAddress = NetworkService::Port( sourceNetwork )->LocalAddress();
            for ( uint32_t i = 0;
                  i < claimedAddresses.Count() && ( recordedAddressesCount < SystemConstraints::MaximumNodeAddressesPerBus );
                  i++ )
            {
                if ( ( *( claimedAddresses.Item( i ) ) ).NetworkID == sourceNetwork )
                {
                    ISO11783Protocol::Address address = ( *( claimedAddresses.Item( i ) ) ).Address;
                    if ( address != localAddress )
                    {
                        recordedAddresses[recordedAddressesCount++] = address;
                    }
                }
            }
            canReply = true;
        }
        return canReply;
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // PCUBackupControl node is always 2!
    return HamJet::Types::HJTypes::NodeNumber(2);
}
