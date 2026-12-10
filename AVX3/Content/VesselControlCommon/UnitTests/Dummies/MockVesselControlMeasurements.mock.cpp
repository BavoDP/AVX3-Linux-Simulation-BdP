/// Mock the variables for VesselControlMeasurements.
///

#include "MockVesselControlMeasurements.mock.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;

ThrustLong MockMeasurements::JetThrustEnvelopeMeasurement[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines][3];
PercentageShort MockMeasurements::AdvancedControlsIdleJackMeasurement;
// Class Implementation
namespace AVX3
{
    using namespace MockMeasurements;

    ThrustLong VesselControlMeasurements::JetThrustEnvelopeAheadMax( PropulsionLineLocation location )
    {
        switch ( location )
        {
        case PropulsionLineLocation::PortOuter:
            return MockMeasurements::JetThrustEnvelopeMeasurement[0][0];
        case PropulsionLineLocation::StarboardOuter:
            return MockMeasurements::JetThrustEnvelopeMeasurement[1][0];
        case PropulsionLineLocation::Centre:
            return MockMeasurements::JetThrustEnvelopeMeasurement[2][0];
        default:
            return ThrustLong::NotFitted;
        }
    }

    ThrustLong VesselControlMeasurements::JetThrustEnvelopeAsternMax( PropulsionLineLocation location )
    {
        switch ( location )
        {
        case PropulsionLineLocation::PortOuter:
            return MockMeasurements::JetThrustEnvelopeMeasurement[0][1];
        case PropulsionLineLocation::StarboardOuter:
            return MockMeasurements::JetThrustEnvelopeMeasurement[1][1];
        case PropulsionLineLocation::Centre:
            return MockMeasurements::JetThrustEnvelopeMeasurement[2][1];
        default:
            return ThrustLong::NotFitted;
        }
    }

    ThrustLong VesselControlMeasurements::JetThrustEnvelopeSwayMax( PropulsionLineLocation location )
    {
        switch ( location )
        {
        case PropulsionLineLocation::PortOuter:
            return MockMeasurements::JetThrustEnvelopeMeasurement[0][2];
        case PropulsionLineLocation::StarboardOuter:
            return MockMeasurements::JetThrustEnvelopeMeasurement[1][2];
        case PropulsionLineLocation::Centre:
            return MockMeasurements::JetThrustEnvelopeMeasurement[2][2];
        default:
            return ThrustLong::NotFitted;
        }
    }

    PercentageShort VesselControlMeasurements::AdvancedControlsIdleThrottleJack()
    {
        return AdvancedControlsIdleJackMeasurement;
    }
}
