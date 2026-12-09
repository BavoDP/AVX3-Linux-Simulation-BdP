/// An external Alarm Ack Or Silence HMI that is associated with an AVX Control Station,
/// and is bound to an XCIU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class SystemModel;


    /// AssociatedAlarmAckOrSilenceHMI.
    /// Owns Sources for AlarmAckOrSilence Control, and is bound to an XCIU by Unit GUID.
    /// Can only be bound in the System model of an SDU
    ///
    class AssociatedAlarmAckOrSilenceHMI : public SystemFunction
    {
    public:
        AssociatedAlarmAckOrSilenceHMI();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties

        // Sources
        // Button Input Sources
        Source<HamJet::Types::HJTypes::ButtonState>& AlarmAckOrSilenceInput() { return _alarmAckOrSilenceInput; }
        const Source<HamJet::Types::HJTypes::ButtonState>& AlarmAckOrSilenceInput() const { return _alarmAckOrSilenceInput; }


        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() const { return _pparentSystem; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update AssociatedAlarmAckOrSilenceButtonInputs Sources by processing OperatorHMIButtonInput messages
        /// (expected from SDUConsole Nodes)
        static void UpdateAssociatedAlarmAckOrSilenceButtonInputs( const HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// @attribute Trigger(AssociatedAlarmAckOrSilenceButtonInputUpdated, Function)
        ///
        static void AssociatedAlarmAckOrSilenceButtonInputUpdated( AssociatedAlarmAckOrSilenceHMI& sender, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AutoSource<HamJet::Types::HJTypes::ButtonState> _alarmAckOrSilenceInput;

        // Model
        SystemModel* _pparentSystem;

    };

}
