/// Base class for jet setup state machines
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"

#include "HamRTime/Patterns/Functor.h"

// Defines


// Types

namespace AVX3
{
    /// Base class for all Jet Setup state machine classes ( Jet Setup step & procedure )
    ///
    using JetSetupResultCallback = HamJet::RTE::Patterns::IFunctor1<void, HamJet::Types::AVX3Types::JetSetupResult>;

    class JetSetupBase
    {
    public:

        JetSetupBase( const HamJet::Types::HJTypes::JetAxis& axis, JetSetupResultCallback& resultCallback ) :
        _resultCallback( resultCallback ),
        _axis( axis ),
        _result( HamJet::Types::AVX3Types::JetSetupResult::Measuring )
        {}

    protected:

        JetSetupResultCallback& _resultCallback;

        const HamJet::Types::HJTypes::JetAxis& _axis;
        HamJet::Types::AVX3Types::JetSetupResult _result;
    };
}
