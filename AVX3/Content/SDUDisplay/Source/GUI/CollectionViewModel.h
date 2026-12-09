/// Class that models the view of a collection.
///

#pragma once

#include "GUI/ViewModel.h"
#include "GUI/MainArea/MenuScreens/ListViewModel.h"

namespace AVX3
{
    class CollectionViewModel : public ViewModel
    {
    public:
        CollectionViewModel( const char* pname );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the count of items in this table.
        /// Each item has a number of "fields" associated with it.
        ///
        bool SetCount( uint8_t value );

        /// Set the selected item of the List to an index.
        /// It must be set to a value less than Count.
        ///
        bool SetCursor( uint8_t value );

        /// SetCursor to one item up from the current selected item
        /// If it's already at the top this will have no effect
        ///
        bool CursorUp();

        /// SetCursor to one item down from the current selected
        /// If it's already at the bottom this will have no effect
        ///
        bool CursorDown();

    protected:
        // These Lengths need to be changed if the GUI does.
        // This is pretty arbitrary, but copied from ListViewModel.
        static constexpr uint32_t _MaximumTextLength = 51;
        static constexpr uint32_t _MaximumColumnCount = 150;

        GUIAttribute<uint32_t> _count;
        GUIAttribute<uint32_t> _cursor;
    };
}
