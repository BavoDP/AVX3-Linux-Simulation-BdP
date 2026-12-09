/// A unit in the System Model
///

#pragma once

// Includes
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "HamRTime/Utilities/ChangeDetection.h"

#include "AVX3SystemModel/Physical/Nodes/Node.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declare the System Function classes referenced by this class
    // -- Layout --
    class AdvancedController;
    class Autopilot;
    class VesselIOExpander;
    class DisplayController;
    class NotificationIndicator;
    class RemoteController;
    class RemoteNetworkExtender;
    class AssociatedAlarmAckOrSilenceHMI;
    // -- Layout Area --
    class BackupControlSet;
    class DualInput;
    class UserHMI;
    class OperatorHMI;
    class EngineerHMI;
    class RemoteControlSet;
    class SharedGearboxInput;
    class StandardControlSet;
    class ThreeAxisControlSet;
    class TargetedControlSet;
    class NavigationControlSet;
    class FireFightingControlSet;
    // -- Layout External Interfaces --
    class SupportInterface;
    class ElectricalSystemInterface;
    // -- Layout Propulsion-Line --
    class JetReverse;
    class JetSteering;
    class LocalDemandController;
    class IOExpander;
    class DirectPropulsionController;
    class PropulsionLine;

    class Unit
    {
    public:
        /// Note that by convention the Unit "Concept" also includes a declaration of the total Node Count,
        /// which is required to work with some templates.
        /// e.g.: static constexpr uint32_t NodeCount = SystemConstraints::xxxNodesPerUnit;

        Unit() :
            _unitGUID( HamJet::Types::HJTypes::GUID28::None ),
            _designReference( HamJet::Types::AVX3Types::DesignReference::Invalid ),
            _designReferenceHasChanged( false )
        {}

        virtual HamJet::Types::AVX3Types::UnitType Type() const = 0;

        virtual Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) = 0;
        virtual const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const = 0;

        /// Unit is being divorced from System Functions! Clean-up properly so we can re-bind again.
        /// This ensures we don't have 2 Units bound to the same System Function.
        /// Pure virtual as Units without System Functions are the exception rather than the rule.
        ///
        virtual void UnbindSystemFunctions() = 0;

        /// Unit is being divorced from its Local Functions! Clean-up properly so we can re-bind again.
        /// This ensures we don't have 2 Units bound to the same Local Function.
        /// Defaulted to a "do nothing" implementation as nearly all Units do not provide Local Functions.
        ///
        virtual void UnbindLocalFunctions() {}

        /// Context
        /// 'Reported Location' is what the Unit thinks its location is and is taken from Feedback messages
        /// for any units that logically should be reporting Propulsion Line Location.
        /// Otherwise the default should remain Unknown.
        ///
        virtual HamJet::Types::HJTypes::PropulsionLineLocation ReportedLocation() const
                                                                                { return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown; }

        /// Find the Mux owning node inside this Unit. Someone ALWAYS has it - we may not be able to see them, but someone MUST have it...
        /// This will only return nullptr if there is no Mux *OR* no-one has reported in yet (and we simply just don't know).
        /// Once we hear from ONE Node, we will know who has it; and we will hold that state until we are definitively told different.
        /// If this returns a valid Node, recommend checking for Network presence (i.e. with `FirstPresentNetworkInfo()`).
        ///
        virtual const Node* MuxOwningNode() const
        {
            _DEBUG_ASSERT_INFO_( false, "Either this unit does not have a mux or logic has not been implemented." );
            return nullptr;
        }
        /// Update which Node has the Mux. Someone ALWAYS has it - we may not be able to see them, but someone MUST have it...
        ///
        virtual void UpdateMuxOwnership( HamJet::Types::HJTypes::NodeNumber nodeNumber, HamJet::Types::HJTypes::Discrete muxState )
        { }

        /// System Functions
        /// Any Unit that provides the relevant system function should implement its own override
        /// Otherwise the default should return nullptr.
        ///
        // PENDING - These methods shouldn't really be marked as const when we expect the implementations
        //           to hand out a non-const pointer to a class member.
        virtual AVX3::AdvancedController* AdvancedController() const { return nullptr; }
        virtual AVX3::Autopilot* Autopilot() const { return nullptr; }
        virtual AVX3::VesselIOExpander* VesselIOExpander() const { return nullptr; }
        virtual AVX3::DisplayController* DisplayController() const { return nullptr; }
        virtual AVX3::NotificationIndicator* NotificationIndicator() const { return nullptr; }
        virtual AVX3::AssociatedAlarmAckOrSilenceHMI* AssociatedAlarmAckOrSilenceHMI() const { return nullptr; }
        virtual AVX3::RemoteController* RemoteController() const { return nullptr; }
        virtual AVX3::RemoteNetworkExtender* RemoteNetworkExtender() const { return nullptr; }

        virtual AVX3::BackupControlSet* BackupControlSet() const { return nullptr; }
        virtual AVX3::DualInput* DualInput() const { return nullptr; }
        virtual AVX3::OperatorHMI* OperatorHMI() const { return nullptr; }
        virtual AVX3::OperatorHMI* AssociatedHMI( HamJet::Types::HJTypes::AreaIndex area,
                                                  HamJet::Types::HJTypes::ControlStationIndex controlStation,
                                                  HamJet::Types::HJTypes::OperatingPositionIndex operatingPosition ) const { return nullptr; }
        virtual AVX3::EngineerHMI* EngineerHMI() const { return nullptr; }

        virtual AVX3::RemoteControlSet* RemoteControlSet() const { return nullptr; }
        virtual AVX3::SharedGearboxInput* SharedGearboxInput( HamJet::Types::HJTypes::AreaIndex area,
                                                              HamJet::Types::HJTypes::ControlStationIndex controlStation ) const { return nullptr; }
        virtual AVX3::StandardControlSet* StandardControlSet() const { return nullptr; }
        virtual AVX3::ThreeAxisControlSet* ThreeAxisControlSet() const { return nullptr; }
        virtual AVX3::TargetedControlSet* TargetedControlSet() const { return nullptr; }
        virtual AVX3::NavigationControlSet* NavigationControlSet() const { return nullptr; }
        virtual AVX3::FireFightingControlSet* FireFightingControlSet() const { return nullptr; }

        virtual AVX3::SupportInterface* SupportInterface() const { return nullptr; }

        virtual AVX3::ElectricalSystemInterface* ElectricalSystemInterface() { return nullptr; }
        virtual const AVX3::ElectricalSystemInterface* ElectricalSystemInterface() const { return nullptr; }

        virtual AVX3::JetReverse* JetReverse() const { return nullptr; }
        virtual AVX3::JetSteering* JetSteering() const { return nullptr; }
        virtual AVX3::LocalDemandController* LocalDemandController() const { return nullptr; }
        virtual AVX3::IOExpander* IOExpander() const { return nullptr; }
        virtual AVX3::DirectPropulsionController* DirectPropulsionController() const { return nullptr; }
        virtual AVX3::PropulsionLine* PropulsionLine() const { return nullptr; }


        HamJet::Types::HJTypes::GUID28 UnitGUID() const { return _unitGUID; }
        void SetUnitGUID( HamJet::Types::HJTypes::GUID28 value ) { _unitGUID = value; }

        HamJet::Types::AVX3Types::DesignReference DesignReference() const { return _designReference; }
        void SetDesignReference( HamJet::Types::AVX3Types::DesignReference designReference )
        {
            bool changed = false;
            _designReference.DetectChange( changed, designReference );
            _designReferenceHasChanged = ( _designReferenceHasChanged || changed );
        }

        // Returns true if the value of DesignReference has been changed by
        // a call to SetDesignReference() since the last call to this function
        bool DesignReferenceHasChanged()
        {
            bool hasChanged = _designReferenceHasChanged;
            _designReferenceHasChanged = false;
            return hasChanged;
        }


    protected:
        void ClearDesignReference() { SetDesignReference( HamJet::Types::AVX3Types::DesignReference::Invalid ); }

        HamJet::Types::HJTypes::GUID28 _unitGUID;
        HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::AVX3Types::DesignReference> _designReference;
        bool _designReferenceHasChanged;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
