/// Class that models a generic dropdown attribute in the GUI
/// Note that with a generic dropdown you can move the selection up and down,
/// but you cannot set or get the currently selected item.
/// This is deliberate: for the values to mean anything Selected and SetSelected must be implemented with an enum type
/// that corresponds to an element in the GUI. They may call the protected templated functions to avoid
/// re-implementing the code.
///
/// @file   DropdownViewModel.h
/// @date   27/09/16
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class DropdownViewModel : public ViewModel
{
public:
    /// The states a Dropdown can be in
    /// Note that the dropdown selection can be modified in any state,
    /// Editable only means that it is displayed to the user that they may edit the selection.
    /// It is up to the user of this class to maintain consistency between this state and
    /// user actions.
    enum class DropdownState
    {
        NotSelected = 0,
        Selected = 1,
        Editable = 2
    };

    /// Construct a DropdownViewModel with a given name and number of items
    /// If wrap is true, the dropdown will wrap back to the start when SelectionDown is called
    /// at the end, and vice-versa
    ///
    DropdownViewModel( const char* name, uint32_t itemCount, bool wrap );

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Get the state of the Dropdown
    ///
    DropdownState State();

    /// Set the state of the Dropdown
    ///
    bool SetState( DropdownState value );

    /// Get the number of items in this dropdown
    ///
    uint32_t ItemCount() const { return _itemCount; }

    /// SetSelection to one item up from the current selected item
    /// If it's already at the top this will have no effect
    ///
    bool SelectionUp();

    /// SetSelection to one item down from the current selected
    /// If it's already at the bottom this will have no effect
    ///
    bool SelectionDown();

protected:
    // The attributes of this ViewModel
    GUIAttribute<uint32_t> _state;
    GUIAttribute<uint32_t> _selection;

    const uint32_t _itemCount;
    const bool _wrap;

    /// Get the state of the Dropdown's Selection attribute
    /// Derived classes should use this with their enum class
    /// that corresponds to the actual fields in the GUI
    ///
    template<typename T>
    T Selection()
    {
        return static_cast<T>( _selection.Value() );
    }

    /// Set the state of the Dropdown's Selection attribute
    /// Derived classes should use this with their enum class
    /// that corresponds to the actual fields in the GUI
    ///
    template<typename T>
    bool SetSelection( T value )
    {
        uint32_t numericalValue = static_cast<uint32_t>( value );
        if ( numericalValue >= _itemCount )
        {
            // No such item
            _DEBUG_ASSERT_( false );
            return false;
        }
        return _selection.SetValue( numericalValue );
    }

};
}
