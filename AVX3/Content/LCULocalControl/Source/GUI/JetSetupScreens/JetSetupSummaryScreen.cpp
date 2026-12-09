// Class to manage the JetSetup Summary Screen

#include "JetSetupSummaryScreen.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJTypes/Types.h"
#include "Context.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Utilities;

static char DeadbandCurrentFormatString[] = "%0.3f A";
static char PositionSensorFormatString[] = "%0.1f%%";

JetSetupSummaryScreen::JetSetupSummaryScreen( const RGBColour& backgroundColour ) :
    ListScreen( "Summary", false, _ItemsPerScreen, backgroundColour )
{
    // No extra construction
}

void JetSetupSummaryScreen::EnterFromTop()
{
    JetSetupController::SetStage( Context::PropulsionLineLocation(), JetAxis::Steering );

    // Request Steering measurements
    if ( !JetSetupController::RequestJetAxisMeasurements( JetAxis::Steering ) )
    {
        // Unable to request Steering measurements - try Reverse measurements
        JetSetupController::RequestJetAxisMeasurements( JetAxis::Reverse );
    }
}

void DrawValue( GraphicsDriver& graphicsDriver, int32_t x, int32_t y, float value, const char* pformatString )
{
    constexpr RGBColour valueColour = Widgets::White;
    constexpr TextAnchor valueAnchor = TextAnchor::TopCenter;
    constexpr TextFont valueFont = TextFont::Bold20;

    if ( isfinite( value ) )
    {
        ListScreen::TextBuffer buffer;
        auto bufferLength = StringHelper::Format( buffer.Text, buffer.Size, pformatString, value );

        graphicsDriver.DrawText( valueColour, x, y, valueAnchor, valueFont, buffer.Text, bufferLength );
    }
    else
    {
        graphicsDriver.DrawText( valueColour, x, y, valueAnchor, valueFont, "-" );
    }
}

void JetSetupSummaryScreen::DrawLowMidHighValues( HamJet::Drivers::GraphicsDriver& graphicsDriver, int32_t lineY,
                                                  const JetSetupController::PositionMeasurement& position )
{
    DrawValue( graphicsDriver, LowColumnX, lineY, position.Low, PositionSensorFormatString );
    DrawValue( graphicsDriver, MidColumnX, lineY, position.Mid, PositionSensorFormatString );
    DrawValue( graphicsDriver, HighColumnX, lineY, position.High, PositionSensorFormatString );
}

void JetSetupSummaryScreen::DrawItem( HamJet::Drivers::GraphicsDriver& graphicsDriver, uint32_t itemIndex )
{
    int32_t lineY = ( ListTop + ( itemIndex * _LineItemPixelHeight ) );
    switch ( _itemOffset + itemIndex )
    {
        // Steering Measurements
        case SteeringTitle:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold28, "Steering" );
            graphicsDriver.DrawText( Widgets::White, LowColumnX, lineY + _Bold28ToBold20Offset, TextAnchor::TopCenter, TextFont::Bold20, "Low" );
            graphicsDriver.DrawText( Widgets::White, MidColumnX, lineY + _Bold28ToBold20Offset, TextAnchor::TopCenter, TextFont::Bold20, "Mid" );
            graphicsDriver.DrawText( Widgets::White, HighColumnX, lineY + _Bold28ToBold20Offset, TextAnchor::TopCenter, TextFont::Bold20, "High" );
            break;
        case SteeringNode0:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "N0" );
            DrawLowMidHighValues( graphicsDriver, lineY, JetSetupController::Node0Position( JetAxis::Steering ) );
            break;
        case SteeringNode1:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "N1" );
            DrawLowMidHighValues( graphicsDriver, lineY, JetSetupController::Node1Position( JetAxis::Steering ) );
            break;
        case SteeringDeadbandPlus:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Deadband Plus" );
            DrawValue( graphicsDriver, MidColumnX, lineY,
                       JetSetupController::Node0Deadband( JetAxis::Steering ).Plus, DeadbandCurrentFormatString );
            break;
        case SteeringDeadbandMinus:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Deadband Minus" );
            DrawValue( graphicsDriver, MidColumnX, lineY,
                       JetSetupController::Node0Deadband( JetAxis::Steering ).Minus, DeadbandCurrentFormatString );
            break;

        // Reverse Measurements
        case ReverseTitle:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold28, "Reverse" );
            graphicsDriver.DrawText( Widgets::White, LowColumnX, lineY + _Bold28ToBold20Offset, TextAnchor::TopCenter, TextFont::Bold20, "Low" );
            graphicsDriver.DrawText( Widgets::White, MidColumnX, lineY + _Bold28ToBold20Offset, TextAnchor::TopCenter, TextFont::Bold20, "Mid" );
            graphicsDriver.DrawText( Widgets::White, HighColumnX, lineY + _Bold28ToBold20Offset, TextAnchor::TopCenter, TextFont::Bold20, "High" );
            break;
        case ReverseNode0:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "N0" );
            DrawLowMidHighValues( graphicsDriver, lineY, JetSetupController::Node0Position( JetAxis::Reverse ) );
            break;
        case ReverseNode1:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "N1" );
            DrawLowMidHighValues( graphicsDriver, lineY, JetSetupController::Node1Position( JetAxis::Reverse ) );
            break;
        case ReverseDeadbandPlus:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Deadband Plus" );
            DrawValue( graphicsDriver, MidColumnX, lineY, JetSetupController::Node0Deadband( JetAxis::Reverse ).Plus, DeadbandCurrentFormatString );
            break;
        case ReverseDeadbandMinus:
            graphicsDriver.DrawText( Widgets::White, ListLeft, lineY, TextAnchor::TopLeft, TextFont::Bold20, "Deadband Minus" );
            DrawValue( graphicsDriver, MidColumnX, lineY,
                       JetSetupController::Node0Deadband( JetAxis::Reverse ).Minus, DeadbandCurrentFormatString );
            break;
    }

}
