/// Class to manage the Alarm Menu Screen in the MainScreen area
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
class AlarmMenuScreen : public MenuScreen
{
public:
    using ExitToElectricalSystemScopeHandler = void( HamJet::Types::HJTypes::ElectricalSystemScope );

    /// Construct the AlarmMenuScreen with all of its ExitHandlers.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    AlarmMenuScreen( ExitHandler* pexitToActiveAlarmList,
                     ExitHandler* pexitToActiveFaultList,
                     ExitToElectricalSystemScopeHandler* pexitToClearElectricalSystemFaultsConfirmation );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

    void Configure( bool enableClearElectricalSystemFaults, HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::ElectricalSystemScope*> fittedScopes );

private:
    /// @see MenuScreen::HandleNavUp()
    ///
    void HandleNavUp() override;

    /// @see MenuScreen::HandleNavSelect()
    ///
    void HandleNavSelect() override;

    /// @see MenuScreen::HandleNavDown()
    ///
    void HandleNavDown() override;

    // Active Alarms, Active Faults
    static constexpr auto _FixedMenuOptionCount = 2;
    static constexpr auto _MaximumElectricalSystems = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems;
    static constexpr auto _MenuOptionCount = _FixedMenuOptionCount + _MaximumElectricalSystems;

    ExitHandler& _exitToActiveAlarmList;
    ExitHandler& _exitToActiveFaultList;
    ExitToElectricalSystemScopeHandler& _exitToClearElectricalSystemFaultsConfirmation;
    ListViewModel<_FixedMenuOptionCount+_MaximumElectricalSystems> _alarmMenuViewModel;

    HamJet::Types::HJTypes::ElectricalSystemScope _fittedElectricalSystemScopes[_MaximumElectricalSystems]
    {
        HamJet::Types::HJTypes::ElectricalSystemScope::None,
        HamJet::Types::HJTypes::ElectricalSystemScope::None,
    };

    enum class MenuOption
    {
        ActiveAlarms = 0,
        ActiveFaults = 1,
        FixedMenuOptionCount,
        // These need to be the last items in the list so we can disable them by reducing the total count.
        ClearElectricalSystemFaults0 = FixedMenuOptionCount,
        ClearElectricalSystemFaults1,
        TotalMenuOptionCount
    };
    static_assert( _FixedMenuOptionCount == static_cast<uint32_t>( MenuOption::FixedMenuOptionCount ),
                   "Need to add/remove fixed entry to Menu Option enum" );
    static_assert( _MaximumElectricalSystems == static_cast<uint32_t>( MenuOption::TotalMenuOptionCount ) - static_cast<uint32_t>( MenuOption::FixedMenuOptionCount ),
                   "Need to add/remove Electrical System based entries to Menu Option enum" );
};
}
