#pragma once

#include <optional>
#include "ESIUControlInterfaceParameters.h"

namespace AVX3
{
    struct GensetWarmUpRequest
    {
        static std::optional<GensetWarmUpRequest> FromOperation( HamJet::Types::AVX3Types::ElectricalSystemOperation operation,
                                                                 HamJet::Types::HJTypes::ElectricalSystemScope scope )
        {
            static constexpr std::optional<GensetWarmUpRequest> None{};
            switch ( operation )
            {
                case HamJet::Types::AVX3Types::ElectricalSystemOperation::BeginGensetWarmUp:
                {
                    return ESIUControlInterfaceParameters::GensetWarmUpIsFitted() ?
                        GensetWarmUpRequest{ scope, true } : None;
                }
                case HamJet::Types::AVX3Types::ElectricalSystemOperation::CancelGensetWarmUp:
                {
                    return ESIUControlInterfaceParameters::GensetWarmUpIsFitted() ?
                        GensetWarmUpRequest{ scope, false } : None;
                }
                default:
                    return {};
            }
        }

        HamJet::Types::HJTypes::ElectricalSystemScope Scope;
        bool WarmUp;

        bool operator==( const GensetWarmUpRequest& other ) const
        {
            return Scope == other.Scope &&
                   WarmUp == other.WarmUp;
        }

        bool operator!=( const GensetWarmUpRequest& other ) const
        {
            return !( *this == other );
        }
    };
}