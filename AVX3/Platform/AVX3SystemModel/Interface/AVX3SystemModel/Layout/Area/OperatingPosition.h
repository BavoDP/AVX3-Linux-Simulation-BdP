/// An Operating Position in the System Model - Will be linked to a Control Station.
/// Has Lists of RemoteControlSets.
/// Can also serve as a parent for the Operator HMI Source Owner.
///

#pragma once

// Includes
#include "HamRTime/Collections/Vector.h"

#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Layout/Area/TargetedControlSet.h"
#include "AVX3SystemModel/Layout/Area/NavigationControlSet.h"
#include "AVX3SystemModel/Layout/Area/OperatorHMI.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class ControlStation;


    /// An Operating Position in the System Model - Will be linked to a Control Station.
    /// Has Lists of RemoteControlSets.
    /// Can also serve as a parent for the Operator HMI Source Owner.
    ///
    class OperatingPosition : public ISystemFunction
    {
    public:
        OperatingPosition();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        /// An abstract Source Owner - while the Operator HMIs will be bound to a SDU, the Operating Position itself
        /// cannot be relied upon to be uniquely bound to any single unit.
        /// @see ISystemFunction::BoundUnit
        const Unit* BoundUnit() const override { return nullptr; }

        // Properties
        HamJet::Types::HJTypes::OperatingPositionIndex Index() const { return _index; }

        // Sources
        // NO Sources of its own...

        // Model
        void SetParentControlStation( ControlStation& parent );
        ControlStation* ParentControlStation() { return _pparent; }
        const ControlStation* ParentControlStation() const { return _pparent; }

        void AddOperatorHMI( OperatorHMI& operatorHMI );
        void AddNotificationIndicator( NotificationIndicator& notificationIndicator );
        void AddNavigationControlSet( NavigationControlSet& controlSet );
        void AddStandardControlSet( StandardControlSet& controlSet );
        void AddThreeAxisControlSet( ThreeAxisControlSet& controlSet );
        void AddTargetedControlSet( TargetedControlSet& controlSet );

        using RemoteControlSetVector = HamJet::RTE::Collections::ReferenceVector<RemoteControlSet,
                                                                                 SystemConstraints::MaximumRemoteControlSetsPerOperatingPosition>;

        RemoteControlSetVector& RemoteControlSets() { return _remoteControlSets; }
        const RemoteControlSetVector& RemoteControlSets() const { return _remoteControlSets; }
        uint_fast8_t StandardControlSetCount() { return _nstandardControlSets; }
        uint_fast8_t ThreeAxisControlSetCount() { return _nthreeAxisControlSets; }
        uint_fast8_t TargetedControlSetCount() { return _ntargetedControlSets; }
        uint_fast8_t NavigationControlSetCount() { return _nnavigationControlSets; }

        // There can be more than one HMI at an Operating Position, but only one of each Role.
        using OperatorHMIVector = HamJet::RTE::Collections::ReferenceVector<OperatorHMI,
                                                                            SystemConstraints::MaximumOperatorHMIsPerOperatingPosition>;
        const OperatorHMIVector& OperatorHMIs() const { return _operatorHMIs; }
        // Will return nullptr in the case of the Role not being present
        const OperatorHMI* OperatorHMIWithRole( HamJet::Types::AVX3Types::OperatorHMIRole role ) const;

        void SetIsAftFacing( bool isAftFacing ) { _isAftFacing = isAftFacing; }
        const bool IsAftFacing() const { return _isAftFacing; }
        /// Is an Associated Operator HMI fitted?
        /// These are additional Operator HMIs associated with this Operating Position, generally provided by a source
        /// external to AVX3, interfaced via the XCIU.
        /// This property exists as well as the optional Associated Operator HMI model item itself,
        /// because the XCIU needs to know whether the Operating Position has one, but doesn't need to actually build it.
        ///
        void SetAssociatedOperatorHMIIsFitted( bool isFitted ) { _associatedOperatorHMIIsFitted = isFitted; }
        bool AssociatedOperatorHMIIsFitted() const { return _associatedOperatorHMIIsFitted; }

        void SetFiFiIsAllowed( bool fifiIsAllowed ) { _fifiIsAllowed = fifiIsAllowed; }
        const bool FiFiIsAllowed() const { return _fifiIsAllowed; }

        OperatorHMI* AssociatedOperatorHMI() { return _passociatedOperatorHMI; }
        void SetAssociatedOperatorHMI( OperatorHMI& associatedHMI )
        {
            _passociatedOperatorHMI = &associatedHMI;
            _passociatedOperatorHMI->SetParent( *this );
        }

        using NotificationIndicatorVector = HamJet::RTE::Collections::ReferenceVector<NotificationIndicator,
                                                                            SystemConstraints::MaximumNotificationIndicatorsPerOperatingPosition>;
        const NotificationIndicatorVector& NotificationIndicators() const { return _notificationIndicators; }

    private:
        // Properties
        HamJet::Types::HJTypes::OperatingPositionIndex _index;

        // Sources
        // NO Sources of its own...

        // Model
        ControlStation* _pparent;

        RemoteControlSetVector _remoteControlSets;

        uint8_t _nstandardControlSets;
        uint8_t _nthreeAxisControlSets;
        uint8_t _ntargetedControlSets;
        uint8_t _nnavigationControlSets;

        bool _isAftFacing;
        bool _fifiIsAllowed;

        // Linked Source Owners
        OperatorHMIVector _operatorHMIs;
        NotificationIndicatorVector _notificationIndicators;

        bool _associatedOperatorHMIIsFitted;
        OperatorHMI* _passociatedOperatorHMI;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
