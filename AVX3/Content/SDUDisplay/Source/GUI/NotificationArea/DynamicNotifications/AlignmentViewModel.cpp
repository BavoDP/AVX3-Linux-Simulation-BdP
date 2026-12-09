/// Class that models an Alignment notification in the GUI
///

// Includes
#include "AlignmentViewModel.h"
#include "Utilities.h"
#include "AVX3Types/Types.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

const char* AlignmentViewModel::_pName = "align";

AlignmentViewModel::AlignmentViewModel() :
StandardControlSetViewModel( _pName ),
_mode( _pName, "mode", static_cast<uint8_t>(AlignmentMode::Normal) ),
_text0( _pName, "text_0", "" ),
_text1( _pName, "text_1", "" )
{
}

void AlignmentViewModel::Refresh()
{
    StandardControlSetViewModel::Refresh();
    _mode.NotifyChanged();
    _text0.NotifyChanged();
    _text1.NotifyChanged();
}

bool AlignmentViewModel::SetMode( AlignmentMode mode )
{
    return _mode.SetValue( static_cast<uint8_t>( mode ) );
}

bool AlignmentViewModel::SetText( const char* value )
{
    auto alignmentMode = static_cast<AlignmentMode>( _mode.Value() );
    switch ( alignmentMode )
    {
        case AlignmentMode::SteeringOnly:
            return _text0.SetValue(value);
            break;
        case AlignmentMode::FullControlSet:
        case AlignmentMode::LeversOnly:
            return _text1.SetValue( value );
        case AlignmentMode::Normal:
        default:
            // Tried to set text before setting mode!
            _DEBUG_ASSERT_( false );
            return false;
            break;
    }
}

bool AlignmentViewModel::SetSteeringIsAligned( Alignment value )
{
    return _steering.SetValue( static_cast<uint8_t>( value ) );
}

bool AlignmentViewModel::SetReverse0IsAligned( Alignment value )
{
    return _reverse0.SetValue( static_cast<uint8_t>( value ) );
}

bool AlignmentViewModel::SetReverse1IsAligned( Alignment value )
{
    return _reverse1.SetValue(static_cast<uint8_t>( value ) );
}

bool AlignmentViewModel::SetThrottle0IsAligned( Alignment value )
{
    return _throttle0.SetValue( static_cast<uint8_t>( value ) );
}

bool AlignmentViewModel::SetThrottle1IsAligned( Alignment value )
{
    return _throttle1.SetValue( static_cast<uint8_t>( value ) );
}

bool AlignmentViewModel::SetCombined0IsAligned( Alignment value )
{
    return _combined0.SetValue( static_cast<uint8_t>( value ) );
}

bool AlignmentViewModel::SetCombined1IsAligned( Alignment value )
{
    return _combined1.SetValue( static_cast<uint8_t>( value ) );
}
