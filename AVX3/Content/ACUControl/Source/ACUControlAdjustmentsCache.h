/// Manages the Adjustments Caching for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///
/// @file   ACUControlAdjustmentsCache.h
/// @date   16/08/2018
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HJTypes/Types.h"

#include "AdjustmentsCache.h"


// Defines

// Types
namespace AVX3
{

/// Manages the Adjustments Caching for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///
class ACUControlAdjustmentsCache : public AdjustmentsCache, public HamJet::RTE::Patterns::Highlander<ACUControlAdjustmentsCache>
{
public:
    static void Init();

    static void Load();


    // Accessor methods for Adjustments - All values are guaranteed to be 'Valid'.
    // PENDING:(WLF:) Can we also actually assume all values are also effectively guaranteed to be 'In Range'???

    static HamJet::Types::HJTypes::PercentageShort Gain();

    struct CachedAdjustmentsData : public CachedAdjustmentsDataHeader
    {
        CachedAdjustmentItem ThreeAxisGain;

        static const uint_fast8_t NominalItemCount = 1;

        CachedAdjustmentsData() :
            CachedAdjustmentsDataHeader( CachedAdjustmentsData::NominalItemCount ),
            ThreeAxisGain
            { HamJet::Types::AVX3Types::AdjustmentsRecordID::VesselAdjustments, 0xFF, AVX3::AdjustmentsRecordHeader::DefaultGeneration,
                { HamJet::Types::AVX3Types::AdjustmentItemID::ThreeAxisGain, VesselAdjustmentsRecord::DefaultThreeAxisGain }
            }
        { }
    };

private:
    // NOTE that even tho' the interface is all static, this is not quite a static class (due
    // to the virtual functions) - So we don't delete the constructor.
    // BUT we do make it private as it is intended to only be called by the Init() function.
    ACUControlAdjustmentsCache() = default;


    static CachedAdjustmentsData _cacheData;

};

}
// namespace AVX3
