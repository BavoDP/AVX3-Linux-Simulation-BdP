/// A Control Station in the System Model - Will be linked to an Area.
/// Has Lists of OperatingPositions, BackupControlSets, and SupportInterfaces; and is not bound
/// to any Unit.
/// It also has a list of SharedGearboxInputs which are each bound to their own PCU.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HJTypes/Flags.h"

#include "HamRTime/Collections/Vector.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Layout/Area/OperatingPosition.h"
#include "AVX3SystemModel/Layout/Area/BackupControlSet.h"
#include "AVX3SystemModel/Layout/Area/SharedGearboxInput.h"
#include "AVX3SystemModel/Layout/Area/FireFightingControlSet.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/SupportInterface.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Area;

    // PENDING: Replace with a HamJet Type or similar
    using GlobalControlStationIndex = uint_fast8_t;
    static constexpr GlobalControlStationIndex GlobalControlStationIndexNone = UINT8_MAX;

    /// A Control Station in the System Model - Will be linked to an Area.
    /// Has Lists of OperatingPositions, BackupControlSets, and SupportInterfaces; and is not bound
    /// to any Unit.
    /// It also has a list of SharedGearboxInputs which are each bound to their own PCU.
    ///
    class ControlStation : public ISystemFunction
    {
    public:
        explicit ControlStation( bool isExternal = false );

        /// @see ISystemFunction::Tick()
        ///
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        /// Abstract Source Owner - not directly bound to any Unit.
        /// @see ISystemFunction::BoundUnit
        ///
        const Unit* BoundUnit() const override { return nullptr; }


        // Properties
        /// Whether or not the Control Station is provided by an External Controller (XCIU).
        /// This is set at construction and never changed.
        ///
        const bool IsExternal;
        HamJet::Types::HJTypes::ControlStationIndex Index() const { return _index; }
        GlobalControlStationIndex GlobalIndex() const { return _globalIndex; }
        HamJet::Types::HJTypes::AreaIndex AreaIndex() const;

        void SetAutopilotAllowed( bool autopilotAllowed ) { _autopilotAllowed = autopilotAllowed; }
        /// NOTE that this may be Overridden:
        /// - IF The Station is In-Control
        /// - FROM the In-Control Operating Position (IF it exists AND has an Operator HMI attached)
        /// - IF the Source is current and valid and not "Not Fitted" ("Not Fitted" means "No Override" - i.e. use the original value from Binding)
        /// Otherwise this returns the original value set at Binding.
        ///
        bool AutopilotAllowed() const;

        void SetIgnoreLock( bool ignoreLock ) { _ignoreLock = ignoreLock; }
        bool IgnoreLock() const { return _ignoreLock; }

        void SetDPxIsAllowedFlags( HamJet::Types::HJTypes::DPPriorityFlags value ) { _dpxAllowedFlags = value; }
        HamJet::Types::HJTypes::DPPriorityFlags DPxIsAllowedFlags() const { return _dpxAllowedFlags; }

        void SetName( HamJet::Types::HJTypes::ControlStationName name ) { _name = name; }
        HamJet::Types::HJTypes::ControlStationName Name() const { return _name; }

        // State
        bool IsInControl() const { return _isInControl; }
        void SetIsInControl( bool isInControl, HamJet::Types::HJTypes::OperatingPositionIndex inControlOperatingPositionIndex =
                                                                                            HamJet::Types::HJTypes::OperatingPositionIndex::None )
        {
            _isInControl = isInControl;
            _operatingPositionInControlIndex = isInControl ? inControlOperatingPositionIndex
                                                           : HamJet::Types::HJTypes::OperatingPositionIndex::None;
        }

        // Sources
        // NO Sources...

        // Model
        void SetParentArea( Area& parent );
        Area* ParentArea() { return _pparent; }
        const Area* ParentArea() const { return _pparent; }

        using OperatingPositionVector = HamJet::RTE::Collections::ReferenceVector<OperatingPosition,
                                                                                SystemConstraints::MaximumOperatingPositionsPerControlStation>;
        using BackupControlSetVector = HamJet::RTE::Collections::ReferenceVector<BackupControlSet,
                                                                               SystemConstraints::MaximumBackupControlSetsPerControlStation>;
        using SharedGearboxInputVector = HamJet::RTE::Collections::ReferenceVector<SharedGearboxInput,
                                                                                 SystemConstraints::MaximumBackupControlSetsPerControlStation>;
        using FireFightingControlSetVector = HamJet::RTE::Collections::ReferenceVector<FireFightingControlSet,
                                                                               SystemConstraints::MaximumFireFightingControlSetsPerControlStation>;
        using SupportInterfaceVector = HamJet::RTE::Collections::ReferenceVector<SupportInterface,
                                                                               SystemConstraints::MaximumOperatingPositionsPerControlStation>;

        OperatingPositionVector& OperatingPositions() { return _operatingPositions; }
        const OperatingPositionVector& OperatingPositions() const { return _operatingPositions; }
        BackupControlSetVector& BackupControlSets() { return _backupControlSets; }
        SharedGearboxInputVector& SharedGearboxInputs() { return _sharedGearboxInputs; }
        FireFightingControlSetVector& FireFightingControlSets() { return _fireFightingControlSets; }
        SupportInterfaceVector& SupportInterfaces() { return _supportInterfaces; }

    private:
        // Triggers
        // -- None --

        // Properties
        HamJet::Types::HJTypes::ControlStationIndex _index;
        GlobalControlStationIndex _globalIndex;

        bool _autopilotAllowed;
        bool _ignoreLock;
        HamJet::Types::HJTypes::DPPriorityFlags _dpxAllowedFlags;
        HamJet::Types::HJTypes::ControlStationName _name;

        // State
        bool _isInControl;
        // We track this to allow Overrides of "Autopilot Is Allowed" from the In-Control Operating Position
        HamJet::Types::HJTypes::OperatingPositionIndex _operatingPositionInControlIndex;

        // Sources
        // NO Sources...

        // Model
        Area* _pparent;

        OperatingPositionVector _operatingPositions;
        BackupControlSetVector _backupControlSets;
        SharedGearboxInputVector _sharedGearboxInputs;
        FireFightingControlSetVector _fireFightingControlSets;
        SupportInterfaceVector _supportInterfaces;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
