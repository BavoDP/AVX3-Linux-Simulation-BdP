/// TabItemViewModel class
///
/// This class provides an object that can be statically initialised to form
/// a whole menu tree/structure which is then passed to MenuScreen.
/// The TabItemViewModel represents the top-level of the menu structure, with
/// lower levels being defined by MenuItemViewModels
///

#pragma once

#include "GUI/MenuHelpers/MenuItemViewModel.h"
#include "GUI/ImageData.h"


// Types

namespace AVX3
{
    class TabItemViewModel : public MenuItemViewModel
    {
    public:
        // NOT default-constructible
        TabItemViewModel() = delete;

        template<uint_fast8_t N, uint_fast8_t M>
        TabItemViewModel( const char( &label )[N], const HamJet::Drivers::RGBColour& colour,
                          MenuItemViewModel( &children )[M], const ImageData::Metadata& icon ) :
            MenuItemViewModel( label, children ),
            Colour( colour ),
            Icon( icon )
        { }

        template<uint_fast8_t N>
        TabItemViewModel( const char( &label )[N], const HamJet::Drivers::RGBColour& colour,
                          MenuItemViewModel::MenuItemVector& children, const ImageData::Metadata& icon ) :
            MenuItemViewModel( label, children ),
            Colour( colour ),
            Icon( icon )
        { }

        const HamJet::Drivers::RGBColour& Colour;
        const ImageData::Metadata& Icon;

    };

}
// namespace AVX3