/// Class to manage the Unit Replacement Screen in the MainScreen area
///

#pragma once

#include "MenuScreen.h"

namespace AVX3
{
class UnitReplacementUnavailableScreen : public MenuScreen
{
public:
    /// Construct the UnitReplacementUnavailableScreen with its ExitHandler.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    explicit UnitReplacementUnavailableScreen( ExitHandler* pexit );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override {}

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

    ExitHandler& _exit;
};
}
