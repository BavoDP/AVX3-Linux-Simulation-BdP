/// Class that models the Main Menu in the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class MainMenuViewModel : public ViewModel
{
public:
    /// The tabs on the Main Menu
    /// The code inside this class is sensitive to changes, specifically that
    /// all values between Alarm and System are Adjustment tabs, and that Alarm and
    /// Adjustment tabs are the top and bottom.
    enum class Tab
    {
        Top = 0,
        Alarm = 0,
        Diagnostic = 1,
        Adjustments = 2,
        PropulsionSettings = 3,
        System = 4,
        Bottom = 4
    };
    static_assert( ( Tab::Bottom == Tab::System ) && ( Tab::Top == Tab::Alarm ), "Read the comment again." );


    /// Construct a MainMenuViewModel
    /// The tabs will wrap back to the start when SelectionDown is called
    /// at the end, and vice-versa
    ///
    MainMenuViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Get the selected tab of the Menu
    ///
    Tab SelectedTab();

    /// Set the selected tab of the Menu
    ///
    bool SetSelectedTab( Tab value );

    /// SetSelection to one item up from the current selected item
    /// If it's already at the top this will have no effect, unless wrap is true
    ///
    bool SelectionUp();

    /// SetSelection to one item down from the current selected
    /// If it's already at the bottom this will have no effect, unless wrap is true
    ///
    bool SelectionDown();

    /// Enable or Disable the Adjustment Tabs.
    /// Defaults to false until told otherwise.
    ///
    bool SetEnableAdjustments( bool value );

protected:
    // The attributes of this ViewModel
    GUIAttribute<uint32_t> _tab;
    GUIAttribute<bool> _enableAdjustments;

private:
    bool SkipAdjustmentTabs( Tab current, int32_t step );

};
}
