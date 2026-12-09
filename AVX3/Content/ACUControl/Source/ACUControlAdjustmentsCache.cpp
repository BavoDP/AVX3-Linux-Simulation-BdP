/// Manages the Adjustments Cache for the other classes in this Node.
///
/// @file   ACUControlAdjustmentsCache.cpp
/// @date   16/08/2018
///

// Includes
#include "HamRTime/Compatibility.h"
#include "HamRTime/Utilities/CRC32.h"

#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "ACUControlAdjustmentsCache.h"

using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;


namespace AVX3
{

// Local Data
ACUControlAdjustmentsCache::CachedAdjustmentsData ACUControlAdjustmentsCache::_cacheData;


// Class Implementation

CachedAdjustmentItem* FindFirstItem( CachedAdjustmentsDataHeader& data )
{
    return &(static_cast<ACUControlAdjustmentsCache::CachedAdjustmentsData&>(data)).ThreeAxisGain;
}

void ACUControlAdjustmentsCache::Init()
{
    // This instantiates the Singleton instance of the ACUControlAdjustmentsCache!
    static ACUControlAdjustmentsCache instance;

    AdjustmentsCache::Init( _cacheData );
}

void ACUControlAdjustmentsCache::Load()
{
    AdjustmentsCache::Load();

    if ( _status == ErrorInvalid )
    {
        // Invalid file! This should actually never happen, but probably means the CRC is bad.
        // Restore it to it's default values...
        CachedAdjustmentsData defaultData;
        _cacheData = defaultData;
        UpdateCRC( _cacheData );
        SaveFile( &_cacheData );
        _status = ErrorDefaulted;
    }

    // Notify that we are 'Initialised'
    // Any changes to any Adjustments after this will be notified with an 'AdjustmentItemUpdated' Trigger
    AdjustmentsInitialised();
}


PercentageShort ACUControlAdjustmentsCache::Gain()
{
    PercentageShort result( _cacheData.ThreeAxisGain.Item.Value );
    return result;
}

}
// namespace AVX3
