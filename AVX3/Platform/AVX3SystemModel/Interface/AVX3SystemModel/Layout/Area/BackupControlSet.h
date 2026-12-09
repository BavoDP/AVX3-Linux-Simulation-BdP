/// A Backup Control Set in the System Model - Will be linked to a Control Station.
/// Owns Sources for Backup Input; and is bound to a BIU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class ControlStation;


    /// A Backup Control Set in the System Model - Will be linked to a Control Station.
    /// Owns Sources for Backup Input; and is bound to a BIU.
    ///
    class BackupControlSet : public SystemFunction
    {
    public:
        BackupControlSet();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        void SetGearboxButtonIsShared( bool gearboxButtonIsShared ) { _gearboxButtonIsShared = gearboxButtonIsShared; }
        bool GearboxButtonIsShared() const { return _gearboxButtonIsShared; }

        void SetInputAvailable( bool inputAvailable ) { _inputAvailable = inputAvailable; }
        bool InputAvailable() { return _inputAvailable; }

        // Sources
        // ALL Sources are MANDATORY! If you don't need them, then you aren't involved in Backup Control at all...
        Source<HamJet::Types::HJTypes::ButtonState>& OnOff() { return _onOff; }
        Source<HamJet::Types::HJTypes::ButtonState>& GearboxInput() { return _gearboxInput; }
        Source<HamJet::Types::HJTypes::ButtonState>& RPMIncrement() { return _rpmIncrement; }
        Source<HamJet::Types::HJTypes::ButtonState>& RPMDecrement() { return _rpmDecrement; }
        Source<HamJet::Types::HJTypes::ButtonState>& SteeringIncrement() { return _steeringIncrement; }
        Source<HamJet::Types::HJTypes::ButtonState>& SteeringDecrement() { return _steeringDecrement; }
        Source<HamJet::Types::HJTypes::ButtonState>& ReverseIncrement() { return _reverseIncrement; }
        Source<HamJet::Types::HJTypes::ButtonState>& ReverseDecrement() { return _reverseDecrement; }

        // Model
        HamJet::Types::HJTypes::PropulsionLineLocation TargetPropulsionLine() { return _targetPropulsionLine; }
        void SetTargetPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation targetPropulsionLine ) { _targetPropulsionLine = targetPropulsionLine; }

        void SetParentControlStation( ControlStation& parent );

        ControlStation* ParentControlStation() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update BackupInput-related Sources by processing BackupButtonInput messages
        /// (expected from BIUConsole Nodes)
        static void UpdateBackupInputSources( const HamJet::Protocols::AVX3Protocol::BackupButtonInput& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Backup On/Off button source has been updated
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(BackupOnOffInputUpdated, Function)
        ///
        static void BackupOnOffInputUpdated( BackupControlSet& backupControlSet, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Backup Gearbox Input button source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(BackupGearboxInputUpdated, Function)
        ///
        static void BackupGearboxInputUpdated( BackupControlSet& backupControlSet, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Backup Inc/Dec Input button sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(BackupIncDecInputsUpdated, Function)
        ///
        static void BackupIncDecInputsUpdated( BackupControlSet& backupControlSet, const SourceEvents& eventFlags );


        // Properties
        bool _gearboxButtonIsShared;
        bool _inputAvailable;

        // Sources
        AVX3PotentialSourceData _backupButtonInputGroupData;
        // ALL Sources are MANDATORY! If you don't need them, then you aren't involved in Backup Control at all...
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _onOff;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _gearboxInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _rpmIncrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _rpmDecrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _steeringIncrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _steeringDecrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _reverseIncrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _reverseDecrement;

        // Model
        HamJet::Types::HJTypes::PropulsionLineLocation _targetPropulsionLine;

        ControlStation* _pparent;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
