/// Class that models a Support Passcode entry for display in the GUI
///

#pragma once

// Includes
#include "PasscodeViewModel.h"
#include "PasscodeDigits.h"

// Defines

// Types

namespace AVX3
{
class SupportPasscodeViewModel : public PasscodeViewModel
{
public:
    SupportPasscodeViewModel() :
        PasscodeViewModel( "support_passcode", _DigitCount ),
        _passCodeDigits( "support_passcode" ) {}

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
    uint32_t PasscodeMaximum() override { return HamJet::Types::HJTypes::FourDigitPIN::Maximum; }

private:
    /// Special values for Digit fields
    static constexpr uint32_t _DigitCount = 4;

    PasscodeDigits<_DigitCount> _passCodeDigits;
};
}
