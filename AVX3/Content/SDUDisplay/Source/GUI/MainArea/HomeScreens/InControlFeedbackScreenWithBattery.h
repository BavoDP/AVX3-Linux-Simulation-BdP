/// Static class to manage the Hybrid InControl Feedback Screen in the MainScreen area
/// Note that currently this inherits from InControlFeedbackScreen and does not add additional behaviour
/// but exists to aid readability in MainAreaManager and allow for future expansion
///

#pragma once

// Includes
#include "InControlFeedbackScreen.h"
// Defines

// Types

namespace AVX3
{
// The inheritance here has no functional impact as these are static classes,
// but it emphasises the relationship
class InControlFeedbackScreenWithBattery : InControlFeedbackScreen
{
public:
    /// Refresh all ViewModels in this manager
    ///
    static void Refresh();

private:
    // Private constructor as this is a static class
    InControlFeedbackScreenWithBattery() = delete;
    ~InControlFeedbackScreenWithBattery() = delete;

};
}
