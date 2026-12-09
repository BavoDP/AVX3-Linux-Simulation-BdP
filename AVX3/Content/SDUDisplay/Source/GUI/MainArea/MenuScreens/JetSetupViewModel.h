/// Class that models the View of a Jet Setup
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3
{

    class JetSetupViewModel : public ViewModel
    {
    public:

        /// Construct a JetSetupViewModel
        ///
        JetSetupViewModel();

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the text of the mide point.
        ///
        bool SetMidPointText( const char* value );

    protected:
        // The attributes of this ViewModel
        GUIAttribute<uint32_t> _state;
        GUIAttribute<double> _positionFeedback0;
        GUIAttribute<double> _positionFeedback1;
        GUIAttribute<const char*> _midPointText;
        GUIAttribute<uint32_t> _result;
    };
}
