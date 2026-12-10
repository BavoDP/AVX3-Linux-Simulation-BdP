/// Monitors the Vessel Controller to determine the Unit Replacement Status of the function provider.
/// Reports this state when Requested.
/// NOTE: Currently supports single CCU replacement ONLY!
///

// Includes
#include "VesselControllerReplacementMonitor.h"
#include "SDUSupport.h"
#include "Generated/NetworkMap.h"

#include "VesselIdentityManager.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "AVX3NodeDataStore/NodeDataStorage.h"

#include "AVX3Types/Types.h"
#include "MembershipManager.h"

#include "HJNetworkComms/NetworkService.h"

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Comms::Network;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Protocols;

using HamJet::Repositories::System::AVX3Node::NodeDataManager;
using HamJet::Repositories::System::AVX3Node::NodeDataStorage;

namespace AVX3
{
    // Local Data
    /// NOTE: Currently supports single CCU replacement ONLY!
    const BusStatus::GetAddressesFunction VesselControllerReplacementMonitor::_GetVesselControllerAddressesFunction( &SDUSupport::GetCCUControlAddresses );
    const BusStatus::FindNodeFunction VesselControllerReplacementMonitor::_FindNodeFunction( &HamJet::SystemAccess::AVX3::NodeTracker::Find );

    const VesselControllerReplacementMonitor::ExpectedCrossBusUnitTypes VesselControllerReplacementMonitor::_ExpectedCrossBusUnitTypes
    {
        /// NOTE: Currently supports single CCU replacement ONLY!
        UnitType::CCU
    };

    BusStatus::ExpectedUnit VesselControllerReplacementMonitor::_expectedVesselControllers[VesselControllerReplacementMonitor::_MaximumMonitoredVesselControllerCount];
    // Note: Reported as in RingBus Network Context
    BusStatus VesselControllerReplacementMonitor::_crossBusStatus( _GetVesselControllerAddressesFunction,
                                                                   _FindNodeFunction,
                                                                   NetworkPortID::SystemNetwork0,
                                                                   _ExpectedCrossBusUnitTypes,
                                                                   false );

    AVX3Protocol::UnitReplacementStatus VesselControllerReplacementMonitor::_unitReplacementStatus;
    AVX3Protocol::MissingUnitList VesselControllerReplacementMonitor::_missingUnitList;
    AVX3Protocol::UnexpectedUnitList VesselControllerReplacementMonitor::_unexpectedUnitList;
    AVX3Protocol::UnitReplacementConfirmationList VesselControllerReplacementMonitor::_confirmationList;

    bool VesselControllerReplacementMonitor::_enabled( false );
    HJTypes::Key32 VesselControllerReplacementMonitor::_ourLeaderKey( HJTypes::Key32::None );

    void VesselControllerReplacementMonitor::SetEnabled( HJTypes::Discrete unitReplacementDataIsOK )
    {
        bool enabled = ( IsValid( unitReplacementDataIsOK ) &&
                         ( unitReplacementDataIsOK != HJTypes::Discrete::NotFitted ) );

        if ( enabled != _enabled )
        {
            _enabled = enabled;
            Init();
        }
    }

    // Class Implementation
    void VesselControllerReplacementMonitor::Init()
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( __FUNCTION__ );
        _ourLeaderKey = HJTypes::Key32::None;

        HJTypes::Key32 ccuKey( HJTypes::Key32::None );
        HJTypes::GUID28 ccuGUID( HJTypes::GUID28::None );
        bool oneAndOnlyOneCCU = true;
        if ( _enabled )
        {
            // Find the one and only one CCU from our local NodeDataStorage
            HJTypes::GUID28 leaderGUID;
            HJTypes::NodeNumber leaderNodeNumber;
            MemberMap memberMap;
            uint32_t memberMapLength;
            if ( NodeDataStorage::RetrieveNextMemberMap( HJTypes::GUID28::None, HJTypes::NodeNumber::Invalid,
                                                         leaderGUID, leaderNodeNumber, MemberMap::MaxMemberMapLength,
                                                         (uint8_t*) &memberMap, &memberMapLength ) == ErrorNo::ErrorOK )
            {
                NodeRecord nodeRecord;
                nodeRecord.Load( leaderGUID, leaderNodeNumber, 0, true );
                if ( nodeRecord.NodeType() == NodeType::CCUControl )
                {
                    HamJet::RTE::Diagnostics::Trace::WriteLine( "Found CCUControl in Node Record. GUID = %u", leaderGUID );
                    if ( !IsValid( ccuKey ) )
                    {
                        ccuKey = MembershipManager::ComputeSystemKey( nodeRecord.BindingKey() );
                        ccuGUID = leaderGUID;
                    }
                    else
                    {
                        HamJet::RTE::Diagnostics::Trace::WriteLine( "Found more than one CCUControl!" );
                        oneAndOnlyOneCCU = false;
                    }
                }
            }

            // Set the Vessel Key from our stored Vessel Identifier
            VesselIdentityManager::SetVesselKey( VesselIdentityManager::ComputeVesselKeyFromVesselIdentifier() );
        }

        if ( _enabled && oneAndOnlyOneCCU && IsValid( ccuKey ) )
        {
            // Found our single jet CCU.
            _ourLeaderKey = ccuKey;

            _expectedVesselControllers[0] =
            {
                UnitType::CCU,
                ccuGUID,
                SystemContext::Vessel
            };

            _expectedVesselControllers[0].pUnit = HamJet::SystemAccess::AVX3::NodeTracker::FindUnit( ccuGUID );
        }
        else
        {
            for ( uint_fast8_t i = 0; i < _MaximumMonitoredVesselControllerCount; i++ )
            {
                _expectedVesselControllers[i].Clear();
            }
        }
        _crossBusStatus.Configure( _expectedVesselControllers, _MaximumMonitoredVesselControllerCount, NetworkContext::Ring );

    }

    void VesselControllerReplacementMonitor::HandleNewNodeRecordLoaded()
    {
        Init();
    }

    void VesselControllerReplacementMonitor::UpdateStatus()
    {
        if ( !_enabled )
        {
            return;
        }

        _crossBusStatus.Update();

        // Reset
        _missingUnitList = AVX3Protocol::MissingUnitList();
        _unexpectedUnitList = AVX3Protocol::UnexpectedUnitList();
        _missingUnitList.Count = 0;
        _unexpectedUnitList.Count = 0;

        // Update missing and unexpected units
        for ( uint8_t i = 0; i < _crossBusStatus.NotOKUnitCount(); i++ )
        {
            auto& notOKUnit = _crossBusStatus.NotOKUnitStatus( i );

            if ( ( notOKUnit.Status == UnitStatus::Missing ) && ( _missingUnitList.Count < AVX3Protocol::MissingUnitList::UnitGUIDCapacity ) )
            {
                _missingUnitList.UnitType[_missingUnitList.Count] = notOKUnit.UnitType;
                _missingUnitList.UnitGUID[_missingUnitList.Count] = notOKUnit.UnitGUID;
                _missingUnitList.SystemContext[_missingUnitList.Count] = notOKUnit.SystemContext;
                _missingUnitList.NetworkContext[_missingUnitList.Count] = notOKUnit.NetworkContext;
                _missingUnitList.UnitFunction[_missingUnitList.Count] = UnitFunction::None;
                _missingUnitList.Count = _missingUnitList.Count + 1;
            }
            else if ( ( notOKUnit.Status == UnitStatus::Unexpected ) && ( _unexpectedUnitList.Count < AVX3Protocol::UnexpectedUnitList::UnitGUIDCapacity ) )
            {
                _unexpectedUnitList.UnitType[_unexpectedUnitList.Count] = notOKUnit.UnitType;
                _unexpectedUnitList.UnitGUID[_unexpectedUnitList.Count] = notOKUnit.UnitGUID;
                _unexpectedUnitList.NetworkContext[_unexpectedUnitList.Count] = notOKUnit.NetworkContext;
                _unexpectedUnitList.Count = _unexpectedUnitList.Count + 1;
            }
            else
            {
                // Ignore others.
            }
        }

        // Update confirmation list
        // Look for pairs of Missing/Unexpected Units that are:
        // The same type and NetworkContext (ie could fulfil the same function)
        // but with a different GUID
        uint32_t missingCount = _missingUnitList.Count;
        uint32_t unexpectedCount = _unexpectedUnitList.Count;
        _confirmationList = AVX3Protocol::UnitReplacementConfirmationList();
        _confirmationList.Count = 0;
        for ( uint32_t missingIndex = 0; missingIndex < missingCount; missingIndex++ )
        {
            for ( uint32_t unexpectedIndex = 0; unexpectedIndex < unexpectedCount; unexpectedIndex++ )
            {
                if ( ( _missingUnitList.UnitType[missingIndex] == _unexpectedUnitList.UnitType[missingIndex] ) &&
                    // Cannot compare Unit Function as we don't know what the Unexpected Unit is! As long as the Unit Type matches the Replacement
                    // will adopt the Context of the hole it's filling...
                    ( _missingUnitList.UnitGUID[missingIndex] != _unexpectedUnitList.UnitGUID[unexpectedIndex] ) &&
                    ( _missingUnitList.NetworkContext[missingIndex] == _unexpectedUnitList.NetworkContext[unexpectedIndex] ) )
                {
                    _confirmationList.UnitType[_confirmationList.Count] = _missingUnitList.UnitType[missingIndex];
                    _confirmationList.UnitFunction[_confirmationList.Count] = _missingUnitList.UnitFunction[missingIndex];
                    _confirmationList.BoundUnitGUID[_confirmationList.Count] = _missingUnitList.UnitGUID[missingIndex];
                    _confirmationList.BoundSystemContext[_confirmationList.Count] = _missingUnitList.SystemContext[missingIndex];
                    _confirmationList.BoundNetworkContext[_confirmationList.Count] = _missingUnitList.NetworkContext[missingIndex];

                    _confirmationList.ReplacementUnitGUID[_confirmationList.Count] = _unexpectedUnitList.UnitGUID[unexpectedIndex];
                    // Not Fitted Swapped Context for a Replacement Confirmation
                    _confirmationList.SwappedSystemContext[_confirmationList.Count] = SystemContext::NotFitted;
                    _confirmationList.SwappedNetworkContext[_confirmationList.Count] = NetworkContext::Unknown;
                    _confirmationList.Count = _confirmationList.Count + 1;
                }
            }
        }

        // Update unit replacement status
        _unitReplacementStatus.MissingUnitCount = _missingUnitList.Count;
        _unitReplacementStatus.UnexpectedUnitCount = _unexpectedUnitList.Count;
        // Not Applicable
        _unitReplacementStatus.MovedUnitCount = 0;
        _unitReplacementStatus.AvailableConfirmationCount = _confirmationList.Count;
    }

    bool VesselControllerReplacementMonitor::HandleUnitReplacementStatusRequest( NetworkPortReference sourceNetwork,
                                                                                 Address sourceAddress,
                                                                                 AcknowledgementMessage& ack )
    {
        if ( !_enabled )
        {
            ack.ControlByte = ISO11783Types::AcknowledgementType::NACK_AD;
            return true;
        }
        else
        {
            NetworkService::Send( &_unitReplacementStatus, sourceNetwork, sourceAddress );
            return false;
        }
    }

    bool VesselControllerReplacementMonitor::HandleMissingUnitListRequest( NetworkPortReference sourceNetwork,
                                                                           Address sourceAddress,
                                                                           AcknowledgementMessage& ack )
    {
        if ( !_enabled )
        {
            ack.ControlByte = ISO11783Types::AcknowledgementType::NACK_AD;
            return true;
        }
        else
        {
            NetworkService::Send( &_missingUnitList, sourceNetwork, sourceAddress );
            return false;
        }
    }

    bool VesselControllerReplacementMonitor::HandleUnexpectedUnitListRequest( NetworkPortReference sourceNetwork,
                                                                              Address sourceAddress,
                                                                              AcknowledgementMessage& ack )
    {
        if ( !_enabled )
        {
            ack.ControlByte = ISO11783Types::AcknowledgementType::NACK_AD;
            return true;
        }
        else
        {
            NetworkService::Send( &_unexpectedUnitList, sourceNetwork, sourceAddress );
            return false;
        }
    }

    bool VesselControllerReplacementMonitor::HandleUnitReplacementConfirmationListRequest( NetworkPortReference sourceNetwork,
                                                                                           Address sourceAddress,
                                                                                           AcknowledgementMessage& ack )
    {
        if ( !_enabled )
        {
            ack.ControlByte = ISO11783Types::AcknowledgementType::NACK_AD;
            return true;
        }
        else
        {
            NetworkService::Send( &_confirmationList, sourceNetwork, sourceAddress );
            return false;
        }
    }

    HJTypes::Discrete VesselControllerReplacementMonitor::UnitReplacementDataIsOK()
    {
        auto isOK = HJTypes::Discrete::Error;
        if ( !_enabled )
        {
            // Not enabled.
            isOK = HJTypes::Discrete::NotFitted;
        }
        else
        {
            // Check if we have a valid Vessel Key. VesselKey is cache'd
            // so we won't be reading from NV all the time.
            if ( VesselIdentityManager::VesselKey() != HJTypes::Key32::None )
            {
                ManualMembership* pmembership = MembershipManager::GetManualMembership();
                if ( pmembership != nullptr )
                {
                    if ( pmembership->CurrentSystemKey() == OurBoundSingleCCULeaderKey() )
                    {
                        // System keys match! Now check if we have a VesselKey. VesselKey is cache'd
                        // so we won't be reading from NV all the time.
                        // Here we make a shortcut on checking VesselIdentifier.
                        if ( VesselIdentityManager::VesselKey() != HJTypes::Key32::None )
                        {
                            isOK = HJTypes::Discrete::On;
                        }
                    }
                    else if ( IsInRange( OurBoundSingleCCULeaderKey() ) )
                    {
                        // This means we have everything but the active leader has a different System Key.
                        // Our active leader is probably the replacement.
                        isOK = HJTypes::Discrete::Off;
                    }
                    else
                    {
                        // Can't be determined. Default to Error.
                    }
                }
            }

        }

        return isOK;
    }
}
