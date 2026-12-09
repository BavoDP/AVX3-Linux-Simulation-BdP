/// Class that models dual steering, dual reverse and dual throttle state (input/demand/feedback/output) for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HJTypes/Types.h"

// Defines

// Types

namespace AVX3 {

class RemoteBackupControlFeedbackViewModel : public ViewModel
{
public:
    /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    /// Must match the corresponding enum in the SDUQTGUI's Types.h
    enum class ReverseThrustControlOption
    {
        Unknown = 0,
        ReverseControl = 1,
        ThrottleControl = 2
    };

    /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    /// Must match the corresponding enum in the SDUQTGUI's Types.h
    enum class BackupLocation
    {
        NoneInBackup = 0,
        Port = 1,
        Starboard = 2,
        All = 3
    };

    /// Construct a Remote Backup Control Standard Feedback ViewModel
    ///
    explicit RemoteBackupControlFeedbackViewModel( const char* pname );

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set whether in control
    ///
    bool SetInControl( bool inControl );

    /// Set the control option
    ///
    bool SetReverseThrustControlOption( ReverseThrustControlOption type );

    /// Set to indicate the open loop reverse indication feedback .
    ///
    bool SetReverseIncDecFeedback( HamJet::Types::HJTypes::IncDec feedback );

    /// Set to indicate the open loop steering indication feedback .
    ///
    bool SetSteeringIncDecFeedback( HamJet::Types::HJTypes::IncDec feedback );

    /// Set the state of the PortSteering attribute
    ///
    bool SetSteeringPort( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the state of the CentreSteering attribute
    ///
    bool SetSteeringCentre( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the state of the StbdSteering attribute
    ///
    bool SetSteeringStbd( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the Location of PLine that are in Backup
    ///
    bool SetBackupLocation( BackupLocation value );

    bool SetSteeringInOpenLoop( bool inOpenLoop );

    bool SetReverseInOpenLoop( bool inOpenLoop );

protected:

    // The attributes of this ViewModel
    GUIAttribute<bool> _inControl;
    GUIAttribute<bool> _steeringInOpenLoop;
    GUIAttribute<bool> _reverseInOpenLoop;
    GUIAttribute<uint32_t> _reverseThrustControlOption;
    GUIAttribute<uint32_t> _reverseIncDecFeedback;
    GUIAttribute<uint32_t> _steeringIncDecFeedback;
    GUIAttribute<int8_t> _steeringPort;
    GUIAttribute<int8_t> _steeringCentre;
    GUIAttribute<int8_t> _steeringStbd;
    GUIAttribute<uint32_t> _backupLocation;
};
}
