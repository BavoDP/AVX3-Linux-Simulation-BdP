/// Class that models the View of a Jet Setup Summary
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/CollectionViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3
{

    class JetSetupSummaryViewModel : public CollectionViewModel
    {
    public:

        /// Construct a JetSetupSummaryViewModel
        ///
        JetSetupSummaryViewModel();

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

    protected:
        // The attributes of this ViewModel
        GUIAttribute<double> _steeringHigh0;
        GUIAttribute<double> _steeringMid0;
        GUIAttribute<double> _steeringLow0;

        GUIAttribute<double> _steeringHigh1;
        GUIAttribute<double> _steeringMid1;
        GUIAttribute<double> _steeringLow1;

        GUIAttribute<double> _steeringIPlus;
        GUIAttribute<double> _steeringIMinus;

        GUIAttribute<double> _reverseHigh0;
        GUIAttribute<double> _reverseMid0;
        GUIAttribute<double> _reverseLow0;

        GUIAttribute<double> _reverseHigh1;
        GUIAttribute<double> _reverseMid1;
        GUIAttribute<double> _reverseLow1;

        GUIAttribute<double> _reverseIPlus;
        GUIAttribute<double> _reverseIMinus;
    };
}
