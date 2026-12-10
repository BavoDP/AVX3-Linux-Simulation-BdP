/// Class to manage a List Screen
///
/// This is a base class - derived classes are required to implement Populate().
/// This class will manage the presentation of the list on the screen and (optionally,
/// if selectableItems is true in the constructor) the movement of a cursor over the
/// list items.
/// The list can hold ListCapacity items, and will scroll as necessary.
///
/// @file   ListScreen.h
/// @date   7/6/2019
///

#pragma once

// Includes
#include "GUI/Widgets.h"
#include "GUI/MainScreen.h"

// Defines

// Types

namespace AVX3
{
    class ListScreen : public Screen
    {
    public:
        // Margin is the general gap allocated between various items and screen bounds, etc.
        static constexpr uint32_t Margin = 3;
        static constexpr uint32_t ItemPixelHeight = 28;
        static constexpr uint32_t ListTop = 42;
        static constexpr uint32_t ListLeft = 40;
        static constexpr uint32_t ScrollbarWidth = 30;
        static constexpr uint32_t MaxTitleSize = 30;

        // These Lengths need to be changed if the GUI does.
        // These lengths are the most that can fit on one line if all characters are '.',
        // which is a very small character in the font used.
        // This should not be a design guideline as different strings have different
        // spacings. For example "123456..." is much bigger.
        // It is advised to test each string in situ to see how it fits.
        // (44 + '\0')
        static constexpr uint32_t MaximumTextLength = 45;

        // Wrap the array in a struct to allow use with FixedSizeArray
        struct TextBuffer
        {
            static constexpr uint32_t Size = MaximumTextLength;
            char Text[Size] = {};
        };

        ListScreen() = delete;

        ListScreen( const char* ptitle,
                    bool selectableItems,
                    uint32_t itemsPerScreen,
                    const HamJet::Drivers::RGBColour& backgroundColour );

        virtual void EnterFromTop() override;

        void Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver ) override;

        // After re-populating the list, set the view port and cursor to sensible values,
        // whilst retaining the view port and selected item as far as possible.
        void UpdateViewWindow();

        virtual void Populate() { };

        // Override this is base classes to draw each item in the list.
        // DrawItem() will be called once for each item visible on the screen,
        // with itemIndex ranging from 0 to _ItemsPerScreen. The override implementation is required to
        // add _itemOffset to itemIndex to get the index of the item in the virtual list as itemIndex refers
        // to the screen location.
        virtual void DrawItem( HamJet::Drivers::GraphicsDriver& graphicsDriver, uint32_t itemIndex ) = 0;

        bool HandleNavUp() override;
        bool HandleNavDown() override;

        bool SelectedItem();
        uint32_t SelectedItemIndex();

    protected:
        /// Must be implemented by inheriting classes so it can condition scrolling logic on the item count
        ///
        virtual uint32_t ItemCount() const = 0;

        const uint32_t _ItemsPerScreen;

        HamJet::Drivers::RGBColour _backgroundColour;

        Widgets::Text _title;
        Widgets::BoxCursor _cursor;
        Widgets::Scrollbar _scrollbar;

        // bool to indicate if there is a cursor that moves over the list items (true), or if the
        // list will just scroll up/down on NavUp/NavDown without showing a cursor (false)
        bool _selectableItems;

        // value indicating the index of the item that is shown on the top line of the list
        uint32_t _itemOffset;

        // value indicating the cursor location (0 being the top item _on_the_screen_)
        // the selected item index is _itemOffset + _cursorOffset
        uint32_t _cursorOffset;
    };
}
