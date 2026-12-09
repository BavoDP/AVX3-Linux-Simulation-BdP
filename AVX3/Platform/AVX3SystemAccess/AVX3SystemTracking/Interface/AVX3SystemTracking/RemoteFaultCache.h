/// A Fault Cache represents the overall state of the system with respect to
/// many different error conditions. Iterating through the Node Table
/// repeatedly is very slow, however mostly we only care about whether a Fault
/// is present anywhere in the System. In some cases it is Control Station or
/// PropulsionLine specific, however it never requires resolution down to the
/// Node level. Therefore it represents a significant time optimisation to
/// collate all Faults (and some other special conditions) to the
/// least-specific granularity as possible, by iterating over a View of Nodes
/// only once, and then re-using the cached information. This does have a space
/// trade-off, however as long as the cache can fit on the stack for the short
/// duration it is required each time, there is no permanent space impact.
///
/// The Remote fault Cache collates faults in the Remote System by iterating
/// over a View of Nodes. Nodes that are not relevant to the Remote System are
/// ignored, and querying is implemented largely by an overload set of bool
/// IsPresent(Flags<T>) const functions. It is designed to be constructed from
/// scratch, once at the start of each polling cycle, and passed by const
/// reference for re-use.
///

#pragma once

#include "AVX3SystemTracking/FaultCache.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "SystemModelBase/PropulsionLineMap.h"

namespace HamJet::SystemAccess::AVX3
{
    class RemoteFaultCache : private FaultCache
    {
    public:
        explicit RemoteFaultCache( NodeVectorView nodes );

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ACUControlFaultFlagID> faults ) const
        {
            return _acuControlFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ACUBusGuardianFaultFlagID> faults ) const
        {
            return _acuBusGuardianFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::CIUConsoleFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _ciuFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::CIUConsoleFaultFlagID> faults ) const
        {
            return ( _ciuFaultsAtStation.ContainsAny( faults ) );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::FFCUConsoleFaultFlagID> faults ) const
        {
            return _ffcuFaultsAtStation.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::FFCUConsoleFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _ffcuFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::CCUControlFaultFlagID> faults ) const
        {
            return _ccuFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::MBUConsoleFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _mbuFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::MBUConsoleFaultFlagID> faults ) const
        {
            return _mbuFaultsAtStation.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::NTUMonitorFaultFlagID> faults ) const
        {
            return _ntuFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::HRIURemoteInterfaceFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _hriuFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::HRIURemoteInterfaceFaultFlagID> faults ) const
        {
            return _hriuFaultsAtStation.ContainsAny( faults );
        }

        // Note that the HRJU has a special function as it shares the xJUConsole Fault Flag ID, so the usual overload resolution won't work.
        // HRJUs are not part of a Control Station.
        bool IsPresentOnHRJU( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::xJUConsoleFaultFlagID> faults ) const
        {
            return _hrjuFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::PCUPropulsionLineFaultFlagID> faults ) const
        {
            return _pcuFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::SDUAPIFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _sduAPIFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::SDUAPIFaultFlagID> faults ) const
        {
            return _sduAPIFaultsAtStation.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::SDUConsoleFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _sduConsoleFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::SDUConsoleFaultFlagID> faults ) const
        {
            return _sduConsoleFaultsAtStation.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::SDUDisplayFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _sduDisplayFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::SDUDisplayFaultFlagID> faults ) const
        {
            return _sduDisplayFaultsAtStation.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VCUControlFaultFlagID> faults ) const
        {
            return _vcuControlFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VCUGateKeeperFaultFlagID> faults ) const
        {
            return _vcuGateKeeperFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XCIUControlInterfaceFaultFlagID> faults ) const
        {
            return _xciuControlInterfaceFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XCIUBusGuardianFaultFlagID> faults ) const
        {
            return _xciuBusGuardianFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XIUExternalInterfaceFaultFlagID> faults ) const
        {
            return _xiuExternalInterfaceFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XIUBusGuardianFaultFlagID> faults ) const
        {
            return _xiuBusGuardianFaults.ContainsAny( faults );
        }

        // Note: This only checks "true" xJUs, and NOT the HRJU
        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::xJUConsoleFaultFlagID> faults,
                        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
        {
            return _xjuFaultsAtStation.ContainsAny( controlStationIndex, faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::xJUConsoleFaultFlagID> faults ) const
        {
            return _xjuFaultsAtStation.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VDRIUExternalInterfaceFaultFlagID> faults ) const
        {
            return _vdriuExternalInterfaceFaults.ContainsAny( faults );
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VDRIUBusGuardianFaultFlagID> faults ) const
        {
            return _vdriuBusGuardianFaults.ContainsAny( faults );
        }

        bool PropulsionControllerIsPresent( HamJet::Types::HJTypes::PropulsionLineLocation location ) const
        {
            return ( HamJet::Types::IsValid( location ) &&
                     _propulsionControllerIsPresent[location] );
        }

        bool VoyageDataRecorderInterfaceIsPresent() const
        {
            return _voyageDataRecorderInterfaceIsPresent;
        }

        bool ElectricalSystemInterfaceRedundancyLost( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            if ( const auto* psystem = _electricalSystemCaches.At( scope );
                 psystem != nullptr )
            {
                return ( psystem->ExpectedInterfaceCount > 1 ) &&
                       ( psystem->PresentInterfaceCount > 0 ) &&
                       ( psystem->PresentInterfaceCount < psystem->ExpectedInterfaceCount );
            }
            // Not Fitted
            return false;
        }

        bool ElectricalSystemInterfaceFunctionalityLost( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            if ( const auto* psystem = _electricalSystemCaches.At( scope );
                 psystem != nullptr )
            {
                return ( psystem->ExpectedInterfaceCount > 0 ) &&
                       ( psystem->PresentInterfaceCount == 0 );
            }
            // Not Fitted
            return false;
        }

        bool IsPresent( HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ESIUControlInterfaceFaultFlagID> faults,
                        HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            if ( const auto* psystem = _electricalSystemCaches.At( scope );
                 psystem != nullptr )
            {
                return psystem->FaultsOnAnyInterfaces.ContainsAny( faults );
            }
            // Not Fitted
            return false;
        }

        bool ElectricalControlSystemCommunicationsRedundancyLost( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            if ( const auto* psystem = _electricalSystemCaches.At( scope );
                 psystem != nullptr )
            {
                return ( psystem->InterfacesWithAnyECSCommsFault > 0 ) &&
                       ( psystem->InterfacesWithAnyECSCommsFault < psystem->PresentInterfaceCount );

            }
            // Not Fitted
            return false;
        }

        bool ElectricalControlSystemCommunicationsFunctionalityLost( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            if ( const auto* psystem = _electricalSystemCaches.At( scope );
                 psystem != nullptr )
            {
                return ( psystem->InterfacesWithAnyECSCommsFault == psystem->PresentInterfaceCount );
            }
            // Not Fitted
            return false;
        }

        bool BatterySystemControllerCommunicationsRedundancyLost( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            if ( const auto* psystem = _electricalSystemCaches.At( scope );
                 psystem != nullptr )
            {
                return ( psystem->InterfacesWithAnyBSCCommsFault > 0 ) &&
                    ( psystem->InterfacesWithAnyBSCCommsFault < psystem->PresentInterfaceCount );

            }
            // Not Fitted
            return false;
        }

        bool BatterySystemControllerCommunicationsFunctionalityLost( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            if ( const auto* psystem = _electricalSystemCaches.At( scope );
                 psystem != nullptr )
            {
                return ( psystem->InterfacesWithAnyBSCCommsFault == psystem->PresentInterfaceCount );
            }
            // Not Fitted
            return false;
        }

    private:
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ACUControlFaultFlagID> _acuControlFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ACUBusGuardianFaultFlagID> _acuBusGuardianFaults;
        FaultsAtStation<HamJet::Types::AVX3Types::CIUConsoleFaultFlagID> _ciuFaultsAtStation;
        FaultsAtStation<HamJet::Types::AVX3Types::FFCUConsoleFaultFlagID> _ffcuFaultsAtStation;
        // PENDING: Move to another Fault Cache?
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::CCUControlFaultFlagID> _ccuFaults;
        FaultsAtStation<HamJet::Types::AVX3Types::MBUConsoleFaultFlagID> _mbuFaultsAtStation;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::NTUMonitorFaultFlagID> _ntuFaults;
        FaultsAtStation<HamJet::Types::AVX3Types::HRIURemoteInterfaceFaultFlagID> _hriuFaultsAtStation;
        // PENDING: This is required for a Remote Error... Why isn't it a Propulsion-Line Error instead???
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::PCUPropulsionLineFaultFlagID> _pcuFaults;
        FaultsAtStation<HamJet::Types::AVX3Types::SDUAPIFaultFlagID> _sduAPIFaultsAtStation;
        FaultsAtStation<HamJet::Types::AVX3Types::SDUConsoleFaultFlagID> _sduConsoleFaultsAtStation;
        FaultsAtStation<HamJet::Types::AVX3Types::SDUDisplayFaultFlagID> _sduDisplayFaultsAtStation;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VCUControlFaultFlagID> _vcuControlFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VCUGateKeeperFaultFlagID> _vcuGateKeeperFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XCIUControlInterfaceFaultFlagID> _xciuControlInterfaceFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XCIUBusGuardianFaultFlagID> _xciuBusGuardianFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XIUExternalInterfaceFaultFlagID> _xiuExternalInterfaceFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::XIUBusGuardianFaultFlagID> _xiuBusGuardianFaults;
        FaultsAtStation<HamJet::Types::AVX3Types::xJUConsoleFaultFlagID> _xjuFaultsAtStation;
        // HRJUs share the xJUConsoleFaultFlagID but are not part of a Station (directly anyway)
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::xJUConsoleFaultFlagID> _hrjuFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VDRIUExternalInterfaceFaultFlagID> _vdriuExternalInterfaceFaults;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::VDRIUBusGuardianFaultFlagID> _vdriuBusGuardianFaults;
        struct ElectricalSystemCache
        {
            // Must be default constructible for UnorderedFlatMap, but "active" items should always be constructed with the expected interface count.
            // Note =default with inline member initializers doesn't work in the CW build.
            ElectricalSystemCache() :
                ExpectedInterfaceCount( 0 ),
                PresentInterfaceCount( 0 ),
                InterfacesWithAnyECSCommsFault( 0 ),
                InterfacesWithAnyBSCCommsFault( 0 ),
                FaultsOnAnyInterfaces{}
            {}

            explicit ElectricalSystemCache( uint32_t expectedInterfaceCount ) :
                ExpectedInterfaceCount( expectedInterfaceCount ),
                PresentInterfaceCount( 0 ),
                InterfacesWithAnyECSCommsFault( 0 ),
                InterfacesWithAnyBSCCommsFault( 0 ),
                FaultsOnAnyInterfaces{}
            {}

            uint32_t ExpectedInterfaceCount;
            uint32_t PresentInterfaceCount;

            uint32_t InterfacesWithAnyECSCommsFault;
            uint32_t InterfacesWithAnyBSCCommsFault;

            HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ESIUControlInterfaceFaultFlagID> FaultsOnAnyInterfaces;
        };
        using ElectricalSystemCacheMap = HamJet::RTE::Collections::UnorderedFlatMap<HamJet::Types::HJTypes::ElectricalSystemScope,
                                                                                    ElectricalSystemCache,
                                                                                    HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems>;
        ElectricalSystemCacheMap _electricalSystemCaches;

        HamJet::Models::System::PropulsionLineSpecific<bool> _propulsionControllerIsPresent;
        bool _voyageDataRecorderInterfaceIsPresent;
    };
}
