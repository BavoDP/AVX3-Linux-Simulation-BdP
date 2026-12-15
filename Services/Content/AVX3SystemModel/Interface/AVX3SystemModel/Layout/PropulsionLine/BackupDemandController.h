/// BackupDemandController.
/// Owns Sources for Backup Demand Control; and is linked to a PropulsionLine -which is
/// bound to a PCU.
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
    class PropulsionLine;


    /// BackupDemandController
    /// Owns Sources for Backup Demand Control, and is linked to a PropulsionLine, which is
    /// bound to a PCU.
    ///
    class BackupDemandController : public ChildSystemFunction<PropulsionLine>
    {
    public:
        BackupDemandController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        /// Whenever a BackupDemandController starts or stops being in control (when the PropulsionLine Mode is Backup)
        /// the rates at which messages are sent change, and therefore the required Expiry times for
        /// the sources need to be updated...
        ///
        void SetIsInControl( bool inControl );

        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them
        Source<HamJet::Types::HJTypes::IncDec>& BackupSteeringIncDecDemand() { return _backupSteeringIncDecDemand; }
        Source<HamJet::Types::HJTypes::IncDec>& BackupReverseIncDecDemand() { return _backupReverseIncDecDemand; }
        Source<HamJet::Types::HJTypes::IncDec>& BackupThrottleIncDecDemand() { return _backupThrottleIncDecDemand; }
        Source<HamJet::Types::HJTypes::Discrete>& BackupThrottleIncrementDemand() { return _backupThrottleIncrementDemand; }
        Source<HamJet::Types::HJTypes::Discrete>& BackupThrottleDecrementDemand() { return _backupThrottleDecrementDemand; }
        Source<HamJet::Types::HJTypes::GearboxState>& BackupGearboxDemand() { return _backupGearboxDemand; }
        Source<bool>& RequestingBackup() { return _requestingBackup; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update BackupPropulsionDemand Sources by processing BackupPropulsionDemand messages
        /// (expected from PCUBackupControl Nodes)
        static void UpdateBackupPropulsionDemand( const HamJet::Protocols::AVX3Protocol::BackupPropulsionDemand& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the BackupPropulsionDemand sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(BackupPropulsionDemandUpdated, Function)
        ///
        static void BackupPropulsionDemandUpdated( BackupDemandController& backupDemandController, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _backupPropulsionDemandGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> _backupSteeringIncDecDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> _backupReverseIncDecDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> _backupThrottleIncDecDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> _backupThrottleIncrementDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> _backupThrottleDecrementDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::GearboxState> _backupGearboxDemand;
        GroupedAutoSource<bool> _requestingBackup;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
