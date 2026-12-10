/// Managing the view model for a Multi Page Screen
///
/// @file   MultiPageScreenViewModel.h
/// @date   21/01/2019
///

#ifndef __MULTIPAGESCREENVIEWMODEL_H__
#define __MULTIPAGESCREENVIEWMODEL_H__

// Includes
#include "GUI/Widgets.h"

// Defines

// Types

namespace AVX3
{

class MultiPageScreenViewModel
{
public:
    MultiPageScreenViewModel( uint32_t pageCount );

    /// Update the view model
    virtual void Update() = 0;

    void ChangePage( bool next );
    uint32_t PageNumber() { return ( uint32_t )_currentPage; };

protected:
    static constexpr uint32_t _FirstPage = 0;

private:
    uint32_t _currentPage;
    uint32_t _pageCount;

};
} // namespace AVX3

// Global data

// Macros

// Functions

#endif // __MULTIPAGESCREENVIEWMODEL_H__
