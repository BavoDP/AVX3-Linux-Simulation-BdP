/// Class that models steering, dual reverse and dual throttle state (input/demand/feedback/output) for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HJTypes/Types.h"

// Defines

// Types

namespace AVX3 {

class StandardControlSetViewModel : public ViewModel
{
public:
    /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    enum class LeverType : uint8_t
    {
        Unknown = 0,
        Separate = 1,
        Combined = 2,
        Mixed = 3
    };

    /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    enum class MixedLeverOrientation : uint8_t
    {
        Unknown = 0,
        ThrottleRight = 1,
        ThrottleLeft = 2,
        ThrottleOuter = 3,
        ThrottleInner = 4,
        DualThrottleRight = 5,
        DualThrottleLeft = 6
    };

    /// Construct a StandardControlSet ViewModel with a given name
    ///
    StandardControlSetViewModel( const char* name );

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the Steering attribute
    ///
    bool SetSteering( HamJet::Types::HJTypes::SignalBipolar value );

    /// Set the state of the Reverse0 attribute
    ///
    bool SetReverse0( HamJet::Types::HJTypes::SignalBipolar value );

    /// Set the state of the Reverse1 attribute
    ///
    bool SetReverse1( HamJet::Types::HJTypes::SignalBipolar value );

    /// Set the state of the Throttle0 attribute
    ///
    bool SetThrottle0( HamJet::Types::HJTypes::Signal value );

    /// Set the state of the Throttle1 attribute
    ///
    bool SetThrottle1( HamJet::Types::HJTypes::Signal value );

    /// Set the state of the LeverType attribute
    ///
    bool SetLeverType( LeverType value );

    /// Set the state of the LeverType attribute
    ///
    bool SetMixedLeverOrientation( MixedLeverOrientation value );

    /// Set the state of the Combined0 attribute
    ///
    bool SetCombined0( HamJet::Types::HJTypes::SignalBipolar value );

    /// Set the state of the Combined1 attribute
    ///
    bool SetCombined1( HamJet::Types::HJTypes::SignalBipolar value );

protected:
    static const int8_t _SteeringError = INT8_MAX;
    static const int8_t _ReverseError = INT8_MAX;
    static const uint8_t _ThrottleError = UINT8_MAX;
    static const int8_t _CombinedError = INT8_MAX;

    // The attributes of this ViewModel
    // Note these are all -100 to +100, or 0 to +100 with room for error values
    GUIAttribute<int8_t> _steering;
    GUIAttribute<int8_t> _reverse0;
    GUIAttribute<int8_t> _reverse1;
    GUIAttribute<uint8_t> _throttle0;
    GUIAttribute<uint8_t> _throttle1;
    GUIAttribute<uint8_t> _leverType;
    GUIAttribute<uint8_t> _mixedLeverOrientation;
    GUIAttribute<int8_t> _combined0;
    GUIAttribute<int8_t> _combined1;

};
}
