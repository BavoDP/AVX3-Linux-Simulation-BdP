/// Caster:
/// This class lets you cast SystemModel physical elements (Nodes, Units) from Base pointers to a pointer to the desired Derived class.
/// You should check for nullptr after use, but do not need to check beforehand.
/// It will return nullptr if the cast type is not valid.
///
/// Should be used in place of static_cast for Nodes and Units. Don't use static_cast for these unless you are sure it will always be safe,
/// or you check the types manually yourself.
/// Even then you should probably still use this to protect against coding errors.
///
/// If you static_cast a Node or a Unit pointer to one that doesn't match all your pointers will be junk, and not necessarily nullptr!
/// This can cause stack overflow if, for example, you try to update a source through a unit that doesn't actually exist.
///
/// Without this, assuming node type from message type is very dangerous and can cause a node to crash just from unexpected network traffic.
///
/// This protects us against NodeTracker missing an address change to a node of a different type, bad binding data, and nodes sending messages
/// that they are not supposed to.
///

// Includes
#include "Caster.h"


namespace HamJet::Models::SystemModels::AVX3
{

    template<> constexpr auto TypeOfApp<AdvancedControlUnit::ACUBusGuardianNode> =
        HamJet::Types::AVX3Types::AppType::ACUBusGuardianNode;

    template<> constexpr auto TypeOfApp<AdvancedControlUnit::ACUControlNode> =
        HamJet::Types::AVX3Types::AppType::ACUControlNode;

    template<> constexpr auto TypeOfApp<BackupInputUnit::BIUConsoleNode> =
        HamJet::Types::AVX3Types::AppType::BIUConsoleNode;

    template<> constexpr auto TypeOfApp<CombinedControlUnit::CCUControlNode> =
        HamJet::Types::AVX3Types::AppType::CCUControlNode;

    template<> constexpr auto TypeOfApp<DirectPropulsionInterfaceUnit::DPIUExternalInterfaceNode> =
        HamJet::Types::AVX3Types::AppType::DPIUExternalInterfaceNode;

    template<> constexpr auto TypeOfApp<ElectricalSystemInterfaceUnit::ESIUBusGuardianNode> =
        HamJet::Types::AVX3Types::AppType::ESIUBusGuardianNode;

    template<> constexpr auto TypeOfApp<ElectricalSystemInterfaceUnit::ESIUControlInterfaceNode> =
        HamJet::Types::AVX3Types::AppType::ESIUControlInterfaceNode;

    template<> constexpr auto TypeOfApp<FireFightingControlUnit::FFCUConsoleNode> =
        HamJet::Types::AVX3Types::AppType::FFCUConsoleNode;

    template<> constexpr auto TypeOfApp<HandheldRemoteInterfaceUnit::HRIURemoteInterfaceNode> =
        HamJet::Types::AVX3Types::AppType::HRIURemoteInterfaceNode;

    template<> constexpr auto TypeOfApp<HandheldRemoteJoystickUnit::HRJUConsoleNode> =
        HamJet::Types::AVX3Types::AppType::HRJUConsoleNode;

    template<> constexpr auto TypeOfApp<JetControlUnit::JCUControlNode> =
        HamJet::Types::AVX3Types::AppType::JCUControlNode;

    template<> constexpr auto TypeOfApp<LocalControlUnit::LCULocalControlNode> =
        HamJet::Types::AVX3Types::AppType::LCULocalControlNode;

    template<> constexpr auto TypeOfApp<MouseBoatUnit::MBUConsoleNode> =
        HamJet::Types::AVX3Types::AppType::MBUConsoleNode;

    template<> constexpr auto TypeOfApp<NetworkTeeUnit::NTUMonitorNode> =
        HamJet::Types::AVX3Types::AppType::NTUMonitorNode;

    template<> constexpr auto TypeOfApp<PropulsionControlExpansionUnit::PCXUInputOutputNode> =
        HamJet::Types::AVX3Types::AppType::PCXUInputOutputNode;

    template<> constexpr auto TypeOfApp<PropulsionControlUnit::PCUBackupControlNode> =
        HamJet::Types::AVX3Types::AppType::PCUBackupControlNode;

    template<> constexpr auto TypeOfApp<PropulsionControlUnit::PCUPropulsionLineNode> =
        HamJet::Types::AVX3Types::AppType::PCUPropulsionLineNode;

    template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUAPINode> =
        HamJet::Types::AVX3Types::AppType::SDUAPINode;

    template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUConsoleNode> =
        HamJet::Types::AVX3Types::AppType::SDUConsoleNode;

    template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUDisplayNode> =
        HamJet::Types::AVX3Types::AppType::SDUDisplayNode;

    template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUSupportNode> =
        HamJet::Types::AVX3Types::AppType::RemoteSupportNode;

    template<> constexpr auto TypeOfApp<SupportToolUnit::STUSupportNode> =
        HamJet::Types::AVX3Types::AppType::ExternalSupportNode;

    template<> constexpr auto TypeOfApp<VesselControlUnit::VCUControlNode> =
        HamJet::Types::AVX3Types::AppType::VCUControlNode;

    template<> constexpr auto TypeOfApp<VesselControlUnit::VCUGateKeeperNode> =
        HamJet::Types::AVX3Types::AppType::VCUGateKeeperNode;

    template<> constexpr auto TypeOfApp<VoyageDataRecorderInterfaceUnit::VDRIUBusGuardianNode> =
        HamJet::Types::AVX3Types::AppType::VDRIUBusGuardianNode;

    template<> constexpr auto TypeOfApp<VoyageDataRecorderInterfaceUnit::VDRIUExternalInterfaceNode> =
        HamJet::Types::AVX3Types::AppType::VDRIUExternalInterfaceNode;

    template<> constexpr auto TypeOfApp<ExternalControlInterfaceUnit::XCIUBusGuardianNode> =
        HamJet::Types::AVX3Types::AppType::XCIUBusGuardianNode;

    template<> constexpr auto TypeOfApp<ExternalControlInterfaceUnit::XCIUControlInterfaceNode> =
        HamJet::Types::AVX3Types::AppType::XCIUControlInterfaceNode;

    template<> constexpr auto TypeOfApp<ExternalInterfaceUnit::XIUBusGuardianNode> =
        HamJet::Types::AVX3Types::AppType::XIUBusGuardianNode;

    template<> constexpr auto TypeOfApp<ExternalInterfaceUnit::XIUExternalInterfaceNode> =
        HamJet::Types::AVX3Types::AppType::XIUExternalInterfaceNode;

    template<> constexpr auto TypeOfApp<JoystickUnit::xJUConsoleNode> =
        HamJet::Types::AVX3Types::AppType::xJUConsoleNode;


    // ControlSetType takes a RemoteControlSet type as a template parameter
    // and the value will be the corresponding AVX3 ControlSetType!
    // This means Cast will fail to compile if you even try to cast
    // a RemoteControlSet that isn't in this list!

    template<> constexpr auto TypeOfControlSet<RemoteControlSet> =
        HamJet::Types::HJTypes::ControlSetType::None;

    template<> constexpr auto TypeOfControlSet<StandardControlSet> =
        HamJet::Types::HJTypes::ControlSetType::Standard;

    template<> constexpr auto TypeOfControlSet<ThreeAxisControlSet> =
        HamJet::Types::HJTypes::ControlSetType::ThreeAxis;

    template<> constexpr auto TypeOfControlSet<TargetedControlSet> =
        HamJet::Types::HJTypes::ControlSetType::Targeted;

    template<> constexpr auto TypeOfControlSet<NavigationControlSet> =
        HamJet::Types::HJTypes::ControlSetType::Navigation;


}

