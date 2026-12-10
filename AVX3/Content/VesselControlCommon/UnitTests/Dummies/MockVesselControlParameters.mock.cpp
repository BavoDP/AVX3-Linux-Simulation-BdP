/// Mocks the Parameters and Configuration required for Unit Tests.
///

#include "MockVesselControlParameters.mock.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

JetOffset MockParameters::JetOffsetsParam[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
bool MockParameters::AdvancedControlsOnlyUseOuterPropulsionLinesParam = false;

// Class Implementation
namespace AVX3
{
    using namespace MockParameters;

    const JetOffset* DEPRECATEDVesselControlParameters::JetOffsets()
    {
        return MockParameters::JetOffsetsParam;
    }

    PropulsionLineLocation DEPRECATEDVesselControlParameters::JetOffsetLocation( uint_fast8_t instance )
    {
        switch ( instance )
        {
        case 0:
            return PropulsionLineLocation::PortOuter;
        case 1:
            return PropulsionLineLocation::StarboardOuter;
        case 2:
            return PropulsionLineLocation::Centre;
        }
        _TRACE_ASSERT_( false );
        return PropulsionLineLocation::Unknown;
    }

    JetOffset DEPRECATEDVesselControlParameters::JetOffset( PropulsionLineLocation location )
    {
        switch ( location )
        {
        case PropulsionLineLocation::PortOuter:
            return MockParameters::JetOffsetsParam[0];
        case PropulsionLineLocation::StarboardOuter:
            return MockParameters::JetOffsetsParam[1];
        case PropulsionLineLocation::Centre:
            return MockParameters::JetOffsetsParam[2];
        default:
            _TRACE_ASSERT_( false );
            HamJet::Types::HJTypes::JetOffset defaultOffset = { LengthHigh::NotFitted, Length::NotFitted };
            return defaultOffset;
        }
    }


    PercentageShort DEPRECATEDVesselControlParameters::MaximumIdleThrottleAdjustment() { return Convert::IntegerTo<PercentageShort>( 25 ); }

    PercentageShort DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum() { return Convert::IntegerTo<PercentageShort>( 40 ); }

    PercentageShort DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum() { return Convert::IntegerTo<PercentageShort>( 80 ); }

    PercentageShort DEPRECATEDVesselControlParameters::FullAheadDemand() { return Convert::IntegerTo<PercentageShort>( 100 ); }

    SignalBipolar DEPRECATEDVesselControlParameters::ZeroInputDeadband() { return Convert::IntegerTo<SignalBipolar>( 10 ); }

    PercentageUnipolar DEPRECATEDVesselControlParameters::CombinedLeverMaximumAsternThrottle() { return PercentageUnipolar::NominalMaximum; }

    // Mock the HelmCurve Parameters for unit tests
    ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmWheelCurveId() { return 0; }

    ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmJoystickCurveId() { return 0; }

    ValidatedUInt8 DEPRECATEDVesselControlParameters::HelmTillerCurveId() { return 0; }

    ValidatedUInt8 DEPRECATEDVesselControlParameters::SteeringJoystickCurveId() { return 0; }

    bool DEPRECATEDVesselControlParameters::ThrustVectorControlMethodIsEnabled() { return true; }
    bool DEPRECATEDVesselControlParameters::AdvancedControlsOnlyUseOuterPropulsionLines() { return AdvancedControlsOnlyUseOuterPropulsionLinesParam; }
    bool DEPRECATEDVesselControlParameters::AllowAdvancedControlsInElectricMode() { return true; }

    PercentageShort DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleLimit() { return PercentageShort::NotFitted; }
    PercentageShort DEPRECATEDVesselControlParameters::AdvancedControlIdleThrottleJack() { return PercentageShort::NotFitted; }

    Velocity DEPRECATEDVesselControlParameters::SurgeStationaryLimit() { return Velocity::NotFitted; }
    Velocity DEPRECATEDVesselControlParameters::SwayStationaryLimit() { return Velocity::NotFitted; }
    AngularVelocity DEPRECATEDVesselControlParameters::YawStationaryLimit() { return AngularVelocity::NotFitted; }

    HamJet::RTE::Collections::Span<const InputDemandPair*> DEPRECATEDVesselControlParameters::ThrottleLeverCurve() { return HamJet::RTE::Collections::Span<const InputDemandPair*>{ nullptr, nullptr }; }

    bool DEPRECATEDVesselControlParameters::HybridBoostModeIsFitted()
    {
        return false;
    }

    bool DEPRECATEDVesselControlParameters::HybridBoostModeRequiresButtonHold()
    {
        return false;
    }

    bool DEPRECATEDVesselControlParameters::HybridGenerationModeIsFitted()
    {
        return false;
    }

    bool DEPRECATEDVesselControlParameters::HybridAutomaticModeIsFitted()
    {
        return false;
    }

    bool DEPRECATEDVesselControlParameters::HybridPowerModeDependsOnBatterySOC()
    {
        return false;
    }

    VesselPropulsionType DEPRECATEDVesselControlParameters::PropulsionType()
    {
        return VesselPropulsionType::Invalid;
    }
}

