/// Conversion functions for converting between AVX3 Types.
///

// Includes
#include "AVX3Types/Convert.h"


/// Note: This is duplicated in Convert.cs, reimplement any changes made here over there!
/// These files are structured to be directly diff-able (except for minor syntax changes)
/// so it will make everyone's lives easier if they are kept that way.
namespace HamJet::Types::AVX3Types::Convert
{

// Global Functions

/// Translation from Node Type => Unit Type
///
UnitType ToUnitType( NodeType nodeType )
{
    switch (nodeType)
    {
    case NodeType::ACUBusGuardian:
        return UnitType::ACU;
    case NodeType::ACUControl:
        return UnitType::ACU;
    case NodeType::BIUConsole:
        return UnitType::BIU;
    case NodeType::BTCUControl:
        return UnitType::BTCU;
    case NodeType::BTIUExternalInterface:
        return UnitType::BTIU;
    case NodeType::BTJUConsole:
        return UnitType::BTJU;
    case NodeType::CCUControl:
        return UnitType::CCU;
    case NodeType::DLUConsole:
        return UnitType::DLU;
    case NodeType::DPIUExternalInterface:
        return UnitType::DPIU;
    case NodeType::ESIUBusGuardian:
        return UnitType::ESIU;
    case NodeType::ESIUControlInterface:
        return UnitType::ESIU;
    case NodeType::FFCUConsole:
        return UnitType::FFCU;
    case NodeType::HJUConsole:
        return UnitType::HJU;
    case NodeType::HRIURemoteInterface:
        return UnitType::HRIU;
    case NodeType::HRJUConsole:
        return UnitType::HRJU;
    case NodeType::HTUConsole:
        return UnitType::HTU;
    case NodeType::HWUConsole:
        return UnitType::HWU;
    case NodeType::JCUControl:
        return UnitType::JCU;
    case NodeType::LCULocalControl:
        return UnitType::LCU;
    case NodeType::MBUConsole:
        return UnitType::MBU;
    case NodeType::MJUConsole:
        return UnitType::MJU;
    case NodeType::NTUMonitor:
        return UnitType::NTU;
    case NodeType::PCUBackupControl:
        return UnitType::PCU;
    case NodeType::PCUPropulsionLine:
        return UnitType::PCU;
    case NodeType::PCXUInputOutput:
        return UnitType::PCXU;
    case NodeType::SDUAPI:
        return UnitType::SDU;
    case NodeType::SDUConsole:
        return UnitType::SDU;
    case NodeType::SDUDisplay:
        return UnitType::SDU;
    case NodeType::SDUSupport:
        return UnitType::SDU;
    case NodeType::SJUConsole:
        return UnitType::SJU;
    case NodeType::SMJUConsole:
        return UnitType::SMJU;
    case NodeType::Support:
        return UnitType::STU;
    case NodeType::VCUControl:
        return UnitType::VCU;
    case NodeType::VCUGateKeeper:
        return UnitType::VCU;
    case NodeType::VDRIUBusGuardian:
        return UnitType::VDRIU;
    case NodeType::VDRIUExternalInterface:
        return UnitType::VDRIU;
    case NodeType::XCIUBusGuardian:
        return UnitType::XCIU;
    case NodeType::XCIUControlInterface:
        return UnitType::XCIU;
    case NodeType::XIUBusGuardian:
        return UnitType::XIU;
    case NodeType::XIUExternalInterface:
        return UnitType::XIU;
    default:
        break;
    }
    return UnitType::Unknown;
}

/// Translation from Node Type => App Type
///
AppType ToAppType( NodeType nodeType )
{
    switch (nodeType)
    {
    case NodeType::ACUBusGuardian:
        return AppType::ACUBusGuardianNode;
    case NodeType::ACUControl:
        return AppType::ACUControlNode;
    case NodeType::BIUConsole:
        return AppType::BIUConsoleNode;
    case NodeType::BTCUControl:
        return AppType::BTCUControlNode;
    case NodeType::BTIUExternalInterface:
        return AppType::BTIUExternalInterfaceNode;
    case NodeType::BTJUConsole:
        return AppType::BTJUConsoleNode;
    case NodeType::CCUControl:
        return AppType::CCUControlNode;
    case NodeType::DLUConsole:
        return AppType::CIUConsoleNode;
    case NodeType::DPIUExternalInterface:
        return AppType::DPIUExternalInterfaceNode;
    case NodeType::ESIUBusGuardian:
        return AppType::ESIUBusGuardianNode;
    case NodeType::ESIUControlInterface:
        return AppType::ESIUControlInterfaceNode;
    case NodeType::FFCUConsole:
        return AppType::FFCUConsoleNode;
    case NodeType::HJUConsole:
        return AppType::CIUConsoleNode;
    case NodeType::HRIURemoteInterface:
        return AppType::HRIURemoteInterfaceNode;
    case NodeType::HRJUConsole:
        return AppType::HRJUConsoleNode;
    case NodeType::HTUConsole:
        return AppType::CIUConsoleNode;
    case NodeType::HWUConsole:
        return AppType::CIUConsoleNode;
    case NodeType::JCUControl:
        return AppType::JCUControlNode;
    case NodeType::LCULocalControl:
        return AppType::LCULocalControlNode;
    case NodeType::MBUConsole:
        return AppType::MBUConsoleNode;
    case NodeType::MJUConsole:
        return AppType::xJUConsoleNode;
    case NodeType::NTUMonitor:
        return AppType::NTUMonitorNode;
    case NodeType::PCUBackupControl:
        return AppType::PCUBackupControlNode;
    case NodeType::PCUPropulsionLine:
        return AppType::PCUPropulsionLineNode;
    case NodeType::PCXUInputOutput:
        return AppType::PCXUInputOutputNode;
    case NodeType::SDUAPI:
        return AppType::SDUAPINode;
    case NodeType::SDUConsole:
        return AppType::SDUConsoleNode;
    case NodeType::SDUDisplay:
        return AppType::SDUDisplayNode;
    case NodeType::SDUSupport:
        return AppType::RemoteSupportNode;
    case NodeType::SJUConsole:
        return AppType::xJUConsoleNode;
    case NodeType::SMJUConsole:
        return AppType::xJUConsoleNode;
    case NodeType::Support:
        return AppType::ExternalSupportNode;
    case NodeType::VCUControl:
        return AppType::VCUControlNode;
    case NodeType::VCUGateKeeper:
        return AppType::VCUGateKeeperNode;
    case NodeType::VDRIUBusGuardian:
        return AppType::VDRIUBusGuardianNode;
    case NodeType::VDRIUExternalInterface:
        return AppType::VDRIUExternalInterfaceNode;
    case NodeType::XCIUBusGuardian:
        return AppType::XCIUBusGuardianNode;
    case NodeType::XCIUControlInterface:
        return AppType::XCIUControlInterfaceNode;
    case NodeType::XIUBusGuardian:
        return AppType::XIUBusGuardianNode;
    case NodeType::XIUExternalInterface:
        return AppType::XIUExternalInterfaceNode;
    default:
        break;
    }
    return AppType::Unknown;
}

/// Translation from Unit + App Type => Node Type
///
NodeType ToNodeType( UnitType unitType, AppType appType )
{
    // Check for the things that are single-node Units
    switch (unitType)
    {
    case UnitType::BIU:
        return NodeType::BIUConsole;
    case UnitType::BTCU:
        return NodeType::BTCUControl;
    case UnitType::BTIU:
        return NodeType::BTIUExternalInterface;
    case UnitType::BTJU:
        return NodeType::BTJUConsole;
    case UnitType::CCU:
        return NodeType::CCUControl;
    case UnitType::DLU:
        return NodeType::DLUConsole;
    case UnitType::DPIU:
        return NodeType::DPIUExternalInterface;
    case UnitType::FFCU:
        return NodeType::FFCUConsole;
    case UnitType::HJU:
        return NodeType::HJUConsole;
    case UnitType::HRIU:
        return NodeType::HRIURemoteInterface;
    case UnitType::HRJU:
        return NodeType::HRJUConsole;
    case UnitType::HTU:
        return NodeType::HTUConsole;
    case UnitType::HWU:
        return NodeType::HWUConsole;
    case UnitType::JCU:
        return NodeType::JCUControl;
    case UnitType::NTU:
        return NodeType::NTUMonitor;
    case UnitType::MBU:
        return NodeType::MBUConsole;
    case UnitType::MJU:
        return NodeType::MJUConsole;
    case UnitType::PCXU:
        return NodeType::PCXUInputOutput;
    case UnitType::SJU:
        return NodeType::SJUConsole;
    case UnitType::SMJU:
        return NodeType::SMJUConsole;
    case UnitType::STU:
        return NodeType::Support;
    case UnitType::LCU:
        return NodeType::LCULocalControl;
    default:
        break;
    }

    // Check for the things that are multi-node Units
    switch (appType)
    {
    case AppType::ACUBusGuardianNode:
        return NodeType::ACUBusGuardian;
    case AppType::ACUControlNode:
        return NodeType::ACUControl;
    case AppType::ESIUBusGuardianNode:
        return NodeType::ESIUBusGuardian;
    case AppType::ESIUControlInterfaceNode:
        return NodeType::ESIUControlInterface;
    case AppType::PCUBackupControlNode:
        return NodeType::PCUBackupControl;
    case AppType::PCUPropulsionLineNode:
        return NodeType::PCUPropulsionLine;
    case AppType::SDUAPINode:
        return NodeType::SDUAPI;
    case AppType::SDUConsoleNode:
        return NodeType::SDUConsole;
    case AppType::SDUDisplayNode:
        return NodeType::SDUDisplay;
    case AppType::VCUControlNode:
        return NodeType::VCUControl;
    case AppType::VCUGateKeeperNode:
        return NodeType::VCUGateKeeper;
    case AppType::VDRIUBusGuardianNode:
        return NodeType::VDRIUBusGuardian;
    case AppType::VDRIUExternalInterfaceNode:
        return NodeType::VDRIUExternalInterface;
    case AppType::XCIUBusGuardianNode:
        return NodeType::XCIUBusGuardian;
    case AppType::XCIUControlInterfaceNode:
        return NodeType::XCIUControlInterface;
    case AppType::XIUBusGuardianNode:
        return NodeType::XIUBusGuardian;
    case AppType::XIUExternalInterfaceNode:
        return NodeType::XIUExternalInterface;
    case AppType::ExternalSupportNode:
        return NodeType::Support;
    case AppType::RemoteSupportNode:
        return NodeType::SDUSupport;
    default:
        break;
    }

    return NodeType::Unknown;
}

/// Translation from App Type => Unit Type
///
UnitType ToUnitType( AppType appType )
{
    switch (appType)
    {
    case AppType::CCUmainBootloader:
    case AppType::CCUmainHWV:
    case AppType::CCUControlNode:
        return UnitType::CCU;
    case AppType::CIUmainHWV:
    case AppType::CIUmainBootloader:
    case AppType::CIUConsoleNode:
        // Can't determine Unit Type from the information given!
        return UnitType::Unknown;
    case AppType::FFCUConsoleNode:
        return UnitType::FFCU;
    case AppType::ESIUBusGuardianNode:
    case AppType::ESIUControlInterfaceNode:
        return UnitType::ESIU;
    case AppType::NTUmainBootloader:
    case AppType::NTUmainHWV:
    case AppType::NTUMonitorNode:
        return UnitType::NTU;
    case AppType::VCUmainBootloader:
    case AppType::VCUgateBootloader:
    case AppType::VCUmainHWV:
    case AppType::VCUgateHWV:
    case AppType::VCUControlNode:
    case AppType::VCUGateKeeperNode:
        return UnitType::VCU;
    case AppType::SDUmainBootloader:
    case AppType::SDUapiBootloader:
    case AppType::SDUmainHWV:
    case AppType::SDUapiHWV:
    case AppType::SDUConsoleNode:
    case AppType::SDUAPINode:
    case AppType::SDUDisplayNode:
    case AppType::SDUcomHWV:
    case AppType::RemoteSupportNode:
        return UnitType::SDU;
    case AppType::JCUControlNode:
        return UnitType::JCU;
    case AppType::JCUmainHWV:
    case AppType::JCUmainBootloader:
        // Can't determine Unit Type from the information given! Might be JCU or BTCU!
        return UnitType::Unknown;
    case AppType::BTCUControlNode:
        return UnitType::BTCU;
    case AppType::BTIUExternalInterfaceNode:
        return UnitType::BTIU;
    case AppType::BTJUConsoleNode:
        return UnitType::BTJU;
    case AppType::XIUmainBootloader:
    case AppType::XIUmainHWV:
    case AppType::XIUBusGuardianNode:
    case AppType::XIUxiBootloader:
    case AppType::XIUxiHWV:
    case AppType::XIUExternalInterfaceNode:
        return UnitType::XIU;
    case AppType::PCXUInputOutputNode:
        return UnitType::PCXU;
    case AppType::PCUmainBootloader:
    case AppType::PCUbackupBootloader:
    case AppType::PCUmainHWV:
    case AppType::PCUbackupHWV:
    case AppType::PCUPropulsionLineNode:
    case AppType::PCUBackupControlNode:
        return UnitType::PCU;
    case AppType::BIUConsoleNode:
    case AppType::BIUmainBootloader:
    case AppType::BIUmainHWV:
        return UnitType::BIU;
    case AppType::ExternalSupportNode:
        return UnitType::STU;
    case AppType::MBUmainBootloader:
    case AppType::MBUmainHWV:
    case AppType::MBUConsoleNode:
        return UnitType::MBU;
    case AppType::ACUmainBootloader:
    case AppType::ACUacBootloader:
    case AppType::ACUmainHWV:
    case AppType::ACUacHWV:
    case AppType::ACUBusGuardianNode:
    case AppType::ACUControlNode:
        return UnitType::ACU;
    case AppType::LCUmainBootloader:
    case AppType::LCUmainHWV:
    case AppType::LCULocalControlNode:
        return UnitType::LCU;
    case AppType::XCIUBusGuardianNode:
    case AppType::XCIUControlInterfaceNode:
        return UnitType::XCIU;
    case AppType::VDRIUBusGuardianNode:
    case AppType::VDRIUExternalInterfaceNode:
        return UnitType::VDRIU;
    case AppType::HRIURemoteInterfaceNode:
        return UnitType::HRIU;
    case AppType::HRJUConsoleNode:
        return UnitType::HRJU;
    case AppType::xJUmainBootloader:
    case AppType::xJUmainHWV:
    case AppType::xJUConsoleNode:
        // Can't determine Unit Type from the information given!
        return UnitType::Unknown;
    case AppType::DPIUExternalInterfaceNode:
        return UnitType::DPIU;
    case AppType::Experiment:
        // Not a Unit!
        return UnitType::Invalid;
    case AppType::Unknown:
    default:
        break;
    }

    return UnitType::Unknown;
}

}
// namespace HamJet::Types::AVX3Types::Convert
