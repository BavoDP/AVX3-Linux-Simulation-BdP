/// Class to manage the Unit Fault List Menu Screen in the MainScreen area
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

class UnitFaultListScreen : public MenuScreen
{
public:
    using ExitToNodeHandler = void( HamJet::Types::HJTypes::GUID28 unitGUID,
                                    HamJet::Types::AVX3Types::NodeType nodeType,
                                    HamJet::Types::HJTypes::NodeNumber nodeNumber,
                                    bool nodeIsRedundant );

    /// Construct the UnitFaultListScreen with all of its ExitHandlers.
    /// All handlers are mandatory, these are only taken as pointers
    /// for convenient use with lambdas.
    ///
    UnitFaultListScreen( ExitToNodeHandler* pexitToNodeFaultList );

    /// Set the unit this screen should show the faults for.
    ///
    void Configure( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType );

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

    ExitToNodeHandler& _exitToNodeFaultList;
    ListViewModel<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerUnit> _unitFaultListViewModel;

    HamJet::Types::HJTypes::GUID28 _unitGUID;
    HamJet::Types::AVX3Types::UnitType _unitType;
    /// We need to keep track of the Node Type and Number for every item in the list, so that we can call UnitFaultListExitToNodeFaultList properly.
    HamJet::Types::AVX3Types::NodeType _displayedNodeType[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerUnit];
    HamJet::Types::HJTypes::NodeNumber _displayedNodeNumber[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerUnit];
    bool _displayedNodeIsRedundant[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerUnit];

};

}
// namespace AVX3


// Global data

// Macros

// Functions
