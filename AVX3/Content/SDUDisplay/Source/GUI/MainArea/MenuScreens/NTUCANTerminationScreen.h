/// Class to manage the NTU CAN Termination Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "NTUCANTerminationSettingViewModel.h"
#include "NTUCANTerminationViewModel.h"
#include "GUI/MainArea/MainAreaSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Defines

// Types

namespace AVX3
{
class NTUCANTerminationScreen : public MenuScreen
{
public:
    /// Construct the NTUCANTerminationScreen
    ///
    NTUCANTerminationScreen();

    /// @see MenuScreen::Refresh()
    ///
    void Refresh() override;

    /// @see MenuScreen::EnterFromTop()
    ///
    void EnterFromTop() override;

    void UpdateNTUCANTermination();


private:
    /// Update the GUI to show the currently active item
    ///
    void UpdateCurrentlyActiveItem();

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
    NTUCANTerminationSettingViewModel _canTerminationEnableViewModel;
    NTUCANTerminationViewModel _canTerminationViewModel;

    NTUCANTerminationSettingViewModel::NTUCANTerminationState _lastCommittedCANTermination;

    enum class ActiveItem
    {
        None,
        NTUCANTerminationSetting,
    };

    ActiveItem _currentlyActiveItem;


    // Screen entry grace time.
    //
    // This is the time we allow for finding the NTUs on our cross-bus,
    // before saying that no NTUs are visible if none are found.
    // During this time an "Updating" screen is shown, but as soon
    // as NTUs are found the timer is stopped and the CAN Termination information is shown
    static const uint32_t _ScreenEntryGraceTime = 3000u;
    HamJet::RTE::Timing::ExpiryTimer _screenEntryGraceTimer;
    static bool _screenEntryGraceActive;

};
}
