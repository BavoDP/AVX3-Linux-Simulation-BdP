/// Class to manage the Lamp Test Screen

#include "LampTestScreen.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Utilities;


LampTestScreen::LampTestScreen( const RGBColour& backgroundColour ) :
    SingleStringItemListScreen( _title, true, backgroundColour, _itemBuffer ),
    _title( "Lamp Test" ),
    _adjustableUpIndicator( Widgets::White, _InitialX, _InitialY, _IndicatorWidth, _IndicatorHeight ),
    _adjustableDownIndicator( Widgets::White, _InitialX, _InitialYInverted, _IndicatorWidth, _IndicatorHeight ),
    _nonAdjustableUpIndicator( Widgets::GreyedOut, _InitialX, _InitialY, _IndicatorWidth, _IndicatorHeight ),
    _nonAdjustableDownIndicator( Widgets::GreyedOut, _InitialX, _InitialYInverted, _IndicatorWidth, _IndicatorHeight ),
    _testDuration()
{
    // No extra construction
}

void LampTestScreen::Draw( GraphicsDriver& graphicsDriver )
{
    // Do the base List Screen drawing first
    ListScreen::Draw( graphicsDriver );

    // Now draw this screen's stuff
    DrawRemainingDurationText( graphicsDriver );
    DrawRelevantDurationAdjustmentIndicators( graphicsDriver );
}

void LampTestScreen::Populate()
{
    Clear();
    if ( LampTester::TestInProgress() )
    {
        AddItem( "Cancel Lamp Test" );
    }
    else
    {
        AddItem( "Start Lamp Test" );
    }
}

bool LampTestScreen::HandleNavSelect()
{
    // If the One and only item is selected
    if ( SelectedItemIndex() == 0 )
    {
        if ( LampTester::TestInProgress() )
        {
            LampTester::CancelTest();
        }
        else
        {
            LampTester::StartTest( _testDuration.Seconds() );
        }
    }
    return true;
 }

bool LampTestScreen::HandleNavUp()
{
    if ( !LampTester::TestInProgress() )
    {
        _testDuration.Increment();
        _adjustableUpIndicator.StartAnimation();
    }
    return true;
}

bool LampTestScreen::HandleNavDown()
{
    if ( !LampTester::TestInProgress() )
    {
        _testDuration.Decrement();
        _adjustableDownIndicator.StartAnimation();
    }
    return true;
}

bool LampTestScreen::HandleNavEscape()
{
    // This has no effect if a test is not running
    LampTester::CancelTest();

    // Pretend like we didn't handle the button press so the navigation carries on
    return false;
}

void LampTestScreen::DrawRemainingDurationText( GraphicsDriver& graphicsDriver )
{
    uint_fast8_t timeToDisplay = LampTester::TestInProgress() ? (uint_fast8_t)( LampTester::Remaining() / 1000uL )
                                                              : _testDuration.Seconds();
    uint32_t remainingDurationTextBufferSize = StringHelper::Format( _remainingDurationTextBuffer, _DurationTextBufferSize,
                                                                     "%u s", timeToDisplay );

    graphicsDriver.DrawText( Widgets::White, _StartDrawX, _StartDrawY,
                             TextAnchor::CenterCenter, TextFont::Bold36, _remainingDurationTextBuffer, remainingDurationTextBufferSize );
}

void LampTestScreen::DrawRelevantDurationAdjustmentIndicators( GraphicsDriver& graphicsDriver )
{
    if ( LampTester::TestInProgress() )
    {
        _nonAdjustableUpIndicator.Draw( graphicsDriver );
        _nonAdjustableDownIndicator.Draw( graphicsDriver );
    }
    else
    {
        // If we just changed the duration provide visual feedback by emboldening the indicator
        _adjustableUpIndicator.DrawWithAnimation( graphicsDriver );
        _adjustableDownIndicator.DrawWithAnimation( graphicsDriver );
    }
}