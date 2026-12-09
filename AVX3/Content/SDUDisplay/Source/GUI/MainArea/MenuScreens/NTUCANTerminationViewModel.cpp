/// Class that models the NTU CAN Termination in the GUI
///

// Includes
#include "NTUCANTerminationViewModel.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Diagnostics/Debug.h"
#include <stdio.h>

using namespace AVX3;

NTUCANTerminationViewModel::NTUCANTerminationViewModel() :
    _updating( _pName, "updating", true),
    _ntusVisible( _pName, "ntusVisible", false ),
    _ntu0Label( _pName, "ntu0Label", ""),
    _ntu0CANTerminationState( _pName, "ntu0CANTerminationState", ""),
    _ntu1Label( _pName, "ntu1Label", ""),
    _ntu1CANTerminationState( _pName, "ntu1CANTerminationState", "")
{
    // No need to initialise the char buffers here
    // as they won't be used before they're set
}

void NTUCANTerminationViewModel::Refresh()
{
    // No need to NotifyChanged here
    // as that is done when Set
}

bool NTUCANTerminationViewModel::SetUpdating( bool value )
{
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _updating.SetValue( value );
    return _updating.NotifyChanged();
}

bool NTUCANTerminationViewModel::SetNTUsVisible( bool value )
{
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _ntusVisible.SetValue( value );
    return _ntusVisible.NotifyChanged();
}

bool NTUCANTerminationViewModel::SetNTU0Label( const char* value )
{
    if ( value == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    // Copy in the value buffer
    HamJet::RTE::Utilities::StringHelper::Copy( _ntu0LabelBuffer, MaximumLabelLength, value );
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _ntu0Label.SetValue( _ntu0LabelBuffer );
    return _ntu0Label.NotifyChanged();
}

bool NTUCANTerminationViewModel::SetNTU0CANTerminationState( const char* value )
{
    if ( value == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    // Copy in the value buffer
    HamJet::RTE::Utilities::StringHelper::Copy( _ntu0CANTerminationStateBuffer, MaximumLabelLength, value );
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _ntu0CANTerminationState.SetValue( _ntu0CANTerminationStateBuffer );
    return _ntu0CANTerminationState.NotifyChanged();
}

bool NTUCANTerminationViewModel::SetNTU1Label( const char* value )
{
    if ( value == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    // Copy in the value buffer
    HamJet::RTE::Utilities::StringHelper::Copy( _ntu1LabelBuffer, MaximumLabelLength, value );
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _ntu1Label.SetValue( _ntu1LabelBuffer );
    return _ntu1Label.NotifyChanged();
}

bool NTUCANTerminationViewModel::SetNTU1CANTerminationState( const char* value )
{
    if ( value == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    // Copy in the value buffer
    HamJet::RTE::Utilities::StringHelper::Copy( _ntu1CANTerminationStateBuffer, MaximumLabelLength, value );
    // We need to NotifyChanged after setting the buffer as the GUIAttribute won't
    _ntu1CANTerminationState.SetValue( _ntu1CANTerminationStateBuffer );
    return _ntu1CANTerminationState.NotifyChanged();
}
