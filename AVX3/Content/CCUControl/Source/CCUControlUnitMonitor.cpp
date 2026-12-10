/// Monitors the Cross Bus for expected units and raises faults if they
/// are not seen or if unexpected units are seen.
///

// Includes
#include "CCUControlUnitMonitor.h"
#include "CCUControl.h"
#include "Utilities.h"
#include "LeadershipManager.h"

#include "AVX3NodeRecords/CCUControlNodeRecord.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "AVX3Types/Types.h"

#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Comms::Network;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;

namespace AVX3
{
    // Local Data
    const BusStatus::GetAddressesFunction CCUControlUnitMonitor::_GetCrossBusAddressesFunction( &CCUControl::GetCrossBusAddresses );
    const BusStatus::FindNodeFunction CCUControlUnitMonitor::_FindNodeFunction( &HamJet::SystemAccess::AVX3::NodeTracker::Find );

    const CCUControlUnitMonitor::ExpectedCrossBusUnitTypes CCUControlUnitMonitor::_ExpectedCrossBusUnitTypes
    {
        // PENDING: FiFi: Add FFCU???
        UnitType::ACU, UnitType::DLU, UnitType::ESIU, UnitType::HJU, UnitType::HRIU,
        UnitType::HTU, UnitType::HWU, UnitType::MBU, UnitType::MJU, UnitType::SDU,
        UnitType::SMJU, UnitType::SJU, UnitType::VDRIU, UnitType::XCIU, UnitType::XIU,
        UnitType::CCU
    };

    const CCUControlUnitMonitor::ExtraAllowedSystemRingBusUnitTypes CCUControlUnitMonitor::_ExtraAllowedSystemRingBusUnitTypes
    {
        UnitType::HRJU
    };

    BusStatus::ExpectedUnit CCUControlUnitMonitor::_expectedCrossBusUnits[_MaximumBridgedRingBusUnits];
    // Note: Reported as in RingBus Network Context
    BusStatus CCUControlUnitMonitor::_crossBusStatus( _GetCrossBusAddressesFunction,
                                                      _FindNodeFunction,
                                                      NetworkPortID::SystemNetwork0,
                                                      _ExpectedCrossBusUnitTypes,
                                                      false,
                                                      &_ExtraAllowedSystemRingBusUnitTypes );

    uint32_t CCUControlUnitMonitor::_announcementCycle( 0 );

    // Class Implementation
    void CCUControlUnitMonitor::HandleNewNodeRecordLoaded()
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "HandleNewNodeRecordLoaded" );

        if ( AVX3::Node::NodeRecordExists() )
        {
            static_assert( _MaximumBridgedRingBusUnits == ( CCUControlNodeRecord::ExpectedUnitsSection::MaximumUnitCount +
                                                            CCUControlNodeRecord::ExpectedUnitsSection::MaximumUnitExtendedCount +
                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumCCUs ),
                           "Maximum BridgeRing Bus units does not match node record maximum unit count" );

            uint_fast8_t count = 0;
            const uint_fast8_t expectedCrossBusUnitCount = CCUControl::ExpectedCrossBusUnits().UnitCount;
            // Setup expected Units for Cross Ring Bus.
            for ( count = 0; count < ( expectedCrossBusUnitCount + CCUControl::ExpectedCrossBusUnits().UnitExtendedCount ); count++ )
            {
                if ( count < expectedCrossBusUnitCount )
                {
                    _expectedCrossBusUnits[count] =
                    {
                        CCUControl::ExpectedCrossBusUnits().Unit[count].UnitType,
                        NodeDataManager::MapToUnitGUID( CCUControl::ExpectedCrossBusUnits().Unit[count].UnitDesignReference ),
                        CCUControl::ExpectedCrossBusUnits().Unit[count].SystemContext
                    };
                }
                else
                {
                    _expectedCrossBusUnits[count] =
                    {
                        CCUControl::ExpectedCrossBusUnits().UnitExtended[count - expectedCrossBusUnitCount].UnitType,
                        NodeDataManager::MapToUnitGUID( CCUControl::ExpectedCrossBusUnits().UnitExtended[count - expectedCrossBusUnitCount].UnitDesignReference ),
                        CCUControl::ExpectedCrossBusUnits().UnitExtended[count - expectedCrossBusUnitCount].SystemContext
                    };
                }
            }

            // And the Peer Remote Controller (if there is any):
            // Current design is we have maximum number of 2 Remote Controllers in a system.
            if ( CCUControl::Binding().PeerRemoteControllerIsFitted )
            {
                _expectedCrossBusUnits[count] =
                {
                    UnitType::CCU,
                    NodeDataManager::MapToUnitGUID( CCUControl::Binding().PeerRemoteController.UnitDesignReference ),
                    SystemContext::None
                };
                count++;
            }

            _crossBusStatus.Configure( _expectedCrossBusUnits, count, NetworkContext::Ring );
            for ( uint_fast8_t i = count; i < _MaximumBridgedRingBusUnits; i++ )
            {
                _expectedCrossBusUnits[i].Clear();
            }
        }

    }

    void CCUControlUnitMonitor::UpdateExpectedUnitStatus()
    {
        _crossBusStatus.Update();
    }

    void CCUControlUnitMonitor::StartNextAnnouncementCycle()
    {
        _announcementCycle = 0;
    }

    void CCUControlUnitMonitor::AnnounceNextNotOKUnit()
    {
        // This is to mimic the double VCUControl node behaviour.
        // PENDING(AVXExpress > 2): more work is needed for >2 propulsion lines for AVXExpress.
        if ( LeadershipManager::IsLeadingMainOrLocalGroup() )
        {
            // We can't assume that the BusStatus won't have changed during an announcement cycle.
            // However, we can assume that any changes will eventually stabilise so after a few cycles we
            // should have correctly reported everything we need to.
            uint32_t notOKUnitCount = _crossBusStatus.NotOKUnitCount();
            if ( _announcementCycle < notOKUnitCount )
            {
                auto* pmessage = &( _crossBusStatus.NotOKUnitStatus( _announcementCycle++ ) );

                // Loopback to update the System Model in our Node
                static_assert( NetworkService::LoopbackIsSupported( HamJet::Protocols::AVX3Protocol::PGNUnitStatus,
                                                                    HamJet::Protocols::AVX3Protocol::UnitStatus::MaxEncodedSize ),
                                                                    "Loopback not supported for Unit Status!" );
                NetworkService::Loopback( *pmessage );

                NetworkService::Send( pmessage );
            }
            else
            {
                // Wait for the next announcement cycle
            }
        }
    }

}
