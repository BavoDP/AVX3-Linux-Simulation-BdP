/// Propulsion-Line Error Controller.
/// Owns Sources for Error Controller interface; and is linked to a PropulsionLine -
/// which is bound to a PCU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class PropulsionLine;


    /// Propulsion-Line Error Controller.
    /// Owns Sources for Error Controller interface; and is linked to a PropulsionLine -
    /// which is bound to a PCU.
    ///
    class PropulsionErrorController : public ChildSystemFunction<PropulsionLine>
    {
    public:
        PropulsionErrorController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them
        // PENDING:(WLF:) We would like these to return const&, but that requires many other
        // things to become 'const'. Make it so at the first available opportunity...
        // See Review:(1572) http://hamctl-reviewboard/reviews/r/1572/
        using ErrorListSource = ListSource<ErrorListItem>;
        ErrorListSource& PropulsionLineErrorList() { return _propulsionLineErrorList; }
        ErrorListSource& BackupErrorList() { return _backupErrorList; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update PropulsionLineErrorList Sources by processing PropulsionLineErrorPage messages
        /// (expected from PCUPropulsionLine Nodes)
        static void UpdatePropulsionLineErrorList( const HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update BackupErrorList Sources by processing BackupErrorPage messages
        /// (expected from PCUBackupControl Nodes)
        /// Trigger is ALWAYS pulled for these
        static void UpdateBackupErrorList( const HamJet::Protocols::AVX3Protocol::BackupErrorPage& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Propulsion-line Error lLst source has been updated,
        /// or has been 'Ticked'
        /// Here for completeness, but not actually used - we just Poll
        ///
        /// @attribute Trigger(PropulsionLineErrorListUpdated, Function)
        ///
        static void PropulsionLineErrorListUpdated( PropulsionErrorController& propulsionErrorController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Backup Error List source has been updated,
        /// or has been 'Ticked'
        /// Here for completeness, but not actually used - we just Poll
        ///
        /// @attribute Trigger(BackupErrorListUpdated, Function)
        ///
        static void BackupErrorListUpdated( PropulsionErrorController& propulsionErrorController, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        AutoListSource<ErrorListItem, HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage::MaxTotalNumberOfErrorsPresent> _propulsionLineErrorList;
        AutoListSource<ErrorListItem, HamJet::Protocols::AVX3Protocol::BackupErrorPage::MaxTotalNumberOfErrorsPresent> _backupErrorList;
    };

}
