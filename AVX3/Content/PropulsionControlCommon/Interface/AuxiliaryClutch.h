#pragma once

#include "HJTypes/Types.h"

namespace AVX3::PropulsionControl
{
    struct AuxiliaryClutch
    {
        AuxiliaryClutch() = default;

        // Defaults to "Not Fitted", which means do nothing until told otherwise
        HamJet::Types::HJTypes::Discrete Output = HamJet::Types::HJTypes::Discrete::NotFitted;
    };

}
