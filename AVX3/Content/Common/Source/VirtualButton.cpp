#include "VirtualButton.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::RTE;

namespace
{
    // Discrete and ButtonState are compatible semantically, but do not share naming, so we can't use duck typing in the implementation templates.
    // Instead, we provide a set of variable templates to give the implementation here a common language.
    template<typename T>
    constexpr T IsUpValue;
    template<typename T>
    constexpr T IsPressedValue;
    template<typename T>
    constexpr T IsNotFittedValue;
    // Virtual Buttons never generate Error values

    // ButtonState:
    template<>
    constexpr auto IsUpValue<HJTypes::ButtonState> = HJTypes::ButtonState::IsUp;
    template<>
    constexpr auto IsPressedValue<HJTypes::ButtonState> = HJTypes::ButtonState::IsPressed;
    template<>
    constexpr auto IsNotFittedValue<HJTypes::ButtonState> = HJTypes::ButtonState::IsNotFitted;

    // Discrete:
    template<>
    constexpr auto IsUpValue<HJTypes::Discrete> = HJTypes::Discrete::Off;
    template<>
    constexpr auto IsPressedValue<HJTypes::Discrete> = HJTypes::Discrete::On;
    template<>
    constexpr auto IsNotFittedValue<HJTypes::Discrete> = HJTypes::Discrete::NotFitted;
}

namespace AVX3
{
    template<typename T>
    bool GenericVirtualButton<T>::PressButton()
    {
        if ( ( ( IsUpValue<T> == _currentState ) && !SendRequired() ) ||
             ( IsNotFittedValue<T> == _currentState ) )
        {
            _currentState = IsPressedValue<T>;

            // An extra send will happen on the return to "Is Up"
            _sendCount = _IsPressedSendCount;
            return true;
        }
        return false;
    }

    template<typename T>
    void GenericVirtualButton<T>::ReleaseButton()
    {
        // Set to 2 on change so we send on the next 2 Ticks regardless
        _sendCount = ( IsUpValue<T> == _currentState ) ? 0 : 2;
        _currentState = IsUpValue<T>;
    }

    template<typename T>
    void GenericVirtualButton<T>::UnfitButton()
    {
        // Set to 1 on change so we send on the next Tick regardless
        _sendCount = ( IsNotFittedValue<T> == _currentState ) ? 0 : 1;
        _currentState = IsNotFittedValue<T>;
    }

    template<typename T>
    void GenericVirtualButton<T>::RegisterSend()
    {
        if ( _sendCount != 0 )
        {
            // Only call ReleaseButton when the button is actually fitted. Otherwise it will reset a button that was previously "Unfitted".
            // We don't want to change ReleaseButton's behaviour, because we depend on it when we do want to reset a button.
            // We still want the _sendCount to be decremented here even in this case, so this check is deliberately after the decrement.
            if ( ( --_sendCount == 0 ) &&
                 ( _currentState != IsNotFittedValue<T> ) )
            {
                ReleaseButton();
            }
        }
    }

    template<typename T>
    void GenericVirtualButton<T>::Read( T& state, bool& sendRequired ) const
    {
        state = _currentState;
        if ( SendRequired() )
        {
            sendRequired = true;
        }
    }

    // Currently only 2 implementations, so explicitly instantiate them here to keep the implementation in the .cpp
    template class GenericVirtualButton<HamJet::Types::HJTypes::Discrete>;
    template class GenericVirtualButton<HamJet::Types::HJTypes::ButtonState>;

    bool VirtualButton::HoldButton( bool isLongHold /*=false*/ )
    {
        if ( ( ( HJTypes::ButtonState::IsUp == _currentState ) && !SendRequired() ) ||
             ( HJTypes::ButtonState::IsNotFitted == _currentState ) || isLongHold )
        {
            _currentState = HJTypes::ButtonState::IsHeld;
            // An extra send will happen on the return to "Is Up"
            _sendCount = isLongHold ? _IsHeldSendCountLong : _IsHeldSendCount;
            return true;
        }
        return false;
    }
}
