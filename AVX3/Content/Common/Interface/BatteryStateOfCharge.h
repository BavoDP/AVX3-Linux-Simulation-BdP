///
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"


namespace AVX3
{
class BatteryStateOfCharge
{
public:
    BatteryStateOfCharge() = default;

    using QualitativeLevel = HamJet::Types::HJTypes::BatteryChargeLevel;

    void Init( HamJet::Types::HJTypes::PercentageShortish deadFlatIfBelowReportedSOC,
               HamJet::Types::HJTypes::PercentageShortish flatIfBelowReportedSOC,
               HamJet::Types::HJTypes::PercentageShortish fullIfBelowReportedSOC,
               HamJet::Types::HJTypes::PercentageShortish lowIfBelowUserSOC,
               HamJet::Types::HJTypes::PercentageShortish mediumIfBelowUserSOC );

    static bool ParametersAreValid( HamJet::Types::HJTypes::PercentageShortish deadFlatIfBelowReportedSOC,
                                    HamJet::Types::HJTypes::PercentageShortish flatIfBelowReportedSOC,
                                    HamJet::Types::HJTypes::PercentageShortish fullIfBelowReportedSOC,
                                    HamJet::Types::HJTypes::PercentageShortish lowIfBelowUserSOC,
                                    HamJet::Types::HJTypes::PercentageShortish mediumIfBelowUserSOC );

    QualitativeLevel StateOfChargeToLevel( HamJet::Types::HJTypes::Signal stateOfCharge );

    HamJet::Types::HJTypes::Signal StateOfChargeToUserFacing( HamJet::Types::HJTypes::Signal reportedSOC );

private:
    bool _initialisationValid{ false };

    /// Parameters

    /// Converting reported SOC to user-facing SOC is a linear calibration
    /// where the reported SOC will be scaled to 100% at 'fullIfBelowReportedSOC'
    /// and 0% at 'deadFlatIfBelowReportedSOC' - valid reported SOC values outside this
    /// range get mapped to NominalMinimum/NominalMaximum.

    /// Reported SOC below which the battery is considered 'full' - used to scale
    /// reported SOC to user SOC.
    ///
    HamJet::Types::HJTypes::Signal _fullIfBelowReportedSOC{ HamJet::Types::HJTypes::Signal::Error };

    /// Reported SOC below which the battery is considered totally empty - used to scale
    /// reported SOC to user SOC.
    ///
    HamJet::Types::HJTypes::Signal _deadFlatIfBelowReportedSOC{ HamJet::Types::HJTypes::Signal::Error };

    /// Reported SOC below which the battery is considered 'flat'.
    /// Used to determine the qualitative level.
    ///
    HamJet::Types::HJTypes::Signal _flatIfBelowReportedSOC{ HamJet::Types::HJTypes::Signal::Error };

    /// User facing percentage below which the battery is considered to be medium
    /// Just used for determining the qualitative level - NOT used as a control point in scaling
    /// reported to user facing SOC.
    ///
    HamJet::Types::HJTypes::Signal _mediumIfBelowUserSOC{ HamJet::Types::HJTypes::Signal::Error };

    /// User facing percentage below which the battery is considered to be low
    /// Just used for determining the qualitative level - NOT used as a control point in scaling
    /// reported to user facing SOC.
    ///
    HamJet::Types::HJTypes::Signal _lowIfBelowUserSOC{ HamJet::Types::HJTypes::Signal::Error };

    /// Calculated based on parameters
    ///
    HamJet::Types::HJTypes::Signal _flatIfBelowUserSOC{ HamJet::Types::HJTypes::Signal::Error };


    static constexpr HamJet::Types::HJTypes::Signal _HighIfBelowUserSOC = static_cast<HamJet::Types::HJTypes::Signal>( HamJet::Types::HJTypes::Signal::NominalMaximum -1 );
};
}
