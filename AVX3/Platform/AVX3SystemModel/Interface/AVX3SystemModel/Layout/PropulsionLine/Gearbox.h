/// Gearbox.
/// Owns Sources for Gearbox interface; and is linked to a PropulsionLine -
/// which is bound to a PCU or CCU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;


    /// Gearbox.
    /// Owns Sources for Gearbox interface; and is linked to a PropulsionLine -
    /// which is bound to a PCU.
    ///
    class Gearbox : public ChildSystemFunction<PropulsionLine>
    {
    public:
        Gearbox();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // ALL Gearbox Sources are MANDATORY! If you don't need them, then you aren't involved in Gearbox Control at all...
        const Source<HamJet::Types::HJTypes::GearboxState>& ControlGearboxFeedback() const { return _controlGearboxFeedback; }
        const Source<bool>& ShiftInhibitPinState() const { return _shiftInhibitPinState; }
        const Source<bool>& ShiftIsInhibited()const { return _shiftIsInhibited; }

        // Model


        // Source Updaters - Update Sources by processing incoming messages
        // Non-static: these are called via the owning Propulsion-Line's static Update functions, not by the Application's
        // Source Manager.

        /// Update ControlGearboxFeedback Sources by processing PropulsionControlFeedback messages
        ///
        void UpdateControlGearboxFeedback( const HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback& message,
                                           uint8_t sourceNetwork, bool pullTrigger );

        /// Update ControlGearboxFeedback Sources by processing PropulsionVectorControlFeedback messages
        ///
        void UpdateControlGearboxFeedback( const HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback& message,
                                           uint8_t sourceNetwork, bool pullTrigger );

        /// Update GearboxControlAvailability Sources by processing PropulsionLineStatus messages
        ///
        void UpdateGearboxControlAvailability( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                               uint8_t sourceNetwork, bool pullTrigger );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Control Gearbox Feedback sources have been updated,
        /// or have been 'Ticked'.
        ///
        /// @attribute Trigger(ControlGearboxFeedbackUpdated, Function)
        ///
        static void ControlGearboxFeedbackUpdated( Gearbox& gearbox, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Gearbox Control Availability ('Status') sources have been updated,
        /// or have been 'Ticked'.
        ///
        /// @attribute Trigger(GearboxShiftInhibitUpdated, Function)
        ///
        static void GearboxShiftInhibitUpdated( Gearbox& gearbox, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AutoSource<HamJet::Types::HJTypes::GearboxState> _controlGearboxFeedback;

        AVX3PotentialSourceData _gearboxStatusGroupData;
        // These sources all travel in the Propulsion Line Status message - so they can be grouped together
        GroupedAutoSource<bool> _shiftInhibitPinState;
        GroupedAutoSource<bool> _shiftIsInhibited;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
