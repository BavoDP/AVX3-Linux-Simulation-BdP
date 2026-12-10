/// Monitors the System Ring Bus and Extension Bus for expected units and raises
/// faults if they are not seen or if unexpected units are seen.
///

// Includes
#include "VCUControlUnitMonitor.h"
#include "VCUControl.h"
#include "Utilities.h"

#include "AVX3NodeRecords/VCUControlNodeRecord.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "AVX3Types/Types.h"

#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Comms::Network;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;

namespace AVX3
{
    // Local Data
    const BusStatus::GetAddressesFunction VCUControlUnitMonitor::_GetSystemRingBusAddresses( &VCUControl::GetSystemRingBusAddresses );
    const BusStatus::GetAddressesFunction VCUControlUnitMonitor::_GetExtensionBusAddresses( &VCUControl::GetExtensionBusAddresses );
    const BusStatus::FindNodeFunction VCUControlUnitMonitor::_FindNodeFunction( &HamJet::SystemAccess::AVX3::NodeTracker::Find );

    const VCUControlUnitMonitor::ExpectedSystemRingBusUnitTypes VCUControlUnitMonitor::_ExpectedSystemRingBusUnitTypes
    {
        UnitType::ACU, UnitType::DLU, UnitType::ESIU, UnitType::FFCU, UnitType::HJU,  UnitType::HRIU, UnitType::HTU,   UnitType::HWU,  UnitType::MBU,
        UnitType::MJU, UnitType::PCU, UnitType::SDU,  UnitType::SMJU, UnitType::SJU,  UnitType::VCU,  UnitType::VDRIU, UnitType::XCIU, UnitType::XIU,
    };
    // The VCU still sees all of the Propulsion Bus units attached to PCUs and the units (HRJUs) attached to HRIUs.
    // It needs to tolerate these, but doesn't explicitly expect them.
    // Note that the VCU will see any propulsion-line ESIUs on the RingBus, but we don't want to add ESIU to this list
    // otherwise the VCU wouldn't detect an unexpected ESIU on the RingBus. Instead, we're forced to add propulsion-line ESIUs
    // to the VCU's Expected Ring Bus Units list in the node record.
    const VCUControlUnitMonitor::ExtraAllowedSystemRingBusUnitTypes VCUControlUnitMonitor::_ExtraAllowedSystemRingBusUnitTypes
    {
        UnitType::JCU, UnitType::DPIU, UnitType::HRJU
    };

    BusStatus::ExpectedUnit VCUControlUnitMonitor::_expectedSystemRingBusUnits[_MaximumSystemRingBusUnits];
    BusStatus::IgnoredUnit VCUControlUnitMonitor::_ignoredSystemRingBusUnits[_MaximumIgnoredSystemRingBusUnits];
    BusStatus VCUControlUnitMonitor::_systemRingBusStatus( _GetSystemRingBusAddresses,
                                                           _FindNodeFunction,
                                                           NetworkPortID::SystemNetwork0,
                                                           _ExpectedSystemRingBusUnitTypes,
                                                           true,
                                                           &_ExtraAllowedSystemRingBusUnitTypes );

    const VCUControlUnitMonitor::ExpectedExtensionBusUnitTypes VCUControlUnitMonitor::_ExpectedExtensionBusUnitTypes{ UnitType::NTU };
    // The VCU still sees all of the Cross Bus units attached to NTUs on the Extension Bus.
    // It needs to tolerate these, but doesn't explicitly expect them.
    const VCUControlUnitMonitor::ExtraAllowedExtensionBusUnitTypes VCUControlUnitMonitor::_ExtraAllowedExtensionBusUnitTypes
    {
        UnitType::ACU, UnitType::DLU, UnitType::ESIU, UnitType::FFCU, UnitType::HJU,  UnitType::HRIU,  UnitType::HRJU, UnitType::HTU, UnitType::HWU,
        UnitType::MBU, UnitType::MJU, UnitType::SDU,  UnitType::SMJU, UnitType::SJU,  UnitType::VDRIU, UnitType::XCIU, UnitType::XIU
    };

    BusStatus::ExpectedUnit VCUControlUnitMonitor::_expectedExtensionBusUnits[_MaximumExtensionBusUnits];
    BusStatus VCUControlUnitMonitor::_extensionBusStatus( _GetExtensionBusAddresses,
                                                          _FindNodeFunction,
                                                          NetworkPortID::SystemNetwork0,
                                                          _ExpectedExtensionBusUnitTypes,
                                                          true,
                                                          &_ExtraAllowedExtensionBusUnitTypes );

    uint32_t VCUControlUnitMonitor::_announcementCycle( 0 );

    // Class Implementation
    void VCUControlUnitMonitor::HandleNewNodeRecordLoaded()
    {
        using HamJet::Models::SystemModels::AVX3::SystemConstraints;
        static_assert( _MaximumSystemRingBusUnits == VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::MaximumExpectedUnitCount +
                                                     SystemConstraints::MaximumPCUs + 1,
                       "Mismatch between VCUControlUnitMonitor and VCUControl Node Record!" );
        static_assert( _MaximumIgnoredSystemRingBusUnits == VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection::MaximumIgnoredUnitCount,
                       "Mismatch between VCUControlUnitMonitor and VCUControl Node Record!");
        static_assert( _MaximumExtensionBusUnits == VCUControlNodeRecord::BindingSection::MaximumLocalRemoteNetworkExtenderCount,
                       "Mismatch between VCUControlUnitMonitor and VCUControl Node Record!");

        if ( VCUControl::NodeRecordExists() )
        {
            uint_fast8_t expectedSystemRingBusUnitCount;
            // Set-up expected Units for System Ring Bus. We can hard-code the Unit Types for PCUs but not the others.
            for ( expectedSystemRingBusUnitCount = 0; expectedSystemRingBusUnitCount < VCUControl::SystemRingBusCrossSegmentUnits().ExpectedUnitCount; expectedSystemRingBusUnitCount++ )
            {
                _expectedSystemRingBusUnits[expectedSystemRingBusUnitCount] =
                {
                    VCUControl::SystemRingBusCrossSegmentUnits().ExpectedUnit[expectedSystemRingBusUnitCount].UnitType,
                    NodeDataManager::MapToUnitGUID( VCUControl::SystemRingBusCrossSegmentUnits().ExpectedUnit[expectedSystemRingBusUnitCount].UnitDesignReference ),
                    VCUControl::SystemRingBusCrossSegmentUnits().ExpectedUnit[expectedSystemRingBusUnitCount].SystemContext
                };
            }
            for ( uint_fast8_t i = 0; i < VCUControl::Binding().PropulsionLineCount; i++, expectedSystemRingBusUnitCount++ )
            {
                _expectedSystemRingBusUnits[expectedSystemRingBusUnitCount] =
                {
                    UnitType::PCU,
                    NodeDataManager::MapToUnitGUID( VCUControl::Binding().PropulsionLine[i].PropulsionController.UnitDesignReference ),
                    Utilities::ConvertToSystemContext( VCUControl::Binding().PropulsionLine[i].PropulsionController.Location )
                };
            }
            // And the Peer VCU:
            _expectedSystemRingBusUnits[expectedSystemRingBusUnitCount] =
            {
                UnitType::VCU,
                NodeDataManager::MapToUnitGUID( VCUControl::Binding().PeerRemoteController.UnitDesignReference ),
                SystemContext::None
            };
            expectedSystemRingBusUnitCount++;

            uint_fast8_t ignoredSystemRingBusUnitCount;
            for ( ignoredSystemRingBusUnitCount = 0; ignoredSystemRingBusUnitCount < VCUControl::SystemRingBusCrossSegmentUnits().IgnoredUnitCount; ignoredSystemRingBusUnitCount++ )
            {
                _ignoredSystemRingBusUnits[ignoredSystemRingBusUnitCount] =
                {
                    NodeDataManager::MapToUnitGUID( VCUControl::SystemRingBusCrossSegmentUnits().IgnoredUnit[ignoredSystemRingBusUnitCount].UnitDesignReference ),
                };
            }

            _systemRingBusStatus.Configure( _expectedSystemRingBusUnits, expectedSystemRingBusUnitCount, NetworkContext::Ring, _ignoredSystemRingBusUnits, ignoredSystemRingBusUnitCount  );
            for ( uint_fast8_t i = expectedSystemRingBusUnitCount; i < _MaximumSystemRingBusUnits; i++ )
            {
                _expectedSystemRingBusUnits[i].Clear();
            }
            for ( uint_fast8_t i = ignoredSystemRingBusUnitCount; i < _MaximumIgnoredSystemRingBusUnits; i++ )
            {
                _ignoredSystemRingBusUnits[i].Clear();
            }

            // Set-up expected Units for Extension Bus. Note that only NTUs (with no System Context) are expected,
            // so we can hard-code the UnitType and Context here:
            for ( expectedSystemRingBusUnitCount = 0; expectedSystemRingBusUnitCount < VCUControl::Binding().LocalRemoteNetworkExtenderCount; expectedSystemRingBusUnitCount++ )
            {
                _expectedExtensionBusUnits[expectedSystemRingBusUnitCount] =
                {
                    UnitType::NTU,
                    NodeDataManager::MapToUnitGUID( VCUControl::Binding().LocalRemoteNetworkExtender[expectedSystemRingBusUnitCount].UnitDesignReference ),
                    SystemContext::None
                };
            }
            _extensionBusStatus.Configure( _expectedExtensionBusUnits, expectedSystemRingBusUnitCount, NetworkContext::Extension );
            for ( uint_fast8_t i = expectedSystemRingBusUnitCount; i < _MaximumExtensionBusUnits; i++ )
            {
                _expectedExtensionBusUnits[i].Clear();
            }
        }
    }


    void VCUControlUnitMonitor::UpdateExpectedUnitStatus()
    {
        _systemRingBusStatus.Update();
        _extensionBusStatus.Update();
    }

    void VCUControlUnitMonitor::StartNextAnnouncementCycle()
    {
        _announcementCycle = 0;
    }

    void VCUControlUnitMonitor::AnnounceNextNotOKUnit()
    {
        // We can't assume that the BusStatus won't have changed during an announcement cycle.
        // However, we can assume that any changes will eventually stabilise so after a few cycles we
        // should have correctly reported everything we need to.
        uint32_t systemRingNotOKUnitCount = _systemRingBusStatus.NotOKUnitCount();
        uint32_t extensionNotOKUnitCount = _extensionBusStatus.NotOKUnitCount();
        uint32_t notOKUnitCount = systemRingNotOKUnitCount + extensionNotOKUnitCount;
        if ( _announcementCycle < notOKUnitCount )
        {
            AVX3Protocol::UnitStatus* pmessage = nullptr;
            if ( _announcementCycle < systemRingNotOKUnitCount )
            {
                pmessage = &( _systemRingBusStatus.NotOKUnitStatus( _announcementCycle ) );
            }
            else
            {
                uint32_t extensionCycle = ( _announcementCycle - systemRingNotOKUnitCount );
                if ( extensionCycle < extensionNotOKUnitCount )
                {
                    pmessage = &( _extensionBusStatus.NotOKUnitStatus( extensionCycle ) );
                }
            }

            if ( pmessage != nullptr )
            {
                // Loopback to update the System Model in our Node
                static_assert( NetworkService::LoopbackIsSupported( AVX3Protocol::PGNUnitStatus, AVX3Protocol::UnitStatus::MaxEncodedSize ),
                               "Loopback not supported for Unit Status!" );
                NetworkService::Loopback( *pmessage );
                // Send to everybody else
                NetworkService::Send( pmessage );
            }
            _announcementCycle++;
        }
        else
        {
            // Wait for the next announcement cycle
        }
    }
}
