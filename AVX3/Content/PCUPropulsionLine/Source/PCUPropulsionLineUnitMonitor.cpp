/// Monitors the PropulsionLine and Local Buses for expected units and raises faults if they
/// are not seen or if unexpected units are seen.
///
/// @file PCUPropulsionLineUnitMonitor.cpp
/// @date 22/02/2017
///

// Includes
#include "PCUPropulsionLineUnitMonitor.h"
#include "PCUPropulsionLine.h"
#include "Utilities.h"
#include "Context.h"

#include "AVX3NodeRecords/PCUPropulsionLineNodeRecord.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "AVX3Types/Types.h"

#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/List.h"

#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Comms::Network;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;

namespace AVX3
{
    // Local Data
    const BusStatus::GetAddressesFunction PCUPropulsionLineUnitMonitor::_GetPropulsionLineBusAddressesFunction
        ( &PCUPropulsionLine::GetPropulsionLineBusAddresses );
    const BusStatus::GetAddressesFunction PCUPropulsionLineUnitMonitor::_GetLocalBusAddressesFunction( &PCUPropulsionLine::GetLocalBusAddresses );
    const BusStatus::FindNodeFunction PCUPropulsionLineUnitMonitor::_FindNodeFunction( &HamJet::SystemAccess::AVX3::NodeTracker::Find );

    const BusStatus::ExpectedUnitTypeFixedSizeArray<4> PCUPropulsionLineUnitMonitor::_ExpectedPropulsionLineBusUnitTypes
    {
        UnitType::JCU, UnitType::ESIU, UnitType::PCXU, UnitType::DPIU
    };
    BusStatus::ExpectedUnit PCUPropulsionLineUnitMonitor::_expectedPropulsionLineBusUnits[_MaximumPropulsionLineBusUnits];

    BusStatus PCUPropulsionLineUnitMonitor::_propulsionLineBusStatus( _GetPropulsionLineBusAddressesFunction,
                                                                      _FindNodeFunction,
                                                                      NetworkPortID::SystemNetwork0,
                                                                      _ExpectedPropulsionLineBusUnitTypes,
                                                                      true );

    const BusStatus::ExpectedUnitTypeFixedSizeArray<1> PCUPropulsionLineUnitMonitor::_ExpectedLocalBusUnitTypes{ UnitType::LCU };
    BusStatus::ExpectedUnit PCUPropulsionLineUnitMonitor::_expectedLocalBusUnits[_MaximumLocalBusUnits];

    BusStatus PCUPropulsionLineUnitMonitor::_localBusStatus( _GetLocalBusAddressesFunction,
                                                             _FindNodeFunction,
                                                             NetworkPortID::SystemNetwork0,
                                                             _ExpectedLocalBusUnitTypes,
                                                             true );

    uint32_t PCUPropulsionLineUnitMonitor::_announcementCycle( 0 );

    // Class Implementation
    void PCUPropulsionLineUnitMonitor::HandleNewNodeRecordLoaded()
    {
        if ( PCUPropulsionLine::NodeRecordExists() )
        {
            // All units we monitor have the same Network and System Contexts: The Location of this PropulsionLine
            const HJTypes::PropulsionLineLocation location = PCUPropulsionLine::Context().Local.Location;
            const NetworkContext networkContext = Utilities::ConvertToNetworkContext( location );
            const SystemContext systemContext = Utilities::ConvertToSystemContext( location );
            // Setup expected units for Propulsion Line Bus. Unlike VCU/CCUControlUnitMonitor, we don't have
            // expected units from Node Record. We need to construct the list here base on what functions are fitted.
            // Note that currently the function provider unit types are unique ( JetController-JCU, ElectricMachineInterface-ESIU, etc. ),
            // so we can hard-code the UnitType here when we make the entry...
            auto& bindingModel = PCUPropulsionLine::Binding();
            uint_fast8_t count = 0;
            // Add JCUs
            if ( bindingModel.JetControllerIsFitted && IsInRange( bindingModel.JetController.SteeringBearingUnitDesignReference ) )
            {
                _expectedPropulsionLineBusUnits[count++] =
                {
                    UnitType::JCU,
                    NodeDataManager::MapToUnitGUID( bindingModel.JetController.SteeringBearingUnitDesignReference),
                    systemContext
                };
                if ( IsInRange( bindingModel.JetController.ReverseHydraulicUnitDesignReference ) &&
                     ( bindingModel.JetController.ReverseHydraulicUnitDesignReference != bindingModel.JetController.SteeringBearingUnitDesignReference) )
                {
                    _expectedPropulsionLineBusUnits[count++] =
                    {
                        UnitType::JCU,
                        NodeDataManager::MapToUnitGUID( bindingModel.JetController.ReverseHydraulicUnitDesignReference),
                        systemContext
                    };
                }
            }
            // Add any ESIUs that we are told are on our Propulsion-Line bus
            if ( bindingModel.ElectricMachineInterfaceIsFitted )
            {
                const auto& electricMachineInterface = bindingModel.ElectricMachineInterface;
                if ( electricMachineInterface.IsOnLocalPropulsionLineBus && IsInRange( electricMachineInterface.UnitDesignReference ) )
                {
                    _expectedPropulsionLineBusUnits[count++] =
                    {
                        UnitType::ESIU,
                        NodeDataManager::MapToUnitGUID( electricMachineInterface.UnitDesignReference ),
                        systemContext
                    };
                }
            }
            // Add any PCXUs that we are told are on our Propulsion-Line bus
            if ( bindingModel.IOExpanderIsFitted )
            {
                const auto& ioExpander = bindingModel.IOExpander;
                if ( IsInRange( ioExpander.UnitDesignReference ) )
                {
                    _expectedPropulsionLineBusUnits[count++] =
                    {
                        UnitType::PCXU,
                        NodeDataManager::MapToUnitGUID( ioExpander.UnitDesignReference ),
                        systemContext
                    };
                }
            }
            // Add any DPIUs that we are told are on our Propulsion-Line bus
            for ( uint_fast8_t i = 0; i < bindingModel.DirectPropulsionControllerCount; i++ )
            {
                const auto& dpi = bindingModel.DirectPropulsionController[i];
                if ( IsInRange( dpi.UnitDesignReference ) )
                {
                    _expectedPropulsionLineBusUnits[count++] =
                    {
                        UnitType::DPIU,
                        NodeDataManager::MapToUnitGUID( dpi.UnitDesignReference ),
                        systemContext
                    };
                }
            }
            // PENDING: Add support HERE for other PropulsionLine Bus Units (such as EGIU, etc)
            _propulsionLineBusStatus.Configure( _expectedPropulsionLineBusUnits, count, networkContext );
            // Fill in the blanks
            for ( ; count < NUM_ELEMS( _expectedPropulsionLineBusUnits ); count++ )
            {
                _expectedPropulsionLineBusUnits[count].Clear();
            }

            // Setup expected units for Local Bus. Note that only LCUs are expected, so we can hard-code it the UnitType here
            count = 0;
            if ( bindingModel.LocalControllerIsFitted && IsInRange( bindingModel.LocalController.UnitDesignReference ) )
            {
                _expectedLocalBusUnits[count++] =
                {
                    UnitType::LCU,
                    NodeDataManager::MapToUnitGUID( bindingModel.LocalController.UnitDesignReference ),
                    systemContext
                };
            }
            _localBusStatus.Configure( _expectedLocalBusUnits, count, networkContext );
            // Fill in the blanks
            for ( ; count < NUM_ELEMS( _expectedLocalBusUnits ); count++ )
            {
                _expectedLocalBusUnits[count].Clear();
            }
        }

    }

    void PCUPropulsionLineUnitMonitor::UpdateExpectedUnitStatus()
    {
        _propulsionLineBusStatus.Update();
        _localBusStatus.Update();

    }

    void PCUPropulsionLineUnitMonitor::StartNextAnnouncementCycle()
    {
        _announcementCycle = 0;
    }

    void PCUPropulsionLineUnitMonitor::AnnounceNextNotOKUnit()
    {
        // We can't assume that the BusStatus won't have changed during an announcement cycle.
        // However, we can assume that any changes will eventually stabilise so after a few cycles we
        // should have correctly reported everything we need to.
        uint32_t propulsionLineNotOKUnitCount = _propulsionLineBusStatus.NotOKUnitCount();
        uint32_t localNotOKUnitCount = _localBusStatus.NotOKUnitCount();
        uint32_t notOKUnitCount = propulsionLineNotOKUnitCount + localNotOKUnitCount;
        if ( _announcementCycle < notOKUnitCount )
        {
            if ( _announcementCycle < propulsionLineNotOKUnitCount )
            {
                NetworkService::Send( &( _propulsionLineBusStatus.NotOKUnitStatus( _announcementCycle ) ) );
            }
            else
            {
                uint32_t localCycle = ( _announcementCycle - propulsionLineNotOKUnitCount );
                if ( localCycle < localNotOKUnitCount )
                {
                    NetworkService::Send( &( _localBusStatus.NotOKUnitStatus( localCycle ) ) );
                }
            }
            _announcementCycle++;
        }
        else
        {
            // Wait for the next announcement cycle
        }
    }
}
