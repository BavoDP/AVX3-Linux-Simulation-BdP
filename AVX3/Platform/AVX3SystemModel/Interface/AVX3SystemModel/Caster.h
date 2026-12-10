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

#pragma once

#ifndef CASTER_H
#define CASTER_H

// Includes
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "AVX3SystemModel/Physical/Units/AdvancedControlUnit.h"
#include "AVX3SystemModel/Physical/Units/BackupInputUnit.h"
#include "AVX3SystemModel/Physical/Units/CombinedControlUnit.h"
#include "AVX3SystemModel/Physical/Units/DirectPropulsionInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/DualLeverUnit.h"
#include "AVX3SystemModel/Physical/Units/FireFightingControlUnit.h"
#include "AVX3SystemModel/Physical/Units/HandheldRemoteInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/HandheldRemoteJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/HelmJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/HelmTillerUnit.h"
#include "AVX3SystemModel/Physical/Units/HelmWheelUnit.h"
#include "AVX3SystemModel/Physical/Units/JetControlUnit.h"
#include "AVX3SystemModel/Physical/Units/LocalControlUnit.h"
#include "AVX3SystemModel/Physical/Units/MouseBoatUnit.h"
#include "AVX3SystemModel/Physical/Units/ManoeuvringJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/NetworkTeeUnit.h"
#include "AVX3SystemModel/Physical/Units/PropulsionControlExpansionUnit.h"
#include "AVX3SystemModel/Physical/Units/PropulsionControlUnit.h"
#include "AVX3SystemModel/Physical/Units/StationDisplayUnit.h"
#include "AVX3SystemModel/Physical/Units/SteeringJoystickUnit.h"
#include "AVX3SystemModel/Physical/Units/SupportToolUnit.h"
#include "AVX3SystemModel/Physical/Units/VesselControlUnit.h"
#include "AVX3SystemModel/Physical/Units/VoyageDataRecorderInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/ExternalControlInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/ExternalInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/ElectricalSystemInterfaceUnit.h"

#include "AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Layout/Area/NavigationControlSet.h"


namespace HamJet::Models::SystemModels::AVX3
{
    // Templates to map C++ types to AVX3 Types

    // TypeOfApp takes a C++ type as a template parameter
    // and the value will be the corresponding AVX3 AppType!
    // This means Cast will fail to compile if you even try to cast
    // a Node that isn't in this list!
    template<typename T>
    constexpr HamJet::Types::AVX3Types::AppType TypeOfApp;

    //template<> constexpr auto TypeOfApp<AdvancedControlUnit::ACUBusGuardianNode> =
    //    HamJet::Types::AVX3Types::AppType::ACUBusGuardianNode;

    //template<> constexpr auto TypeOfApp<AdvancedControlUnit::ACUControlNode> =
    //    HamJet::Types::AVX3Types::AppType::ACUControlNode;

    //template<> constexpr auto TypeOfApp<BackupInputUnit::BIUConsoleNode> =
    //    HamJet::Types::AVX3Types::AppType::BIUConsoleNode;

    //template<> constexpr auto TypeOfApp<CombinedControlUnit::CCUControlNode> =
    //    HamJet::Types::AVX3Types::AppType::CCUControlNode;

    //template<> constexpr auto TypeOfApp<DirectPropulsionInterfaceUnit::DPIUExternalInterfaceNode> =
    //    HamJet::Types::AVX3Types::AppType::DPIUExternalInterfaceNode;

    //template<> constexpr auto TypeOfApp<ElectricalSystemInterfaceUnit::ESIUBusGuardianNode> =
    //    HamJet::Types::AVX3Types::AppType::ESIUBusGuardianNode;

    //template<> constexpr auto TypeOfApp<ElectricalSystemInterfaceUnit::ESIUControlInterfaceNode> =
    //    HamJet::Types::AVX3Types::AppType::ESIUControlInterfaceNode;

    //template<> constexpr auto TypeOfApp<FireFightingControlUnit::FFCUConsoleNode> =
    //    HamJet::Types::AVX3Types::AppType::FFCUConsoleNode;

    //template<> constexpr auto TypeOfApp<HandheldRemoteInterfaceUnit::HRIURemoteInterfaceNode> =
    //    HamJet::Types::AVX3Types::AppType::HRIURemoteInterfaceNode;

    //template<> constexpr auto TypeOfApp<HandheldRemoteJoystickUnit::HRJUConsoleNode> =
    //    HamJet::Types::AVX3Types::AppType::HRJUConsoleNode;

    //template<> constexpr auto TypeOfApp<JetControlUnit::JCUControlNode> =
    //    HamJet::Types::AVX3Types::AppType::JCUControlNode;

    //template<> constexpr auto TypeOfApp<LocalControlUnit::LCULocalControlNode> =
    //    HamJet::Types::AVX3Types::AppType::LCULocalControlNode;

    //template<> constexpr auto TypeOfApp<MouseBoatUnit::MBUConsoleNode> =
    //    HamJet::Types::AVX3Types::AppType::MBUConsoleNode;

    //template<> constexpr auto TypeOfApp<NetworkTeeUnit::NTUMonitorNode> =
    //    HamJet::Types::AVX3Types::AppType::NTUMonitorNode;

    //template<> constexpr auto TypeOfApp<PropulsionControlExpansionUnit::PCXUInputOutputNode> =
    //    HamJet::Types::AVX3Types::AppType::PCXUInputOutputNode;

    //template<> constexpr auto TypeOfApp<PropulsionControlUnit::PCUBackupControlNode> =
    //    HamJet::Types::AVX3Types::AppType::PCUBackupControlNode;

    //template<> constexpr auto TypeOfApp<PropulsionControlUnit::PCUPropulsionLineNode> =
    //    HamJet::Types::AVX3Types::AppType::PCUPropulsionLineNode;

    //template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUAPINode> =
    //    HamJet::Types::AVX3Types::AppType::SDUAPINode;

    //template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUConsoleNode> =
    //    HamJet::Types::AVX3Types::AppType::SDUConsoleNode;

    //template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUDisplayNode> =
    //    HamJet::Types::AVX3Types::AppType::SDUDisplayNode;

    //template<> constexpr auto TypeOfApp<StationDisplayUnit::SDUSupportNode> =
    //    HamJet::Types::AVX3Types::AppType::RemoteSupportNode;

    //template<> constexpr auto TypeOfApp<SupportToolUnit::STUSupportNode> =
    //    HamJet::Types::AVX3Types::AppType::ExternalSupportNode;

    //template<> constexpr auto TypeOfApp<VesselControlUnit::VCUControlNode> =
    //    HamJet::Types::AVX3Types::AppType::VCUControlNode;

    //template<> constexpr auto TypeOfApp<VesselControlUnit::VCUGateKeeperNode> =
    //    HamJet::Types::AVX3Types::AppType::VCUGateKeeperNode;

    //template<> constexpr auto TypeOfApp<VoyageDataRecorderInterfaceUnit::VDRIUBusGuardianNode> =
    //    HamJet::Types::AVX3Types::AppType::VDRIUBusGuardianNode;

    //template<> constexpr auto TypeOfApp<VoyageDataRecorderInterfaceUnit::VDRIUExternalInterfaceNode> =
    //    HamJet::Types::AVX3Types::AppType::VDRIUExternalInterfaceNode;

    //template<> constexpr auto TypeOfApp<ExternalControlInterfaceUnit::XCIUBusGuardianNode> =
    //    HamJet::Types::AVX3Types::AppType::XCIUBusGuardianNode;

    //template<> constexpr auto TypeOfApp<ExternalControlInterfaceUnit::XCIUControlInterfaceNode> =
    //    HamJet::Types::AVX3Types::AppType::XCIUControlInterfaceNode;

    //template<> constexpr auto TypeOfApp<ExternalInterfaceUnit::XIUBusGuardianNode> =
    //    HamJet::Types::AVX3Types::AppType::XIUBusGuardianNode;

    //template<> constexpr auto TypeOfApp<ExternalInterfaceUnit::XIUExternalInterfaceNode> =
    //    HamJet::Types::AVX3Types::AppType::XIUExternalInterfaceNode;

    //template<> constexpr auto TypeOfApp<JoystickUnit::xJUConsoleNode> =
    //    HamJet::Types::AVX3Types::AppType::xJUConsoleNode;

    // IsCastableTo takes a Unit type as a template parameter
    // and checks whether it corresponds to the correct AVX3 UnitType!
    // This means Cast will fail to compile if you even try to cast
    // a Unit that isn't in this list!
    template<typename T>
    constexpr bool IsCastableTo( HamJet::Types::AVX3Types::UnitType type );

    template<>
    inline constexpr bool IsCastableTo<AdvancedControlUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::ACU );
    }

    template<>
    inline constexpr bool IsCastableTo<BackupInputUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::BIU );
    }

    template<>
    inline constexpr bool IsCastableTo<CombinedControlUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::CCU );
    }

    template<>
    inline constexpr bool IsCastableTo<ControlInputUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        // Special case where multiple Unit Types correspond to this base Unit class
        // (i.e. the 'actual' classes for these Unit Types inherit from ControlInputUnit):
        return ( type == HamJet::Types::AVX3Types::UnitType::DLU ||
                 type == HamJet::Types::AVX3Types::UnitType::HWU ||
                 type == HamJet::Types::AVX3Types::UnitType::HJU ||
                 type == HamJet::Types::AVX3Types::UnitType::HTU );
    }

    template<>
    inline constexpr bool IsCastableTo<DirectPropulsionInterfaceUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::DPIU );
    }

    template<>
    inline constexpr bool IsCastableTo<DualLeverUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::DLU );
    }

    template<>
    inline constexpr bool IsCastableTo<ElectricalSystemInterfaceUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::ESIU );
    }

    template<>
    inline constexpr bool IsCastableTo<FireFightingControlUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::FFCU );
    }

    template<>
    inline constexpr bool IsCastableTo<HelmJoystickUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::HJU );
    }

    template<>
    inline constexpr bool IsCastableTo<HandheldRemoteInterfaceUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::HRIU );
    }

    template<>
    inline constexpr bool IsCastableTo<HandheldRemoteJoystickUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::HRJU );
    }

    template<>
    inline constexpr bool IsCastableTo<HelmTillerUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::HTU );
    }

    template<>
    inline constexpr bool IsCastableTo<HelmWheelUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::HWU );
    }

    template<>
    inline constexpr bool IsCastableTo<JetControlUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::JCU );
    }

    template<>
    inline constexpr bool IsCastableTo<LocalControlUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::LCU );
    }

    template<>
    inline constexpr bool IsCastableTo<MouseBoatUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::MBU );
    }

    template<>
    inline constexpr bool IsCastableTo<JoystickUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        // Special case where multiple Unit Types correspond to this base Unit class
        // (i.e. the 'actual' classes for these Unit Types inherit from JoystickUnit):
        // Note that the Hand-held Remote Joystick Unit (HRJU) does NOT inherit from Joystick Unit.
        return ( type == HamJet::Types::AVX3Types::UnitType::MJU ||
                 type == HamJet::Types::AVX3Types::UnitType::SMJU ||
                 type == HamJet::Types::AVX3Types::UnitType::SJU );
    }

    template<>
    inline constexpr bool IsCastableTo<ManoeuvringJoystickUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::MJU ||
                 type == HamJet::Types::AVX3Types::UnitType::SMJU );
    }

    template<>
    inline constexpr bool IsCastableTo<NetworkTeeUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::NTU );
    }

    template<>
    inline constexpr bool IsCastableTo<PropulsionControlExpansionUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::PCXU );
    }

    template<>
    inline constexpr bool IsCastableTo<PropulsionControlUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::PCU );
    }

    template<>
    inline constexpr bool IsCastableTo<StationDisplayUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::SDU );
    }

    template<>
    inline constexpr bool IsCastableTo<SteeringJoystickUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::SJU );
    }

    template<>
    inline constexpr bool IsCastableTo<SupportToolUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::STU );
    }

    template<>
    inline constexpr bool IsCastableTo<VesselControlUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::VCU );
    }

    template<>
    inline constexpr bool IsCastableTo<VoyageDataRecorderInterfaceUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::VDRIU );
    }

    template<>
    inline constexpr bool IsCastableTo<ExternalControlInterfaceUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::XCIU );
    }

    template<>
    inline constexpr bool IsCastableTo<ExternalInterfaceUnit>( HamJet::Types::AVX3Types::UnitType type )
    {
        return ( type == HamJet::Types::AVX3Types::UnitType::XIU );
    }

    // ControlSetType takes a RemoteControlSet type as a template parameter
    // and the value will be the corresponding AVX3 ControlSetType!
    // This means Cast will fail to compile if you even try to cast
    // a RemoteControlSet that isn't in this list!
    template<typename T>
    constexpr HamJet::Types::HJTypes::ControlSetType TypeOfControlSet;

    //template<> constexpr auto TypeOfControlSet<RemoteControlSet> =
    //    HamJet::Types::HJTypes::ControlSetType::None;

    //template<> constexpr auto TypeOfControlSet<StandardControlSet> =
    //    HamJet::Types::HJTypes::ControlSetType::Standard;

    //template<> constexpr auto TypeOfControlSet<ThreeAxisControlSet> =
    //    HamJet::Types::HJTypes::ControlSetType::ThreeAxis;

    //template<> constexpr auto TypeOfControlSet<TargetedControlSet> =
    //    HamJet::Types::HJTypes::ControlSetType::Targeted;

    //template<> constexpr auto TypeOfControlSet<NavigationControlSet> =
    //    HamJet::Types::HJTypes::ControlSetType::Navigation;

    namespace Caster
    {
        // Cast a Node pointer SystemModel element to the given Type
        // returns nullptr if the node's type doesn't match
        template<typename T>
        T* Cast( Node* pnode )
        {
            T* pret = nullptr;
            bool valid = false;
            if ( pnode != nullptr )
            {
                if ( pnode->Type() == TypeOfApp<T> )
                {
                    valid = true;
                }
            }
            if ( valid )
            {
                pret = static_cast< T* >( pnode );
            }
            else
            {
                // T does not match the AppType;
                // Just continue and return nullptr.
            }
            return pret;
        }

        // Special overload of Cast for const T*
        template<typename T>
        const T* Cast( const Node* pnode )
        {
            const T* pret = nullptr;
            bool valid = false;
            if ( pnode != nullptr )
            {
                if ( pnode->Type() == TypeOfApp<T> )
                {
                    valid = true;
                }
            }
            if ( valid )
            {
                pret = static_cast< const T* >( pnode );
            }
            else
            {
                // T does not match the AppType;
                // Just continue and return nullptr.
            }
            return pret;
        }

        // Cast a Unit pointer SystemModel element to the given Type
        // returns nullptr if the node's type doesn't match
        template<typename T>
        T* Cast( Unit* punit )
        {
            T* pret = nullptr;
            if ( ( punit != nullptr ) &&
                 ( IsCastableTo<T>( punit->Type() ) ) )
            {
                pret = static_cast< T* >( punit );
            }
            else
            {
                // T is not cast-able to the UnitType;
                // Just continue and return nullptr.
            }
            return pret;
        }

        // Cast a Unit pointer SystemModel element to the given Type
        // returns nullptr if the node's type doesn't match
        // Special overload of Cast for const T*
        template<typename T>
        const T* Cast( const Unit* punit )
        {
            const T* pret = nullptr;
            if ( ( punit != nullptr ) &&
                 ( IsCastableTo<T>( punit->Type() ) ) )
            {
                pret = static_cast< const T* >( punit );
            }
            else
            {
                // T is not cast-able to the UnitType;
                // Just continue and return nullptr.
            }
            return pret;
        }

        // Cast a RemoteControlSet pointer SystemModel element to the given Type
        // returns nullptr if the node's type doesn't match
        template<typename T>
        T* Cast( RemoteControlSet* pcontrolSet )
        {
            T* pret = nullptr;
            bool valid = false;
            if ( pcontrolSet != nullptr )
            {
                if ( pcontrolSet->Type() == TypeOfControlSet<T> )
                {
                    valid = true;
                }
            }
            if ( valid )
            {
                pret = static_cast< T* >( pcontrolSet );
            }
            else
            {
                // T does not match the ControlSet Type;
                // Just continue and return nullptr.
            }
            return pret;
        }

    }
}

#endif