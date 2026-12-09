/// Class to manage the Node Fault List Menu Screen in the MainScreen area
///
/// @file   NodeFaultListScreen.h
/// @date   16/03/17
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "SystemFaultTracker.h"


// Defines

// Types

namespace AVX3
{
class NodeFaultListScreen : public MenuScreen
{
public:
    /// Construct the NodeFaultListScreen
    ///
    NodeFaultListScreen();

    /// Set the node this screen should show the faults for.
    ///
    /// Set the node this screen should show the faults for.
    ///
    void Configure( HamJet::Types::HJTypes::GUID28 unitGUID,
                    HamJet::Types::AVX3Types::NodeType nodeType,
                    HamJet::Types::HJTypes::NodeNumber nodeNumber,
                    bool nodeIsRedundant );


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

    // Keep all the ViewModels private
    ListViewModel<SystemFaultTracker::MaximumFaultsPerNode> _nodeFaultListViewModel;

    HamJet::Types::HJTypes::GUID28 _unitGUID;
    HamJet::Types::AVX3Types::NodeType _nodeType;
    HamJet::Types::HJTypes::NodeNumber _nodeNumber;
    bool _nodeIsRedundant;

};


// Global data

// Macros

// Functions

}
// namespace AVX3
