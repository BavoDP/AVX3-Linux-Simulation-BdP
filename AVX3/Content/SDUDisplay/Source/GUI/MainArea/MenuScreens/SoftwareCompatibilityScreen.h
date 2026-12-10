/// Screen definition for the Software Compatibility Screen.
///

#pragma once

// Includes
#include "MenuScreen.h"
#include "SoftwareCompatibilityViewModel.h"
#include "TableViewModel.h"

// Types
namespace AVX3
{
    class SoftwareCompatibilityScreen : public MenuScreen
    {
    public:
        /// Construct the Screen
        ///
        SoftwareCompatibilityScreen( ExitHandler* psoftwareOK,
                                     ExitHandler* pconfirmAutomaticUpdate,
                                     ExitHandler* pexit );
        /// @see MenuScreen::Refresh
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop
        ///
        void EnterFromTop() override;

    private:

        /// @see MenuScreen::HandleNavUp
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown
        ///
        void HandleNavDown() override;

        ExitHandler& _softwareOK;
        ExitHandler& _confirmAutomaticUpdate;
        ExitHandler& _exit;
        SoftwareCompatibilityViewModel _compatibilityViewModel;
        TableViewModel _compatibilityTableViewModel;
    };
}
