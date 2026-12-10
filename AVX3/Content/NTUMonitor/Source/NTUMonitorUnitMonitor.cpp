/// Monitors the Cross Bus for expected units and raises faults if they
/// are not seen or if unexpected units are seen.
///
/// @file NTUMonitorUnitMonitor.cpp
/// @date 22/02/2017
///

// Includes
#include "NTUMonitorUnitMonitor.h"
#include "NTUMonitor.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJNetworkComms/NetworkService.h"

#include "HJHAL/HAL.h"

#include "HJDataUtilities/DataHelpers.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Comms::Network;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;

namespace AVX3
{
    // Local Data
    const BusStatus::GetAddressesFunction NTUMonitorUnitMonitor::_GetCrossBusAddressesFunction( &NTUMonitor::GetCrossBusAddresses );
    const BusStatus::FindNodeFunction NTUMonitorUnitMonitor::_FindNodeFunction( &HamJet::SystemAccess::AVX3::NodeTracker::Find );
    const BusStatus::ExpectedUnitTypeFixedSizeArray<16> NTUMonitorUnitMonitor::_ExpectedCrossBusUnitTypes
    {
        UnitType::ACU, UnitType::DLU, UnitType::ESIU, UnitType::FFCU, UnitType::HJU,  UnitType::HRIU, UnitType::HTU, UnitType::HWU,
        UnitType::MBU, UnitType::MJU, UnitType::SDU,  UnitType::SMJU, UnitType::SJU,  UnitType::XCIU, UnitType::XIU, UnitType::VDRIU
    };

    BusStatus::ExpectedUnit NTUMonitorUnitMonitor::_expectedCrossBusUnits[NTUMonitorNodeRecord::ExpectedUnitsSection::MaximumUnitCount];
    BusStatus NTUMonitorUnitMonitor::_crossBusStatus( _GetCrossBusAddressesFunction,
                                                      _FindNodeFunction,
                                                      NetworkPortID::SystemNetwork,
                                                      _ExpectedCrossBusUnitTypes,
                                                      false );

    uint32_t NTUMonitorUnitMonitor::_announcementCycle( 0 );

    // Class Implementation
    void NTUMonitorUnitMonitor::HandleNewNodeRecordLoaded()
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "HandleNewNodeRecordLoaded" );

        if ( NTUMonitor::NodeRecordExists() )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Node Record EXISTS" );

            // Setup expected units for Cross Bus.
            for ( uint32_t i = 0; i < NTUMonitor::ExpectedUnits().MaximumUnitCount; i++ )
            {
                if ( i < NTUMonitor::ExpectedUnits().UnitCount )
                {
                    _expectedCrossBusUnits[i] =
                    {
                        NTUMonitor::ExpectedUnits().Unit[i].UnitType,
                        NodeDataManager::MapToUnitGUID( NTUMonitor::ExpectedUnits().Unit[i].UnitDesignReference ),
                        NTUMonitor::ExpectedUnits().Unit[i].SystemContext
                    };
                }
                else
                {
                    _expectedCrossBusUnits[i].Clear();
                }
                _expectedCrossBusUnits[i].pUnit = nullptr;
            }

            _crossBusStatus.Configure( _expectedCrossBusUnits, NTUMonitor::ExpectedUnits().UnitCount,
                                       NTUMonitor::Context().Local.NetworkContext );
        }

    }

    void NTUMonitorUnitMonitor::UpdateExpectedUnitStatus()
    {
        _crossBusStatus.Update();
    }

    void NTUMonitorUnitMonitor::StartNextAnnouncementCycle()
    {
        _announcementCycle = 0;
    }

    void NTUMonitorUnitMonitor::AnnounceNextNotOKUnit()
    {
        // We can't assume that the BusStatus won't have changed during an announcement cycle.
        // However, we can assume that any changes will eventually stabilise so after a few cycles we
        // should have correctly reported everything we need to.
        uint32_t notOKUnitCount = _crossBusStatus.NotOKUnitCount();
        if ( _announcementCycle < notOKUnitCount )
        {
            NetworkService::Send( &( _crossBusStatus.NotOKUnitStatus( _announcementCycle++ ) ) );
        }
        else
        {
            // Wait for the next announcement cycle
        }
    }
}
