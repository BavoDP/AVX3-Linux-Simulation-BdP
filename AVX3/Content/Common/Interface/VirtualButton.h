#pragma once

#include "HJTypes/Types.h"
#include "HamRTime/Utilities/ChangeDetection.h"

namespace AVX3
{
    // A Virtual Button that can support different underlying enum types, as long as they can represent the states "IsUp", "IsPressed" and "IsNotFitted".
    // This currently includes ButtonState and Discrete. Adding more types requires some simple boilerplate in the .cpp.
    // This Generic implementation does not support HoldButton, as there is no "IsHeld" common to Discrete.
    // HoldButton is instead added in as a new method of the ButtonState based VirtualButton implementation.
    template<typename T>
    class GenericVirtualButton
    {
    public:
        GenericVirtualButton() :
            _currentState( HamJet::Types::Default<T>() ),
            _sendCount( 0 )
        { }

        // 'Press' the Button for 2 x 100 ms sends. Then it will return to 'Up'.
        // NOTE that each 'Press' has a distinct cycle - the button protects itself from being continually 'Pressed' and never
        // being allowed to go back 'Up'...
        bool PressButton();
        // Force the Button to the 'Up' state immediately
        void ReleaseButton();
        // Revert the Button to 'Not Fitted'
        void UnfitButton();

        T State() const { return _currentState; }

        bool SendRequired() const { return _sendCount != 0; }
        void RegisterSend();

        void Read( T& state, bool& sendRequired ) const;

    protected:
        T _currentState;
        uint8_t _sendCount;

    private:
        static constexpr uint_fast8_t _IsPressedSendCount = 2;
    };

    class VirtualButton : public GenericVirtualButton<HamJet::Types::HJTypes::ButtonState>
    {
    public:
        VirtualButton() = default;

        // 'Hold' the Button for 3 (or 10) x 100 ms sends. Then it will return to 'Up'.
        // NOTE that each 'Hold' has a distinct cycle - the button protects itself from being continually 'Held' and never
        // being allowed to go back 'Up'...
        bool HoldButton( bool isLongHold = false );

    private:
        static constexpr uint_fast8_t _IsHeldSendCount = 3;
        static constexpr uint_fast8_t _IsHeldSendCountLong = 10;
    };

    template<typename T>
    class ChangeDetectingVirtualButton : public VirtualButton
    {
    public:
        ChangeDetectingVirtualButton() = default;

        HamJet::RTE::Utilities::ChangeDetector<T> Value;
    };

    using DiscreteVirtualButton = GenericVirtualButton<HamJet::Types::HJTypes::Discrete>;

}
