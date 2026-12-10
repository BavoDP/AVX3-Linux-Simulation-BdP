/// Class that models the View of a Diagnostic List.
///
///

// Includes
#include "DiagnosticListViewModel.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
DiagnosticListViewModel::DiagnosticListViewModel( const char* pname ) :
    CollectionViewModel( pname ),
    _title( pname, "title", "" ),
    _labelList( pname, "label_", "" ),
    _valueList( pname, "value_", "" ),
    _currentPageIndex( pname, "current_page", 0 ),
    _pageCount( pname, "page_count", 0 )
{
}

void DiagnosticListViewModel::Refresh()
{
    CollectionViewModel::Refresh();
    _title.NotifyChanged();
    _labelList.NotifyChanged();
    _valueList.NotifyChanged();
    _currentPageIndex.NotifyChanged();
    _pageCount.NotifyChanged();

}

bool DiagnosticListViewModel::SetTitle( const char* title )
{
    return _title.SetValue( title );
}

bool DiagnosticListViewModel::SetLabel( uint32_t index, const char* label )
{
    return _labelList.SetValue( index, label );
}

bool DiagnosticListViewModel::SetValue( uint32_t index, const char* value )
{
    return _valueList.SetValue( index, value );
}

bool DiagnosticListViewModel::SetCurrentPageIndex( uint32_t currentPageIndex )
{
    return _currentPageIndex.SetValue( currentPageIndex );
}

bool DiagnosticListViewModel::SetPageCount( uint32_t pageCount )
{
    return _pageCount.SetValue( pageCount );
}
