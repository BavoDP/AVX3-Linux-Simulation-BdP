#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "HJTypes/Convert.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;

// Note that there is no default implementation.
// This means that if you try to call FaultIsPresent with an unimplemented Node,
// it will fail to link your program.
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    HJTypes::GUID32 Node::NodeGUID() const
    {
        return HJTypes::Convert::ToNodeGUID( BaseUnit().UnitGUID(), NodeNumber() );
    }

    bool Node::HasMux() const
    {
        // This will only return nullptr if there is no Mux OR no-one has reported in EVAH!
        return BaseUnit().MuxOwningNode() == this;
    }


    template<>
    bool Node::FaultFlagIDIsRelevant<ACUBusGuardianFaultFlagID>() const
    {
        return ( Type() == AppType::ACUBusGuardianNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<ACUControlFaultFlagID>() const
    {
        return ( Type() == AppType::ACUControlNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<BIUConsoleFaultFlagID>() const
    {
        return ( Type() == AppType::BIUConsoleNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<CIUConsoleFaultFlagID>() const
    {
        return ( Type() == AppType::CIUConsoleNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<CCUControlFaultFlagID>() const
    {
        return (Type() == AppType::CCUControlNode);
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<DPIUExternalInterfaceFaultFlagID>() const
    {
        return ( Type() == AppType::DPIUExternalInterfaceNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<ESIUBusGuardianFaultFlagID>() const
    {
        return ( Type() == AppType::ESIUBusGuardianNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<ESIUControlInterfaceFaultFlagID>() const
    {
        return ( Type() == AppType::ESIUControlInterfaceNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<HRIURemoteInterfaceFaultFlagID>() const
    {
        return ( Type() == AppType::HRIURemoteInterfaceNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<JCUControlFaultFlagID>() const
    {
        return ( Type() == AppType::JCUControlNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<LCULocalControlFaultFlagID>() const
    {
        return ( Type() == AppType::LCULocalControlNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<MBUConsoleFaultFlagID>() const
    {
        return ( Type() == AppType::MBUConsoleNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<NTUMonitorFaultFlagID>() const
    {
        return ( Type() == AppType::NTUMonitorNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<PCUBackupControlFaultFlagID>() const
    {
        return ( Type() == AppType::PCUBackupControlNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<PCUPropulsionLineFaultFlagID>() const
    {
        return ( Type() == AppType::PCUPropulsionLineNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<SDUAPIFaultFlagID>() const
    {
        return ( Type() == AppType::SDUAPINode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<SDUConsoleFaultFlagID>() const
    {
        return ( Type() == AppType::SDUConsoleNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<SDUDisplayFaultFlagID>() const
    {
        return ( Type() == AppType::SDUDisplayNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<VCUControlFaultFlagID>() const
    {
        return ( Type() == AppType::VCUControlNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<VCUGateKeeperFaultFlagID>() const
    {
        return ( Type() == AppType::VCUGateKeeperNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<VDRIUBusGuardianFaultFlagID>() const
    {
        return (Type() == AppType::VDRIUBusGuardianNode);
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<VDRIUExternalInterfaceFaultFlagID>() const
    {
        return (Type() == AppType::VDRIUExternalInterfaceNode);
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<XCIUBusGuardianFaultFlagID>() const
    {
        return ( Type() == AppType::XCIUBusGuardianNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<XCIUControlInterfaceFaultFlagID>() const
    {
        return ( Type() == AppType::XCIUControlInterfaceNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<XIUBusGuardianFaultFlagID>() const
    {
        return ( Type() == AppType::XIUBusGuardianNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<XIUExternalInterfaceFaultFlagID>() const
    {
        return ( Type() == AppType::XIUExternalInterfaceNode );
    }

    template<>
    bool Node::FaultFlagIDIsRelevant<xJUConsoleFaultFlagID>() const
    {
        // Note the trick here, both xJUConsole and HRJUConsole Nodes use the same FaultFlagID:
        return ( Type() == AppType::xJUConsoleNode ||
                 Type() == AppType::HRJUConsoleNode );
    }

}
}
}
}
