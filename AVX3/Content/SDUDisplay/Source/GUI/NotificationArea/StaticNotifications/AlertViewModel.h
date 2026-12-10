/// Class that models an Alert notification in the GUI
///
/// @file   AlertViewModel.h
/// @date   28/10/16
///

#pragma once

// Includes
#include "NotificationViewModel.h"

// Defines

// Types

namespace AVX3 {

class AlertViewModel : public NotificationViewModel
{
public:
    /// Construct an AlertViewModel
    ///
    AlertViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// @see NotificationViewModel::SetIcon
    ///
    bool SetIcon( Location location, IconType value ) override;

    /// Set the IconText of the Notification for a given Location
    /// Note that only certain locations are valid depending on the NotificationLayout
    /// This base implementation only supports Location::Single and Location::Top
    ///
    bool SetIconText( Location location, const char* value ) override;

    /// Set the Alarm Count. This should be the count of Alarms in the scheduler ready to be
    /// displayed, not the number of active alarms in the system.
    ///
    bool SetAlarmCount( uint32_t count );

private:
    // The unique GUIAttributes of this ViewModel
    GUIAttribute<uint32_t> _icon1;
    GUIAttribute<const char*> _icon1Text;

    static const char* _name;
};
}
