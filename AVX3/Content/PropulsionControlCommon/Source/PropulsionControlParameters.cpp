/// A partial implementation of the Parameters Interface required by the Propulsion Control Common library.
/// The actual Parameters are kept in Application specific implementations.
/// This only contains what is common to all implementations.
///

#include "PropulsionControlParameters.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;

using AVX3::PropulsionControlParameters;

PercentageUnipolar PropulsionControlParameters::DefaultReverseMidPosition()
{
    // We need to calculate - see if we've got everything we need... If we don't, we will just return the default Measurement...
    // NOTE that Min/Max Bucket Cylinder Extension have Soft End-stops applied - whereas Cut Extension is absolute.
    // SO we need to account for this reduced span...
    if ( IsInRange( DefaultZeroSpeedBucketCylinderExtension() ) &&
         IsInRange( MinimumBucketCylinderExtension() ) &&
         IsInRange( MaximumBucketCylinderExtension() ) &&
         IsInRange( FullAheadStroke() ) &&
         IsInRange( FullReverseStroke() ) &&
         ( DefaultZeroSpeedBucketCylinderExtension() <= MaximumBucketCylinderExtension() ) &&
         ( DefaultZeroSpeedBucketCylinderExtension() >= MinimumBucketCylinderExtension() ) )
    {
        const float zeroSpeed = Convert::ToFloat( DefaultZeroSpeedBucketCylinderExtension() );
        const float total = Convert::ToFloat( MaximumBucketCylinderExtension() ) -
                            Convert::ToFloat( MinimumBucketCylinderExtension() );
        const float span = Convert::ToFloat( Math::Max( FullAheadStroke(), FullReverseStroke() ) -
                                             Math::Min( FullAheadStroke(), FullReverseStroke() ) );
        auto value = Convert::FloatTo<PercentageUnipolar>( span * zeroSpeed / total );
        if ( IsInRange( value ) )
        {
            // Translate into position (where "Ahead Physical End Stop" = PercentageUnipolar::NominalMaximum)
            return PercentageUnipolar( PercentageUnipolar::NominalMaximum - value );
        }
    }

    return PercentageUnipolar::Error;
}

PercentageUnipolar PropulsionControlParameters::DefaultSteeringMidPosition()
{
    // We need to calculate - see if we've got everything we need... If we don't, we will just return the default Measurement...
    // For Steering - default Dead-Ahead is simply the mid-point between Full-Port and Full-Starboard
    if ( IsInRange( FullPortSteeringStroke() ) &&
         IsInRange( FullStarboardSteeringStroke() ) )
    {
        auto defaultDeadAhead = ( Math::Max( FullPortSteeringStroke(), FullStarboardSteeringStroke() ) -
                                  Math::Min( FullPortSteeringStroke(), FullStarboardSteeringStroke() ) );
        defaultDeadAhead = PercentageUnipolar( defaultDeadAhead / 2 );
        defaultDeadAhead = defaultDeadAhead + Math::Min( FullPortSteeringStroke(), FullStarboardSteeringStroke() );
        return defaultDeadAhead;
    }

    return PercentageUnipolar::Error;
}
