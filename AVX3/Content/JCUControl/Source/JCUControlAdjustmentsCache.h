/// Manages the Adjustments Caching for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).


#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HJTypes/Types.h"
#include "AdjustmentsCache.h"

#include "JetControlAdjustments.h"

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
class JCUControlAdjustmentsCache : public AdjustmentsCache, public HamJet::RTE::Patterns::Highlander<JCUControlAdjustmentsCache>
{
public:
    static void Init();

    static void Load();


    // Accessor methods for Adjustments - All values are guaranteed to be 'Valid'.
    // PENDING:(WLF:) Can we also actually assume all values are also effectively guaranteed to be 'In Range'???

    static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopCurrent();
    static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopPulseTime();
    static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopCurrent();
    static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopPulseTime();


    struct CachedAdjustmentsData : public CachedAdjustmentsDataHeader
    {
        CachedAdjustmentItem SteeringOpenLoopCurrent;
        CachedAdjustmentItem SteeringOpenLoopPulseTime;
        CachedAdjustmentItem ReverseOpenLoopCurrent;
        CachedAdjustmentItem ReverseOpenLoopPulseTime;

        static const uint_fast8_t NominalItemCount = 4;

        CachedAdjustmentsData() :
            CachedAdjustmentsDataHeader( CachedAdjustmentsData::NominalItemCount ),
            SteeringOpenLoopCurrent{ HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustments, 0xFF, AVX3::AdjustmentsRecordHeader::DefaultGeneration,
        { HamJet::Types::AVX3Types::AdjustmentItemID::SteeringOpenLoopCurrent, PropulsionLineAdjustmentsRecord::DefaultOpenLoopCurrent} },
            SteeringOpenLoopPulseTime{ HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustments, 0xFF, AVX3::AdjustmentsRecordHeader::DefaultGeneration,
        { HamJet::Types::AVX3Types::AdjustmentItemID::SteeringOpenLoopPulseTime, PropulsionLineAdjustmentsRecord::DefaultOpenLoopPulseTime} },
            ReverseOpenLoopCurrent{ HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustments, 0xFF, AVX3::AdjustmentsRecordHeader::DefaultGeneration,
        { HamJet::Types::AVX3Types::AdjustmentItemID::ReverseOpenLoopCurrent, PropulsionLineAdjustmentsRecord::DefaultOpenLoopCurrent} },
            ReverseOpenLoopPulseTime{ HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustments, 0xFF, AVX3::AdjustmentsRecordHeader::DefaultGeneration,
        { HamJet::Types::AVX3Types::AdjustmentItemID::ReverseOpenLoopPulseTime, PropulsionLineAdjustmentsRecord::DefaultOpenLoopPulseTime} }
        { }

        void SetLocation( HamJet::Types::HJTypes::PropulsionLineLocation location )
        {
            SteeringOpenLoopCurrent.RecordID = PropulsionLineRecordId( location );
            SteeringOpenLoopPulseTime.RecordID = PropulsionLineRecordId( location );
            ReverseOpenLoopCurrent.RecordID = PropulsionLineRecordId( location );
            ReverseOpenLoopPulseTime.RecordID = PropulsionLineRecordId( location );
        }
    };

    static ErrorNo Status() { return Adjustments::Status(); }

private:
    // NOTE that even tho' the interface is all static, this is not quite a static class (due to the virtual functions) - So we don't delete the constructor.
    // BUT we do make it private as it is intended to only be called by the Init() function.
    JCUControlAdjustmentsCache() = default;

};

}
