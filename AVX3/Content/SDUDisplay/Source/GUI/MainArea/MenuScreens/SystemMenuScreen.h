/// Class to manage the System Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "GUI/MainArea/MainAreaSTM.h"

// Defines

// Types

namespace AVX3
{
class SystemMenuScreen : public MenuScreen
{
public:
    /// Construct the SystemMenuScreen with all of its ExitHandlers.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    SystemMenuScreen( ExitHandler* pexitToWifiSettings,
                      ExitHandler* pexitToNTUCANTermination,
                      ExitHandler* pexitToRepairMenu,
                      ExitHandler* pexitToLampTest );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

private:
    enum MenuOption : uint32_t
    {
        WifiSettings = 0,
        Repair = 1,
        NTUCANTermination = 2,
        LampTest = 3,
        MenuOptionCount
    };

    static const constexpr char* _MenuOptionTitles[MenuOption::MenuOptionCount] =
    {
        "Wireless Connectivity",
        "System Repair",
        "NTU CAN Termination",
        "Lamp Test"
    };

    /// @see MenuScreen::HandleNavUp()
    ///
    void HandleNavUp() override;

    /// @see MenuScreen::HandleNavSelect()
    ///
    void HandleNavSelect() override;

    /// @see MenuScreen::HandleNavDown()
    ///
    void HandleNavDown() override;

    ExitHandler& _exitToWifiSettings;
    ExitHandler& _exitToNTUCANTermination;
    ExitHandler& _exitToRepairMenu;
    ExitHandler& _exitToLampTest;
    ListViewModel<MenuOption::MenuOptionCount> _systemMenuViewModel;

    bool _ntuExists;
};
}
