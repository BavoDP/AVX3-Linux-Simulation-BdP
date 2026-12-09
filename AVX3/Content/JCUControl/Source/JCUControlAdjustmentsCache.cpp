/// Manages the Adjustments Cache for the other classes in this Node.

// Includes
#include "JCUControlAdjustmentsCache.h"
#include "Context.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


namespace AVX3
{

// Local Functions
static PercentageShortBipolar OpenLoopCurrentAbsoluteAdjustment( PercentageShortBipolar openLoopCurrentAdjustment )
{
    // Effective Range of Open Loop Current Adjustment is 0-20 %
    constexpr auto openLoopCurrentAdjustmentRangeMin = Convert::ConstantTo<PercentageShortBipolar>( -20.0 );
    constexpr auto openLoopCurrentAdjustmentRangeMax = Convert::ConstantTo<PercentageShortBipolar>( 20.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    return Convert::ScaleToReducedRange( openLoopCurrentAdjustment,
                                         openLoopCurrentAdjustmentRangeMin,
                                         openLoopCurrentAdjustmentRangeMax );
}

static PercentageShortBipolar OpenLoopPulseTimeAbsoluteAdjustment( PercentageShortBipolar openloopPulseTimeAdjustment )
{
    // Effective Range of Open Loop Pulse Time Adjustment is 0-20 %
    constexpr auto openLoopPulseTimeAdjustmentRangeMin = Convert::ConstantTo<PercentageShortBipolar>( -20.0 );
    constexpr auto openLoopPulseTimeAdjustmentRangeMax = Convert::ConstantTo<PercentageShortBipolar>( 20.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    return Convert::ScaleToReducedRange( openloopPulseTimeAdjustment,
                                         openLoopPulseTimeAdjustmentRangeMin,
                                         openLoopPulseTimeAdjustmentRangeMax );
}


// Local Data
JCUControlAdjustmentsCache::CachedAdjustmentsData cacheData;


// Class Implementation

CachedAdjustmentItem* FindFirstItem( CachedAdjustmentsDataHeader& data )
{
    return &( static_cast<JCUControlAdjustmentsCache::CachedAdjustmentsData&>( data ) ).SteeringOpenLoopCurrent;
}

void JCUControlAdjustmentsCache::Init()
{
    // This instantiates the Singleton instance of the JCUControlAdjustmentsCache!
    static JCUControlAdjustmentsCache instance;

    AdjustmentsCache::Init( cacheData );
}

void JCUControlAdjustmentsCache::Load()
{
    AdjustmentsCache::Load();

    if ( _status == ErrorInvalid )
    {
        // Invalid file! This should actually never happen, but probably means the CRC is bad.
        // Restore it to it's default values...
        CachedAdjustmentsData defaultData;
        cacheData = defaultData;
        UpdateCRC( cacheData );
        SaveFile( &cacheData );
        _status = ErrorDefaulted;
    }

    cacheData.SetLocation( Context::PropulsionLineLocation() );

    // Notify that we are 'Initialised'
    // Any changes to any Adjustments after this will be notified with an 'AdjustmentItemUpdated' Trigger
    AdjustmentsInitialised();
}

PercentageShortBipolar JCUControlAdjustmentsCache::SteeringOpenLoopCurrent()
{
    PercentageShortBipolar result( cacheData.SteeringOpenLoopCurrent.Item.Value );
    return result;
}

PercentageShortBipolar JCUControlAdjustmentsCache::SteeringOpenLoopPulseTime()
{
    PercentageShortBipolar result( cacheData.SteeringOpenLoopPulseTime.Item.Value );
    return result;
}

PercentageShortBipolar JCUControlAdjustmentsCache::ReverseOpenLoopCurrent()
{
    PercentageShortBipolar result( cacheData.ReverseOpenLoopCurrent.Item.Value );
    return result;
}

PercentageShortBipolar JCUControlAdjustmentsCache::ReverseOpenLoopPulseTime()
{
    PercentageShortBipolar result( cacheData.ReverseOpenLoopPulseTime.Item.Value );
    return result;
}


PercentageShortBipolar JetControlAdjustments::SteeringOpenLoopCurrentAdjustment()
{
    return OpenLoopCurrentAbsoluteAdjustment( JCUControlAdjustmentsCache::SteeringOpenLoopCurrent() );
}

PercentageShortBipolar JetControlAdjustments::SteeringOpenLoopPulseTimeAdjustment()
{
    return OpenLoopPulseTimeAbsoluteAdjustment( JCUControlAdjustmentsCache::SteeringOpenLoopPulseTime() );
}

PercentageShortBipolar JetControlAdjustments::ReverseOpenLoopCurrentAdjustment()
{
    return OpenLoopCurrentAbsoluteAdjustment( JCUControlAdjustmentsCache::ReverseOpenLoopCurrent() );
}

PercentageShortBipolar JetControlAdjustments::ReverseOpenLoopPulseTimeAdjustment()
{
    return OpenLoopPulseTimeAbsoluteAdjustment( JCUControlAdjustmentsCache::ReverseOpenLoopPulseTime() );
}

ErrorNo JetControlAdjustments::Status()
{
    return Adjustments::Status();
}

}
// namespace AVX3
