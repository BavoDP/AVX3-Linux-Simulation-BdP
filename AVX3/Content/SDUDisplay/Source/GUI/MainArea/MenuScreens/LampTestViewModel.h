/// Class that models the View of a Lamp Test
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3
{

    class LampTestViewModel : public ViewModel
    {
    public:

        /// Construct a LampTestViewModel
        ///
        LampTestViewModel();

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        bool SetLampTestTime( uint_fast8_t value );
        uint_fast8_t LampTestTime();

        bool SetLampTestInProgress( bool value );
        bool SetLampTestIsAvailable( bool value );

    protected:
        // The attributes of this ViewModel
        GUIAttribute<uint8_t> _lampTestTime;
        GUIAttribute<bool> _lampTestInProgress;
        GUIAttribute<bool> _lampTestIsAvailable;
    };
}
