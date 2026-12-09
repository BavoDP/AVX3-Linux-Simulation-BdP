/// Managing the view model for a Multi Page Screen
///
/// @file   MultiPageScreenViewModel.cpp
/// @date   21/01/2019
///

// Includes
#include "MultiPageScreenViewModel.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

MultiPageScreenViewModel::MultiPageScreenViewModel( uint32_t pageCount )
{
    _pageCount = pageCount;
    _currentPage = _FirstPage;
}

void MultiPageScreenViewModel::ChangePage( bool next )
{
    if ( _pageCount > 1)
    {
        if ( next )
        {
            if ( _currentPage < ( _pageCount - 1 ) )
            {
                // Show next page
                _currentPage++;
            }
            else
            {
                // Do nothing. Page does not loop back.
            }
        }
        else
        {
            if ( _currentPage > _FirstPage )
            {
                // Show previous page
                _currentPage--;
            }
            else
            {
                // Do nothing. Page does not loop back.
            }
        }
    }
    else
    {
        // Only 1 page. Do nothing.
    }
}
