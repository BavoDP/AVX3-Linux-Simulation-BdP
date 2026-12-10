#pragma once

#include  "HJTypes/Types.h"

namespace AVX3
{
    struct ResetRequest
    {
        HamJet::Types::HJTypes::ElectricalSystemComponent Component;
        HamJet::Types::HJTypes::ElectricalSystemScope Scope;
        HamJet::Types::HJTypes::InstanceLonger Instance;
        HamJet::Types::HJTypes::SystemInstance SystemInstance;
        HamJet::Types::HJTypes::SubSystemInstance SubSystemInstance;

        bool operator==( const ResetRequest& other ) const
        {
            return Component == other.Component &&
                Scope == other.Scope &&
                Instance == other.Instance &&
                SystemInstance == other.SystemInstance &&
                SubSystemInstance == other.SubSystemInstance;
        }

        bool operator!=( const ResetRequest& other ) const
        {
            return !( *this == other );
        }

    };
}
