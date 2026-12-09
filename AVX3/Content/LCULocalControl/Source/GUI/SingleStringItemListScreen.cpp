/// Screen for displaying lists of Single String Items on the LCU screen
///
/// @file   SingleStringItemListScreen.cpp
/// @date   9/07/2019
///

// Includes
#include "SingleStringItemListScreen.h"
#include "LocalDisplayManager.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using namespace HamJet::Drivers;

// Class Implementation
SingleStringItemListScreen::SingleStringItemListScreen( const char* ptitle,
                                                        bool selectableItems,
                                                        const RGBColour& backgroundColour,
                                                        HamJet::RTE::Collections::Array<TextBuffer>& itemBuffer ) :
    ListScreen( ptitle, selectableItems, _ItemsPerScreen, backgroundColour ),
    _itemBuffer( itemBuffer ),
    _itemCount( 0 )
{
}

void SingleStringItemListScreen::DrawItem( GraphicsDriver& graphicsDriver, uint32_t itemIndex )
{
    const char* plabel = _itemBuffer.Item( _itemOffset + itemIndex ).Text;
    uint32_t labelSize = HamJet::RTE::Utilities::StringHelper::Length( plabel, MaximumTextLength );
    graphicsDriver.DrawText( Widgets::White, ListLeft, ListTop + itemIndex * ItemPixelHeight,
        TextAnchor::TopLeft, TextFont::Bold25, plabel, labelSize );
}

int32_t SingleStringItemListScreen::AddItem( const char* pitem )
{
    if ( _itemCount < _itemBuffer.Capacity() )
    {
        HamJet::RTE::Utilities::StringHelper::Copy( _itemBuffer.Item( _itemCount ).Text, MaximumTextLength, pitem );

        return _itemCount++;
    }

    // Failed to add
    return -1;
}