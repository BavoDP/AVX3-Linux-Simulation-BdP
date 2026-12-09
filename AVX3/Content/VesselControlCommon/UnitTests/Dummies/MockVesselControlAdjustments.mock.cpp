/// Mock the Vessel Control Adjustments required for Unit Tests
///

// Includes
#include "VesselControlAdjustments.h"
#include "Utilities.h"

#include "HamRTime/Patterns/Steppable.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


namespace AVX3
{
// Class Implementation

namespace
{
HamJet::RTE::Patterns::Steppable<PercentageShort, 4> _mockGain;
HamJet::RTE::Patterns::Steppable<PercentageShort, 10> _mockVesselIdleThrottle;
HamJet::RTE::Patterns::Steppable<PercentageShortBipolar, 8> _mockVesselZeroSpeed;
HamJet::RTE::Patterns::Steppable<PercentageShortBipolar, 8> _mockVesselDeadAhead;
HamJet::RTE::Patterns::Steppable<PercentageShort, 10> _mockEngineSync;
}


PercentageShort VesselControlAdjustments::Gain() { return _mockGain; }


PercentageShort VesselControlAdjustments::IdleThrottleAdjustment()
{
    // Effective Range of Vessel Idle Throttle Adjustment is 0 -10 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    constexpr auto idleThrottleAdjustmentRange = Convert::ConstantTo<PercentageShort>( 10.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    return Convert::ScaleToReducedRange( PercentageShort( _mockVesselIdleThrottle ),
                                         Convert::ConstantTo<PercentageShort>( 0 ),
                                         idleThrottleAdjustmentRange );
}

PercentageBipolar VesselControlAdjustments::ZeroSpeedAdjustment()
{
    // Effective Range of Vessel Zero-Speed Adjustment is +/-5 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    constexpr auto zeroSpeedAdjustmentRangeMin = Convert::ConstantTo<PercentageBipolar>( -5.0 );
    constexpr auto zeroSpeedAdjustmentRangeMax = Convert::ConstantTo<PercentageBipolar>( 5.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    // NOTE that we do the scaling in the Type with the best resolution (i.e. - not the 'Short' one)
    return Convert::ScaleToReducedRange( Convert::TypeTo<PercentageBipolar>( PercentageShortBipolar( _mockVesselZeroSpeed ) ),
                                         zeroSpeedAdjustmentRangeMin,
                                         zeroSpeedAdjustmentRangeMax );
}

PercentageBipolar VesselControlAdjustments::DeadAheadAdjustment()
{
    // Effective Range of Vessel Zero-Speed Adjustment is +/-5 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    constexpr auto deadAheadAdjustmentRangeMin = Convert::ConstantTo<PercentageBipolar>( -5.0 );
    constexpr auto deadAheadAdjustmentRangeMax = Convert::ConstantTo<PercentageBipolar>( 5.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    // NOTE that we do the scaling in the Type with the best resolution (i.e. - not the 'Short' one)
    return Convert::ScaleToReducedRange( Convert::TypeTo<PercentageBipolar>( PercentageShortBipolar( _mockVesselDeadAhead ) ),
                                         deadAheadAdjustmentRangeMin,
                                         deadAheadAdjustmentRangeMax );
}

PercentageUnipolar VesselControlAdjustments::EngineSyncAdjustment()
{
    // Effective Range of Engine Sync Adjustment is 0-12 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    constexpr auto engineSyncAdjustmentRangeMin = Convert::ConstantTo<PercentageUnipolar>( 0 );
    constexpr auto engineSyncAdjustmentRangeMax = Convert::ConstantTo<PercentageUnipolar>( 12 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    // NOTE that we do the scaling in the Type with the best resolution (i.e. - not the 'Short' one)
    return Convert::ScaleToReducedRange( Convert::TypeTo<PercentageUnipolar>( PercentageShort( _mockEngineSync ) ),
                                         engineSyncAdjustmentRangeMin,
                                         engineSyncAdjustmentRangeMax );
}

bool VesselControlAdjustments::IncDecThreeAxisGain( IncDec change )
{
    PercentageShort before = _mockGain;

    if ( change == IncDec::Increment )
    {
        _mockGain.Increment();
    }
    else if ( change == IncDec::Decrement )
    {
        _mockGain.Decrement();
    }
    else
    {
    }
    return before != _mockGain;
}


bool MockVesselControlAdjustments_SyncItem( AVX3Types::AdjustmentsRecordID recordID,
                                            AVX3Types::AdjustmentItemID itemID, uint8_t value )
{
    bool result = false;
    if ( recordID == AVX3Types::AdjustmentsRecordID::VesselAdjustments )
    {
        switch ( itemID )
        {
        case AVX3Types::AdjustmentItemID::ThreeAxisGain:
            _mockGain.Set( value );
            result = true;
            break;
        case AVX3Types::AdjustmentItemID::VesselIdleThrottle:
            _mockVesselIdleThrottle.Set( value );
            result = true;
            break;
        case AVX3Types::AdjustmentItemID::VesselZeroSpeed:
            _mockVesselZeroSpeed.Set( value );
            result = true;
            break;
        case AVX3Types::AdjustmentItemID::VesselDeadAhead:
            _mockVesselDeadAhead.Set( value );
            result = true;
            break;
        case AVX3Types::AdjustmentItemID::EngineSync:
            _mockEngineSync.Set( value );
            result = true;
            break;
        default:
            break;
        }
    }
    return result;
}

}
// namespace AVX3
