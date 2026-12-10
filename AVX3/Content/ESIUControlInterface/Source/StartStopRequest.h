#pragma once

#include  "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "ESIUControlInterfaceParameters.h"
#include <optional>

namespace AVX3
{
    enum class StartStopType
    {
        Stop,
        SwitchboardStart,
        GensetStart
    };

    struct StartStopRequest
    {
        static std::optional<StartStopRequest> FromOperation( HamJet::Types::AVX3Types::ElectricalSystemOperation operation,
                                                              HamJet::Types::HJTypes::ElectricalSystemScope scope )
        {
            static constexpr std::optional<StartStopRequest> None{};
            switch ( operation )
            {
                case HamJet::Types::AVX3Types::ElectricalSystemOperation::Stop:
                {
                    return ESIUControlInterfaceParameters::ElectricalSystemStopIsFitted() ?
                        StartStopRequest{ scope, StartStopType::Stop } : None;
                }
                case HamJet::Types::AVX3Types::ElectricalSystemOperation::SwitchboardStart:
                {
                    return ESIUControlInterfaceParameters::ElectricalSystemSwitchboardStartIsFitted() ?
                        StartStopRequest{ scope, StartStopType::SwitchboardStart } : None;
                }
                case HamJet::Types::AVX3Types::ElectricalSystemOperation::GensetStart:
                {
                    return ESIUControlInterfaceParameters::ElectricalSystemGensetStartIsFitted() ?
                        StartStopRequest{ scope, StartStopType::GensetStart } : None;
                }
                default:
                    return {};
            }
        }

        HamJet::Types::HJTypes::ElectricalSystemScope Scope;
        StartStopType Type;

        bool operator==( const StartStopRequest& other ) const
        {
            return Scope == other.Scope &&
                   Type == other.Type;
        }

        bool operator!=( const StartStopRequest& other ) const
        {
            return !( *this == other );
        }
    };
}
