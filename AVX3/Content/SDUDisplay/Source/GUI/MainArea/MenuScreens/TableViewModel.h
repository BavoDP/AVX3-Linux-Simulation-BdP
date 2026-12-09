/// Class that models the view of a Table.
///

#pragma once

#include "GUI/CollectionViewModel.h"
#include "GUI/MainArea/MenuScreens/ListViewModel.h"

namespace AVX3
{
    class TableViewModel : public CollectionViewModel
    {
    public:
        TableViewModel( const char* pname );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the text in the given cell of the table.
        /// In all current usage tables are laid out horizontally, so that
        /// each row corresponds to a given heading, and each column holds
        /// the specific values for each instance.
        /// Eg: Unit S/N: | unit0SN  | unit1SN  | ...
        ///     Package:  | unit0PKG | unit1PKG | ...
        /// Note this will copy the value string into a local buffer
        /// up to MaximumTextLength
        ///
        /// Will return false and have no effect on an attempt to set outside the maximum
        /// supported dimensions of the table.
        ///
        /// Note this is independent of the itemCount, you can get a
        /// text field that is past the ItemCount index (and therefore inactive)
        ///
        bool SetText( uint8_t rowIndex, uint8_t columnIndex, const char* pvalue );

    private:

        GUIAttributeList<const char*, _MaximumColumnCount> _row0;
        char _row0Buffer[_MaximumColumnCount][_MaximumTextLength];

        GUIAttributeList<const char*, _MaximumColumnCount> _row1;
        char _row1Buffer[_MaximumColumnCount][_MaximumTextLength];
    };
}
