/// Static class to manage the Hybrid InControl Feedback Screen in the MainScreen area
/// Note that currently this inherits from InControlFeedbackScreen and does not add additonal behaviour
/// but exists to aid readability in MainAreaManager and allow for future expansion
///

// Includes
#include "InControlFeedbackScreenWithBattery.h"

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"


// Defines & Macros
using namespace AVX3;


// Class Implementation
void InControlFeedbackScreenWithBattery::Refresh()
{
    // Refresh all
    InControlFeedbackScreen::Refresh();
}

