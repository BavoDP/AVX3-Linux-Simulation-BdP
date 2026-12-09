/// Class to manage the Active Fault List Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types

namespace AVX3
{

class ActiveFaultListScreen : public MenuScreen
{
public:
    using ExitToUnitHandler = void( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType );

    /// Construct the ActiveFaultListScreen with all of its ExitHandlers.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    ActiveFaultListScreen( ExitToUnitHandler* pexitToUnitFaultList );

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

private:
    /// Populate the screen with the current list of active faults
    ///
    void Populate();

    /// @see MenuScreen::HandleNavUp()
    ///
    void HandleNavUp() override;

    /// @see MenuScreen::HandleNavSelect()
    ///
    void HandleNavSelect() override;

    /// @see MenuScreen::HandleNavDown()
    ///
    void HandleNavDown() override;

    ExitToUnitHandler& _exitToUnitFaultList;
    /// We need to keep track of the GUIDs and Unit Types for every item in the list, so that we can call ActiveFaultListExitToUnitFaultList properly.
    HamJet::Types::HJTypes::GUID28 _displayedUnitGUID[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerSystem];
    HamJet::Types::AVX3Types::UnitType _displayedUnitType[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerSystem];
    ListViewModel<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerSystem> _faultListViewModel;

};

}
// namespace AVX3


// Global data

// Macros

// Functions
