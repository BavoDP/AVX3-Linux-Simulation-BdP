/// HJ ECS-specific electrical system errors.
///
/// HJECS-41 only adds HJ ECS binding and communications fault reporting. Model-field
/// faults will be added when HJ ECS fault fields are defined.
///

#pragma once

#include "ElectricalSystemSubCode.h"

namespace AVX3::HJECSErrors
{
    struct Cycler
    {
        AVX3::ElectricalSystemSubCode ErrorSubCode() const
        {
            return {};
        }

        bool Next() { return false; }
    };

    inline constexpr bool NoActiveModelFieldErrors = false;
}
