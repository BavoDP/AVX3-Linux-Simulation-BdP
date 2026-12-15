/// A Remote Control Set in the System Model.
/// Forms a base class for specific types of Remote Control Set - which will be linked to an
/// Operating Position.
/// Owns a Source for a Take Control Button; and is bound to anything with one of those.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class OperatingPosition;


    /// A Remote Control Set in the System Model.
    /// Forms a base class for specific types of Remote Control Set - which will be linked to an
    /// Operating Position.
    /// Owns a Source for a Take Control Button; and is bound to anything with one of those.
    ///
    class RemoteControlSet : public SystemFunction
    {
    public:
        RemoteControlSet();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        /// Override in inheriting classes to indicate which type of Control Set this is
        ///
        virtual HamJet::Types::HJTypes::ControlSetType Type() const = 0;

        /// Whether or not the Remote Control Set is being provided by provided by an External Controller (XCIU).
        /// If so, it will be part of an External Control Station.
        ///
        bool IsExternal() const;

        /// Whenever a RemoteControlSet becomes in-control (or not) the rates at which messages are sent change,
        /// and therefore the required Expiry times for the sources need to be updated.
        /// This is 'virtual' so that inheriting classes can override it to change their own sources.
        /// Inheriting classes may use 'CalculateSourceExpiryTime', and should then call 'SetSourceExpiryTime()'
        ///
        virtual void UpdateSourceExpiryTimes( bool inControl ) = 0;

        HamJet::Types::HJTypes::ControlSetIndex Index() const { return _index; }
        uint_fast8_t GlobalIndex() { return _globalIndex; }

        HamJet::Types::HJTypes::ControlSetLocation Location() const { return _location; }
        void SetLocation( HamJet::Types::HJTypes::ControlSetLocation location ) { _location = location; }

        // State
        bool IsInControl() const { return _isInControl; }
        void SetIsInControl( bool isInControl ) { _isInControl = isInControl; }

        // Sources
        // This Source is MANDATORY!
        Source<HamJet::Types::HJTypes::ButtonState>& TakeControlInput() { return _takeControlInput; }

        // Model
        OperatingPosition* ParentOperatingPosition() const { return _pparent; }


        // Message Handlers
        // -- None - Inheriting class is responsible for Updating the Source --

    protected:

        static uint16_t CalculateSourceExpiryTimes( bool inControl, uint16_t& newOvertime )
        {
            // We expect RemoteControlSet (and inheriting classes) messages to be sent at the
            // fast rate when In-Control, and slow rate (every 1s or on change) otherwise.

            newOvertime = inControl ? SystemConstraints::FastRateOvertime : SystemConstraints::SlowRateOvertime;
            return inControl ? SystemConstraints::FastRateExpiryTime : SystemConstraints::SlowRateExpiryTime;
        }

        void SetSourceExpiryTimes( uint16_t timeout, uint16_t overtime )
        {
            _takeControlInput.SetTimeout( timeout );
            _takeControlInput.SetOvertime( overtime );
        }


        // Triggers

        /// Indicates, to any handlers, that the Take Control Button source has been updated,
        /// or has been 'Ticked'
        /// NOTE that this is called by the inheriting class on Updates - this base class just
        /// deals with the 'Ticks'
        ///
        /// @attribute Trigger(TakeControlInputUpdated, Function)
        ///
        static void TakeControlInputUpdated( RemoteControlSet& controlSet, const SourceEvents& eventFlags );

        // Properties
        HamJet::Types::HJTypes::ControlSetIndex _index;
        uint8_t _globalIndex;

        // Model
        OperatingPosition* _pparent;

        // Sources
        // This Source is MANDATORY!
        AutoSource<HamJet::Types::HJTypes::ButtonState> _takeControlInput;

    private:
        // Properties
        HamJet::Types::HJTypes::ControlSetLocation _location;

        // State
        bool _isInControl;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
