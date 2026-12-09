/// Class that models the View of a Diagnostic List.
///
///

#pragma once

// Includes
#include <stdint.h>
#include "GUI/CollectionViewModel.h"
#include "DiagnosticsMonitor.h"

// Defines

// Types

namespace AVX3
{
    class DiagnosticListViewModel : public CollectionViewModel
    {
    public:
        // Note: if the Screen that owns this ViewModel implements a page up/down instead of a scroll,
        // we can't actually show any more than a single screen's worth of items. However, that's up to the Screen,
        // so even though in practice we would probably get away with a much smaller number here,
        // just support the "worst case" of a screen that did implement a scroll through the maximum capacity
        // the DiagnosticsMonitor could provide.
        static constexpr uint32_t MaximumDiagnosticItemsCount = DiagnosticsMonitor::MaximumDiagnosticItems;

        /// Construct the DiagnosticListViewModel
        ///
        DiagnosticListViewModel( const char* pname );

        /// @see ViewModel::Refresh()
        ///
        void Refresh() override;

        /// Setters for the attributes.
        /// Note these will only copy the char pointer, not the content,
        /// so the pointer given must have a long lifetime and not be
        /// altered after setting.
        ///
        bool SetTitle( const char* title );
        bool SetLabel( uint32_t index, const char* label );
        bool SetValue( uint32_t index, const char* value );

        bool SetCurrentPageIndex( uint32_t currentPageIndex );
        bool SetPageCount( uint32_t pageCount );

        /// Getters for the attributes.
        uint32_t PageCount() { return _pageCount.Value(); };

    private:

        // The attributes of this ViewModel
        GUIAttribute<const char*> _title;
        GUIAttributeList<const char*, MaximumDiagnosticItemsCount> _labelList;
        GUIAttributeList<const char*, MaximumDiagnosticItemsCount> _valueList;
        GUIAttribute<uint32_t> _currentPageIndex;
        GUIAttribute<uint32_t> _pageCount;

    };
}
