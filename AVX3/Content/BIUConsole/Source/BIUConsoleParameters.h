/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"

// Defines

// Types
namespace AVX3
{
    class BIUConsoleParameters
    {
    public:
        static void Init();

        static bool ReverseInputAndFeedbackAreInverted();

        static HamJet::Types::HJTypes::Discrete CANTermination();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<bool> _reverseInputAndFeedbackAreInverted;
        static DataItem<HamJet::Types::HJTypes::Discrete> _canTermination;
    };
}
// namespace AVX3
