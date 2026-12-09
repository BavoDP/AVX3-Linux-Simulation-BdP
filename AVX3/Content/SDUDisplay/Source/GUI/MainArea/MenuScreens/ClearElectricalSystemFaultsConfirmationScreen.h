/// Class to manage the Clear Electrical System Faults Confirmation Screen in the MainScreen area
///

#pragma once

#include <stdint.h>
#include "MenuScreen.h"
#include "ConfirmationViewModel.h"

namespace AVX3
{
class ClearElectricalSystemFaultsConfirmationScreen : public MenuScreen
{
public:
    /// Construct the ClearElectricalSystemFaultsConfirmationScreen  with all of its ExitHandlers.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    ClearElectricalSystemFaultsConfirmationScreen( ExitHandler* pconfirm );

    void Configure( HamJet::Types::HJTypes::ElectricalSystemScope scope );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override {}

private:
    /// @see MenuScreen::HandleNavUp()
    ///
    void HandleNavUp() override {}

    /// @see MenuScreen::HandleNavSelect()
    ///
    void HandleNavSelect() override;

    /// @see MenuScreen::HandleNavDown()
    ///
    void HandleNavDown() override {}

    ExitHandler& _confirm;
    ConfirmationViewModel _viewModel;

    HamJet::Types::HJTypes::ElectricalSystemScope _scope = HamJet::Types::HJTypes::ElectricalSystemScope::None;

};
}

