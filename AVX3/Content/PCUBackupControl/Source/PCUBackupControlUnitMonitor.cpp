/// Monitors the Backup Bus for expected units and raises faults if they
/// are not seen or if unexpected units are seen.
///
/// @file PCUBackupControlUnitMonitor.cpp
/// @date 22/02/2017
///

// Includes
#include "PCUBackupControlUnitMonitor.h"
#include "PCUBackupControl.h"
#include "FrameTunnelManager.h"
#include "Utilities.h"
#include "BackupIndex.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "AVX3NodeRecords/PCUBackupControlNodeRecord.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "AVX3Types/Types.h"

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJHAL/HAL.h"

#include "HJNetworkComms/NetworkStack.h"

#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::SystemModels::AVX3;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;

namespace AVX3
{
    // Local Data
    const BusStatus::GetAddressesFunction PCUBackupControlUnitMonitor::_GetBackupBusAddressesFunction
        ( &PCUBackupControlUnitMonitor::GetBackupBusAddresses );
    const BusStatus::FindNodeFunction PCUBackupControlUnitMonitor::_FindNodeFunction( &HamJet::SystemAccess::AVX3::NodeTracker::Find );

    const BusStatus::ExpectedUnitTypeFixedSizeArray<1> PCUBackupControlUnitMonitor::_ExpectedBackupBusUnitTypes{ AVX3Types::UnitType::BIU };
    BusStatus::ExpectedUnit PCUBackupControlUnitMonitor::_expectedBackupBusUnits[_MaximumBackupBusUnits];
    BusStatus PCUBackupControlUnitMonitor::_backupBusStatus( _GetBackupBusAddressesFunction,
                                                             _FindNodeFunction,
                                                             NetworkPortID::BackupNetwork,
                                                             _ExpectedBackupBusUnitTypes,
                                                             false );

    uint32_t PCUBackupControlUnitMonitor::_announcementCycle( 0 );

    // Class Implementation
    void PCUBackupControlUnitMonitor::HandleNewNodeRecordLoaded()
    {
        if ( PCUBackupControl::NodeRecordExists() )
        {
            NetworkContext context = Utilities::ConvertToNetworkContext( PCUBackupControl::Context().Local.Location );
            // Setup expected units for Backup Bus. Note that only BIUs are expected, so we can hard-code the UnitType here.
            // We also know the System Context from the Global Control Station Index that the BackupControlSet belongs to.
            uint_fast8_t count = 0;
            for ( count = 0; count < PCUBackupControl::Binding().ControlStationCount; count++ )
            {
                _expectedBackupBusUnits[count] =
                {
                    UnitType::BIU,
                    NodeDataManager::MapToUnitGUID( PCUBackupControl::Binding().ControlStation[count].BackupControlSet.UnitDesignReference ),
                    Utilities::ConvertGlobalControlStationIndexToSystemContext( count )
                };
            }
            _backupBusStatus.Configure( _expectedBackupBusUnits, count, context );
            // Fill in the blanks
            for ( ; count < NUM_ELEMS( _expectedBackupBusUnits ); count++ )
            {
                _expectedBackupBusUnits[count].Clear();
            }
        }

    }


    void PCUBackupControlUnitMonitor::UpdateExpectedUnitStatus()
    {
        _backupBusStatus.Update();

    }

    void PCUBackupControlUnitMonitor::StartNextAnnouncementCycle()
    {
        _announcementCycle = 0;
    }

    void PCUBackupControlUnitMonitor::AnnounceNextNotOKUnit()
    {
        // We can't assume that the BusStatus won't have changed during an announcement cycle.
        // However, we can assume that any changes will eventually stabilise so after a few cycles we
        // should have correctly reported everything we need to.
        uint32_t notOKUnitCount = _backupBusStatus.NotOKUnitCount();
        if ( _announcementCycle < notOKUnitCount )
        {
            NetworkService::Send( &( _backupBusStatus.NotOKUnitStatus( _announcementCycle++ ) ) );
        }
        else
        {
            // Wait for the next announcement cycle
        }
    }

    uint8_t PCUBackupControlUnitMonitor::GetBackupBusAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        NetworkPortReference backupNetwork = NetworkStack::NetworkReference( NetworkPortID::BackupNetwork );
        uint8_t recordedAddressesCount = 0;

        List<HamJet::Comms::Network::AddressProxy>& addressProxyList = FrameTunnelManager::Network0Tunnel()->AddressProxyList();

        for ( uint32_t i = 0; ( i < addressProxyList.Count() && ( recordedAddressesCount < SystemConstraints::MaximumNodeAddressesPerBus ) ); i++ )
        {
            if ( ( *( addressProxyList.Item( i ) ) ).OriginalNetwork() == backupNetwork )
            {
                recordedAddresses[recordedAddressesCount] = ( *( addressProxyList.Item( i ) ) ).OriginalAddress();
                recordedAddressesCount++;
            }
        }

        return recordedAddressesCount;
    }
}
