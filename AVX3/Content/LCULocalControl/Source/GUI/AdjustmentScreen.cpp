/// A class to manage an adjustments screen in the LCU
///
/// @file   AdjustmentScreen.cpp
/// @date   28/06/19
///

// Includes
#include "AdjustmentScreen.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJDataUtilities/DataHelpers.h"
#include "LocalAvailabilityManager.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace AVX3::SettingsModel;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

AdjustmentScreen::AdjustmentScreen( const HamJet::Drivers::RGBColour& backgroundColour ) :
    _padjustment( nullptr ),
    _background( backgroundColour, 0, 0, ( Screen::_ScreenWidth - 1 ), ( Screen::_ScreenHeight - 1 ), 1 ),
    _title( Widgets::White, ( Screen::_ScreenWidth / 2 ), _Margin, HamJet::Drivers::TextAnchor::TopCenter,
            HamJet::Drivers::TextFont::Bold36, nullptr ),
    _upIndicator( Widgets::White, ( _IndicatorX - ( _IndicatorWidth / 2 ) ), ( _UpButtonYLocation - 15 ), _IndicatorWidth, _IndicatorHeight ),
    _downIndicator( Widgets::White, ( _IndicatorX - ( _IndicatorWidth / 2 ) ), ( _DownButtonYLocation + 15 ), _IndicatorWidth, _IndicatorHeight ),
    _textUp( Widgets::White, _IndicatorX, _UpButtonYLocation, HamJet::Drivers::CenterCenter, HamJet::Drivers::Bold25, nullptr ),
    _textDown( Widgets::White, _IndicatorX, _DownButtonYLocation, HamJet::Drivers::CenterCenter, HamJet::Drivers::Bold25, nullptr ),
    _horizontalBar( Widgets::White, Widgets::LightGrey, _IndicatorWidth, _IndicatorHeight, Screen::_ScreenWidth,
                    Screen::_ScreenHeight, _BarWidth, _HorizontalBarSize, _IndicatorMargin ),
    _verticalBar( Widgets::White, Widgets::LightGrey, _IndicatorWidth, _IndicatorHeight, Screen::_ScreenWidth,
                  Screen::_ScreenHeight, _BarWidth, _VerticalBarSize, _IndicatorMargin, _VerticalBarTop ),
    _bipolarVerticalBar( Widgets::White, Widgets::LightGrey, _IndicatorWidth, _IndicatorHeight, Screen::_ScreenWidth,
                         Screen::_ScreenHeight, _BarWidth, _VerticalBarSize, _IndicatorMargin, _VerticalBarTop ),
    _enableDisable( _CentreX, _CentreY, Widgets::White, Widgets::LightGrey, backgroundColour, _IndicatorWidth, _IndicatorHeight )
{
}

void AdjustmentScreen::Configure( BaseAdjustment* padjustment )
{
    _TRACE_ASSERT_( padjustment != nullptr );

    _padjustment = padjustment;

    _title.pText = padjustment->Name;
    _textUp.pText = padjustment->PlusText;
    _textDown.pText = padjustment->MinusText;
}

void AdjustmentScreen::Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver )
{
    if ( _padjustment == nullptr )
    {
        // Screen need to be Configure()ed before we can draw it!
        return;
    }

    // Draw the standard screen components
    _background.Draw( graphicsDriver );
    _title.Draw( graphicsDriver );

    // Up/Down indicator/text are drawn on the left of the screen adjacent to the up/down keys
    _upIndicator.DrawWithAnimation( graphicsDriver );
    _downIndicator.DrawWithAnimation( graphicsDriver );

    _textUp.Draw( graphicsDriver );
    _textDown.Draw( graphicsDriver );

    // Get the required active widget, update and draw
    Widgets::AdjustmentWidget* pactiveWidget = GetWidgetViewDependent( _padjustment->AdjustmentType() );

    if ( pactiveWidget != nullptr )
    {
        pactiveWidget->Value = _padjustment->Value();
        pactiveWidget->Draw( graphicsDriver );
    }
    else
    {
        graphicsDriver.DrawText( Widgets::White, _CentreX, _CentreY, HamJet::Drivers::CenterCenter, HamJet::Drivers::Bold25, "Unsupported" );
    }
}

bool AdjustmentScreen::HandleNavUp()
{
    if ( _padjustment != nullptr )
    {
        _padjustment->Plus();
        _upIndicator.StartAnimation();
    }

    return true;
}

bool AdjustmentScreen::HandleNavDown()
{
    if ( _padjustment != nullptr )
    {
        _padjustment->Minus();
        _downIndicator.StartAnimation();
    }

    return true;
}

Widgets::AdjustmentWidget* AdjustmentScreen::GetWidgetViewDependent( AdjustmentViewType viewType )
{
    switch ( viewType )
    {
        case AdjustmentViewType::Vertical:
            return &_verticalBar;

        case AdjustmentViewType::BipolarVertical:
            return &_bipolarVerticalBar;

        case AdjustmentViewType::BipolarHorizontal:
            return &_horizontalBar;

        case AdjustmentViewType::EnableDisable:
            return &_enableDisable;

        case AdjustmentViewType::Unknown:
        case AdjustmentViewType::Integer:
        case AdjustmentViewType::VirtualAnchorThrowLength:
        default:
            return nullptr;
            break;
    }
}
