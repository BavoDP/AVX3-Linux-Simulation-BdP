/// Class that models the Enter Setup Warning
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

    class EnterSetupWarningViewModel : public ViewModel
    {
    public:
        /// Construct a EnterSetupWarningViewModel
        ///
        EnterSetupWarningViewModel();

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set to true while waiting for the Support Node to start.
        ///
        bool SetSupportOperationsAreInitialising( bool value );

        /// Set whether support actions are available
        ///
        bool SetSupportOperationsAreAvailable( bool value );

    private:
        // The attributes of this ViewModel
        GUIAttribute<uint32_t> _supportOperationsAreInitialising;
        GUIAttribute<uint32_t> _supportOperationsAreAvailable;
    };
}
