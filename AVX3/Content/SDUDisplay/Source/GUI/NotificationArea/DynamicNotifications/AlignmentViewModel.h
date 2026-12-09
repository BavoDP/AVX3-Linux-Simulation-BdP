/// Class that models an Alignment notification in the GUI
///

#pragma once

// Includes
#include "GUI/StandardControlSetViewModel.h"

// Defines

// Types

namespace AVX3 {

class AlignmentViewModel : protected StandardControlSetViewModel
{
public:
    // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    enum class AlignmentMode
    {
        Normal = 0,
        SteeringOnly = 1,
        FullControlSet = 2,
        LeversOnly = 3,
    };

    // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    enum class Alignment
    {
        NotAligned = 0,
        AlignedWithTarget = 1,
        AlignedWithDefault = 2,
        AlignmentNotNecessary = 2
    };

    /// Construct an AlignmentViewModel
    ///
    AlignmentViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the Mode attribute
    ///
    bool SetMode( AlignmentMode mode );

    /// Set the text for this Notification to display
    /// Will automatically populate the correct attribute.
    /// The Mode attribute must be set first for this to work properly.
    ///
    bool SetText( const char* value );

    /// Set the state of the Steering attribute
    ///
    bool SetSteeringIsAligned( Alignment value );

    /// Set the state of the Reverse0 attribute
    ///
    bool SetReverse0IsAligned( Alignment value );

    /// Set the state of the Reverse1 attribute
    ///
    bool SetReverse1IsAligned( Alignment value );

    /// Set the state of the Throttle0 attribute
    ///
    bool SetThrottle0IsAligned( Alignment value );

    /// Set the state of the Throttle1 attribute
    ///
    bool SetThrottle1IsAligned( Alignment value );

    /// Set the state of the Combined0 attribute
    ///
    bool SetCombined0IsAligned( Alignment value );

    /// Set the state of the Combined1 attribute
    ///
    bool SetCombined1IsAligned( Alignment value );

private:
    static const char* _pName;

    GUIAttribute<uint8_t> _mode;
    GUIAttribute<const char*> _text0;
    GUIAttribute<const char*> _text1;

};
}
