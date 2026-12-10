/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   XIUExternalInterfaceParameters.h
/// @date   11/12/17
///

#pragma once

// Includes
#include "DataItem.h"

// Defines

// Types
namespace AVX3
{
    class XIUExternalInterfaceParameters
    {
    public:
        static void Init();

        static bool IBSIsFitted();

        static HamJet::Types::HJTypes::ExternalProtocolType IBSProtocol();

    private:

        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<bool> _ibsIsFitted;
        static DataItem<HamJet::Types::HJTypes::ExternalProtocolType> _ibsProtocol;
    
    };

}
// namespace AVX3
