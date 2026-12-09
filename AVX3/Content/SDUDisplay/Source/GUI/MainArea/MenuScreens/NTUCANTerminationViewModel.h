/// Class that models the NTU CAN Termination in the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class NTUCANTerminationViewModel : public ViewModel
{
public:
    /// Construct a NTUCANTerminationStatusViewModel
    ///
    NTUCANTerminationViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the Updating attribute
    ///
    bool SetUpdating( bool value );

    /// Set the state of the NTUs visible attribute
    ///
    bool SetNTUsVisible( bool value );

    /// Set the state of the NTU0 Label attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumESSIDLength
    ///
    bool SetNTU0Label( const char* pvalue );

    /// Set the state of the NTU0 CAN Termination State attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumPasskeyLength
    ///
    bool SetNTU0CANTerminationState( const char* pvalue );

    /// Set the state of the NTU1 Label attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumESSIDLength
    ///
    bool SetNTU1Label( const char* pvalue );

    /// Set the state of the NTU1 CAN Termination State attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumPasskeyLength
    ///
    bool SetNTU1CANTerminationState( const char* pvalue );

    /// The maximum lengths of the char* attributes (including terminating '\0')
    static const uint32_t MaximumLabelLength = 22;

private:
    char _ntu0LabelBuffer[MaximumLabelLength];
    char _ntu0CANTerminationStateBuffer[MaximumLabelLength];
    char _ntu1LabelBuffer[MaximumLabelLength];
    char _ntu1CANTerminationStateBuffer[MaximumLabelLength];

    const char* _pName = "ntu_can_termination";

    // The attributes of this ViewModel
    // Note that to have attributes with enum values, uint32_t is used,
    // but the interface is specified as the enum. This allows the GUIAttribute
    // template class to automatically put them in messages
    GUIAttribute<bool> _updating;
    GUIAttribute<bool> _ntusVisible;
    GUIAttribute<const char*> _ntu0Label;
    GUIAttribute<const char*> _ntu0CANTerminationState;
    GUIAttribute<const char*> _ntu1Label;
    GUIAttribute<const char*> _ntu1CANTerminationState;

};
}
