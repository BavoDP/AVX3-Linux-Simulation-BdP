/// Class to manage the Support Passcode Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "PasscodeScreen.h"
#include "PasscodeViewModel.h"
#include "SupportPasscodeViewModel.h"

// Defines

// Types

namespace AVX3
{

class SupportPasscodeScreen : public PasscodeScreen
{
public:
    using ConfirmationAttemptHandler = void( HamJet::Types::HJTypes::FourDigitPIN passcodeAttempt );
    /// Construct the SupportPasscodeScreen
    ///
    SupportPasscodeScreen( ConfirmationAttemptHandler* pconfirmationAttempt );

private:
    /// @see PasscodeScreen::ValidPasscodeEntryAction()
    ///
    void ValidPasscodeEntryAction( uint32_t passcode ) override;

    ConfirmationAttemptHandler& _confirmationAttempt;
    SupportPasscodeViewModel _supportPasscodeViewModel;
};
}
