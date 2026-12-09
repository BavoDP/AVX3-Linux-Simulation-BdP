/// Manages the Adjustments Backup for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///
/// @file   LCULocalControlAdjustmentsBackup.h
/// @date   20/06/2019
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HJTypes/Types.h"

#include "AdjustmentsBackup.h"


// Defines

// Types
namespace AVX3
{

    /// Manages the Adjustments Backup for the other classes in this Node.
    ///
    /// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
    /// This can be achieved with the use of Steppables, and by selecting valid defaults which are
    /// 'In Range' (as they should be).
    ///
    class LCULocalControlAdjustmentsBackup : public AdjustmentsBackup, public HamJet::RTE::Patterns::Highlander<LCULocalControlAdjustmentsBackup>
    {
    public:
        static void Init();

        static void Load();


        // Accessor methods for Adjustments - All values are guaranteed to be 'Valid'.
        // PENDING:(WLF:) Can we also actually assume all values are also effectively guaranteed to be 'In Range'???

        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineThrottleOutputMinimum();
        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineThrottleOutputMaximum();
        static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopCurrent();
        static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopPulseTime();
        static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopCurrent();
        static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopPulseTime();
        static HamJet::Types::HJTypes::Discrete ForceOpenLoopBackup();

    private:
        // NOTE that even tho' the interface is all static, this is not quite a static class (due
        // to the virtual functions) - So we don't delete the constructor.
        // BUT we do make it private as it is intended to only be called by the Init() function.
        LCULocalControlAdjustmentsBackup() = default;

        static PropulsionLineAdjustmentsRecord _propulsionLineAdjustments;

        static AdjustmentsRecordHeader* const _precords[];

    };

}
