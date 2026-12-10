/// MenuItemViewModel class
///
/// This class provides an object that can be statically initialised to form
/// a whole menu tree/structure which is then passed to MenuScreen.
///

#pragma once

#include "GUI/Widgets.h"
#include "GUI/MainScreen.h"
#include "SettingsModel.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Collections/Vector.h"


// Types

namespace AVX3
{
    class MenuItemViewModel
    {
    public:
        // NOT default-constructible
        MenuItemViewModel() = delete;

        using MenuItemVector = HamJet::RTE::Collections::Vector<MenuItemViewModel>;

        // NOTE: These may look like a waste of code-space by effectively making a separate Template instantiation for each usage of
        // MenuItemViewModel, but in practice it's all just basic static variable initialisation anyway and it's really not that bad.
        // The last time I experimented with making these constructors non-template it saved a whopping 104 bytes - or 0.01 % of 1 MB.
        // If they ever need to do anything more complicated than just initialise their own members then we should revisit that design,
        // but for now this is preferred as it means we can initialise with references and we don't need to check for 'nullptr' Labels or
        // anything like that...

        /// Constructs a MenuItemViewModel with a fixed set of sub-menus
        ///
        template<uint_fast8_t N, uint_fast8_t M>
        MenuItemViewModel( const char( &label )[N], MenuItemViewModel( &children )[M] ) :
            _pLabel( label ),
            _LabelLength( N - 1 ),
            _nChildren( M ),
            _pChildren( children ),
            _pChildrenVector( nullptr ),
            _pAdjustment( nullptr ),
            _pScreen( nullptr )
        { }

        /// Constructs a MenuItemViewModel with a variable set of sub-menus
        ///
        template<uint32_t N>
        MenuItemViewModel( const char( &label )[N], MenuItemVector& children ) :
            _pLabel( label ),
            _LabelLength( N - 1 ),
            // Set this to '0' - we read fresh from the Vector whenever we need it...
            _nChildren( 0 ),
            _pChildren( nullptr ),
            _pChildrenVector( &children ),
            _pAdjustment( nullptr ),
            _pScreen( nullptr )
        { }

        /// Constructs a MenuItemViewModel that will access a Screen
        ///
        template<uint32_t N>
        MenuItemViewModel( const char( &label )[N], Screen& screen ) :
            _pLabel( label ),
            _LabelLength( N - 1 ),
            _nChildren( 0 ),
            _pChildren( nullptr ),
            _pChildrenVector( nullptr ),
            _pAdjustment( nullptr ),
            _pScreen( &screen )
        { }

        /// Constructs a MenuItemViewModel that will access an Adjustment.
        /// Doesn't need a Label - we take that from the Adjustment.
        ///
        /// NOTE: Cannot use an explicit constructor - error C3445: copy-list-initialization
        MenuItemViewModel( AVX3::SettingsModel::BaseAdjustment& adjustment ) :
            _pLabel( adjustment.Name ),
            _LabelLength( HamJet::RTE::Utilities::StringHelper::Length( adjustment.Name ) ),
            _nChildren( 0 ),
            _pChildren( nullptr ),
            _pChildrenVector( nullptr ),
            _pAdjustment( &adjustment ),
            _pScreen( nullptr )
        { }


        MenuItemViewModel* ChildMenuItem( uint_fast8_t index ) const
        {
            if ( ( nullptr != _pChildren ) && ( _nChildren > index ) )
            {
                // Child menu is fixed-count Menu
                return &_pChildren[index];
            }
            if ( nullptr != _pChildrenVector )
            {
                // Child menu is a variable-count Menu
                return _pChildrenVector->ItemIfExists( index );
            }
            // Should never happen - should'a checked `ChildMenuCount()` first...
            return nullptr;
        }

        uint_fast8_t ChildMenuCount() const
        {
            if ( nullptr != _pChildren )
            {
                // Child menu is fixed-count Menu - count was set at construction
                return _nChildren;
            }
            if ( nullptr != _pChildrenVector )
            {
                // Child menu is a variable-count Menu - read from the Vector
                return _pChildrenVector->Count();
            }
            // No child menu items
            return 0;
        }

        Screen* ChildScreen() const
        {
            return _pScreen;
        }

        AVX3::SettingsModel::BaseAdjustment* ChildAdjustment() const
        {
            return _pAdjustment;
        }

        const char* Label( uint_fast8_t* plength ) const
        {
            if ( plength != nullptr )
            {
                *plength = _LabelLength;
            }
            return _pLabel;
        }

    private:
        const char* const _pLabel;
        const uint8_t _LabelLength;

        // Number of items in the array pointed to by `_pChildren`
        const uint8_t _nChildren;
        // Only *ONE* of these pointers will be used - the rest will be 'nullptr'
        MenuItemViewModel* const _pChildren;
        MenuItemVector* const _pChildrenVector;
        AVX3::SettingsModel::BaseAdjustment* const _pAdjustment;
        Screen* const _pScreen;
    };
}
//namespace AVX3
