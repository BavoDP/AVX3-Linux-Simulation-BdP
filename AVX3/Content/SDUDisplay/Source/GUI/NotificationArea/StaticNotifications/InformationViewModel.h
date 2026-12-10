/// Class that models an Information notification in the GUI
///
/// @file   InformationViewModel.h
/// @date   28/10/16
///

#pragma once

// Includes
#include "NotificationViewModel.h"

// Defines

// Types

namespace AVX3 {

class InformationViewModel : public NotificationViewModel
{
public:
    /// Construct an InformationViewModel with a given name
    ///
    InformationViewModel() :
        NotificationViewModel( "info", NotificationType::Info )
    {}

};
}
