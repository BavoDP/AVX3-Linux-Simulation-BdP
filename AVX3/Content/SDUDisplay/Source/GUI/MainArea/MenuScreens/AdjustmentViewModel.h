/// Class that models the View of an Adjustment.
///
/// @file   AdjustmentViewModel.h
/// @date   07/11/2018
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "SettingsModel.h"

// Defines

// Types

namespace AVX3 {

class AdjustmentViewModel : public ViewModel
{
public:

    /// Construct an AdjustmentViewModel
    /// There is intended to be only one of these,
    /// which can handle all Adjustments (as there is only ever one on screen at once)
    ///
    AdjustmentViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the Type of the Adjustment
    ///
    bool SetType( SettingsModel::AdjustmentViewType value );

    /// Set the Title of the Adjustment.
    /// Note this will only copy the pointer, not the content,
    /// so the pointer given must have a long lifetime and not be
    /// altered after setting.
    ///
    bool SetTitle( const char* value );

    /// Set the value. This value will be interpreted by the GUI based on the AdjustmentType.
    /// along with, alongside, or instead of the Text.
    ///
    bool SetValue( int8_t value );

    /// Set the Text of the Adjustment.
    /// This should be used when the numeric value is out of range, or not applicable for the AdjustmentType.
    /// Note this will only copy the pointers, not the content,
    /// so the pointers given must have a long lifetime and not be
    /// altered after setting.
    ///
    bool SetText( const char* value );

    /// Set the Help Text of the Adjustment.
    /// Note this will only copy the pointers, not the content,
    /// so the pointers given must have a long lifetime and not be
    /// altered after setting.
    ///
    bool SetArrowText( const char* plus, const char* minus );

protected:
    static constexpr int8_t _ErrorValue = INT8_MAX;

    // The attributes of this ViewModel
    GUIAttribute<uint32_t> _type;
    GUIAttribute<const char*> _title;
    GUIAttribute<int8_t> _value;
    GUIAttribute<const char*> _text;
    GUIAttribute<const char*> _plusText;
    GUIAttribute<const char*> _minusText;

};
}
