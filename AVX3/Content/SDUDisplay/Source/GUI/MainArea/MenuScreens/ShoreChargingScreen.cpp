/// Class to manage the Shore Charging Screen in the Main Area
///

#include "ShoreChargingScreen.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "ElectricAndHybridButtonMonitor.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Utilities;



ShoreChargingScreen::ShoreChargingScreen()
{}

void ShoreChargingScreen::Refresh()
{
}

void ShoreChargingScreen::EnterFromTop()
{
}

void ShoreChargingScreen::HandleNavUp()
{
    // Not supported for this screen
}

void ShoreChargingScreen::HandleNavSelect()
{
    switch ( _activeButon )
    {
    case Button::Start:
        ElectricAndHybridButtonMonitor::HandleShoreChargingStartPressed();
        break;
    case Button::Stop:
        ElectricAndHybridButtonMonitor::HandleShoreChargingStopPressed();
        break;
    case Button::None:
    default:
        // No action needed
        break;
    }
}

void ShoreChargingScreen::HandleNavDown()
{
    // Not supported for this screen
}
