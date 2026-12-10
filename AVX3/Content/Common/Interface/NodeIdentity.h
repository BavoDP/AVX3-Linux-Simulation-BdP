/// Node Identity.
/// EVERY Node in the AVX3 system has one of these.
/// AVX3::NodeIdentity is a specialised wrapper around the parts of the generic
/// HamJet::Characteristics::Identity::NodeIdentity that benefit from re-interpretation
/// into AVX3 Types.
///

#pragma once

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    class NodeIdentity
    {
    public:
        /// Initialise this Node's Identity.
        /// Initialises HJIdentity NodeIdentity as well.
        ///
        /// @param defaultGUID       GUID to default to if the EnvironmentIdentitytable is invalid
        ///                          Note that if the default GUID is returned the MSB will be set to
        ///                          indicate that it has been defaulted
        ///
        static void Init( HamJet::Types::HJTypes::GUID28 defaultGUID );

        /// Application Type information
        ///
        static HamJet::Types::AVX3Types::AppType AppType();

        /// Unit Type information
        ///
        static HamJet::Types::AVX3Types::UnitType UnitType();

        /// Expected Production App Type information
        ///
        static HamJet::Types::AVX3Types::AppType ProductionAppType();

        /// Expected Production App Type information
        ///
        static HamJet::Types::AVX3Types::EnvironmentDescriptor LoadedAppEnvironment();

        /// Node Type information
        ///
        static HamJet::Types::AVX3Types::NodeType NodeType()
        {
            return _nodeType;
        }

    private:
        // Local storage of Identity parameters.
        // Stored locally as we determine these from other values...
        static HamJet::Types::AVX3Types::NodeType _nodeType;
    };
}
