/// Class that models a list of selectable items in the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HamRTime/Utilities/StringHelper.h"

// Defines

// Types

namespace AVX3 {

class BaseListViewModel : public ViewModel
{
public:
    enum class Mode
    {
        CursorOnly,
        TitleFixed,
        FullControl
    };

    /// Construct a BaseListViewModel with a given name, mode, initial item count, and wrap configuration.
    /// Depending on the Mode certain operations will have no effect (some aspects are hard-coded in the GUI).
    /// If wrap is true, the cursor will wrap back to the start when SelectionDown is called
    /// at the end, and vice-versa
    ///
    BaseListViewModel( const char* name, Mode mode, uint32_t itemCount, bool wrap, uint32_t maximumItemCount );

    /// Get the Maximum item count this List was constructed with
    ///
    uint32_t MaximumItemCount() { return _MaximumItemCount; }

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Get whether the List is Empty
    ///
    bool IsEmpty();

    /// Set the text in the Title attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumTextLength
    ///
    bool SetTitleText( const char* pvalue );

    /// Get the current item count.
    ///
    uint32_t ItemCount() { return _itemCount.Value(); }

    /// Set the total count of items in the List.
    /// If the cursor is past this new ItemCount it will be moved
    /// to the bottom of the List.
    ///
    bool SetItemCount( uint8_t value );

    /// Get the index of the selected item of the List.
    /// Note if there are 0 items in the list this will return 0,
    /// so you should check IsEmpty as well.
    ///
    uint8_t Cursor();
    /// Set the selected item of the List to an index.
    /// It must be set to a value less than ItemCount.
    ///
    bool SetCursor( uint8_t value );

    /// SetCursor to one item up from the current selected item
    /// If it's already at the top this will have no effect, unless wrap is true
    ///
    bool CursorUp();

    /// SetCursor to one item down from the current selected
    /// If it's already at the bottom this will have no effect, unless wrap is true
    ///
    bool CursorDown();

    // These Lengths need to be changed if the GUI does.
    // These lengths are the most that can fit on one line if all characters are '.',
    // which is a very small character in the font used.
    // This should not be a design guideline as different strings have different
    // spacings. For example "123456..." is much bigger.
    // It is advised to test each string in situ to see how it fits.
    // (50 + '\0')
    static const uint32_t MaximumTextLength = 51;
    // (45 + '\0').
    static const uint32_t MaximumTitleTextLength = 46;

protected:
    // The attributes of this ViewModel
    GUIAttribute<const char*> _titleText;
    GUIAttribute<uint32_t> _itemCount;
    GUIAttribute<uint32_t> _cursor;

    char _titleTextBuffer[MaximumTitleTextLength];

    const Mode _Mode;
    const bool _Wrap;
    const uint32_t _MaximumItemCount;
};

template <uint32_t C>
class ListViewModel : public BaseListViewModel
{
public:
    /// Construct a ListViewModel with a given name, mode, initial item count, and wrap configuration.
    /// Depending on the Mode certain operations will have no effect (some aspects are hard-coded in the GUI).
    /// If wrap is true, the cursor will wrap back to the start when SelectionDown is called
    /// at the end, and vice-versa
    ///
    ListViewModel( const char* name, Mode mode, uint32_t itemCount, bool wrap ) :
        BaseListViewModel( name, mode, itemCount, wrap, C ), _text( name, "text_", "" )
    {}

    /// @see ViewModel::Refresh
    ///
    void Refresh() override
    {
        BaseListViewModel::Refresh();
        // CursorOnly has no modifiable Text attribute, it's more efficient to just use the BaseListViewModel for this.
        if ( _Mode != Mode::CursorOnly )
        {
            _text.NotifyChanged();
        }
    }

    /// Set the text in the Text attribute for the given item
    /// Note this will copy the value string into a local buffer
    /// up to MaximumTextLength
    ///
    /// Note this is independent of the itemCount, you can get a
    /// text field that is past the ItemCount index (and therefore inactive)
    ///
    bool SetText( uint8_t index, const char* pvalue )
    {
        if ( index >= _MaximumItemCount )
        {
            return false;
        }
        if ( _Mode == Mode::CursorOnly )
        {
            // Text is not available in CursorOnly mode
            return false;
        }
        HamJet::RTE::Utilities::StringHelper::Copy( _textBuffer[index], MaximumTextLength, pvalue );
        return _text.SetValue( index, _textBuffer[index] );
    }

    /// Set the text in the Text attribute for the given item
    /// Note this will format the value string, and arguments provided, into a local buffer
    /// up to MaximumTextLength
    ///
    /// Note this is independent of the itemCount, you can get a
    /// text field that is past the ItemCount index (and therefore inactive)
    ///
    bool FormatText( uint8_t index, const char* pformat, ... )
    {
        if ( index >= _MaximumItemCount )
        {
            return false;
        }
        if ( _Mode == Mode::CursorOnly )
        {
            // Text is not available in CursorOnly mode
            return false;
        }

        va_list args;
        va_start( args, pformat );
        HamJet::RTE::Utilities::StringHelper::VFormat( _textBuffer[index], MaximumTextLength, pformat, args );
        va_end( args );

        return _text.SetValue( index, _textBuffer[index] );
    }

private:
    // The limit of the GUI is 200 items (0-199) - see SQUQTGUI TextListViewModel::_MaxTextItems
    static_assert( C < 200, "This ListViewModel is too large for the GUI to handle" );
    GUIAttributeList<const char*, C> _text;
    char _textBuffer[C][MaximumTextLength];
};
}
