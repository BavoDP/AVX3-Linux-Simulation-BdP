/// Class that models a Registration Passcode entry for display in the GUI
///

#pragma once

// Includes
#include "PasscodeViewModel.h"
#include "PasscodeDigits.h"

// Defines

// Types

namespace AVX3
{

class UpdateRegistrationPasscodeViewModel : public PasscodeViewModel
{
public:
    /// Construct a PasscodeViewModel
    ///
    UpdateRegistrationPasscodeViewModel() :
        PasscodeViewModel( "update_registration", _DigitCount ),
        _passCodeDigits( "update_registration" )
    {}

    /// @see ViewModel::Refresh
    ///
    void Refresh() override
    {
        PasscodeViewModel::Refresh();
        _passCodeDigits.Refresh();
    }

    /// @see PasscodeViewModel::Digit
    ///
    uint32_t Digit( uint32_t index ) override { return _passCodeDigits.Digit( index ); }

    /// @see PasscodeViewModel::SetDigit
    ///
    bool SetDigit( uint32_t index, uint32_t value ) override { return _passCodeDigits.SetDigit( index, value ); }

    /// @see PasscodeViewModel::PasscodeMaximum
    ///
    uint32_t PasscodeMaximum() override{ return HamJet::Types::HJTypes::FiveDigitPIN::Maximum; }

private:
    /// Special values for Digit fields
    static constexpr uint32_t _DigitCount = 5;

    PasscodeDigits<_DigitCount> _passCodeDigits;
};
}
