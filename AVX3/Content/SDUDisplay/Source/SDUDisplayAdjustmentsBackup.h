/// Manages the Adjustments Backup for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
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
class SDUDisplayAdjustmentsBackup : public AdjustmentsBackup, public HamJet::RTE::Patterns::Highlander<SDUDisplayAdjustmentsBackup>
{
public:
    static void Init();

    static void Load();


    // Accessor methods for Adjustments - All values are guaranteed to be 'Valid'.
    // PENDING:(WLF:) Can we also actually assume all values are also effectively guaranteed to be 'In Range'???

    static HamJet::Types::HJTypes::Discrete NightVisionMode();
    static HamJet::Types::HJTypes::PercentageShort Gain();
    static HamJet::Types::HJTypes::PercentageShort VesselIdleThrottle();
    static HamJet::Types::HJTypes::PercentageShortBipolar VesselZeroSpeed();
    static HamJet::Types::HJTypes::PercentageShortBipolar VesselDeadAhead();

    static HamJet::Types::HJTypes::PercentageShort EngineSync();
    static HamJet::Types::HJTypes::PercentageShortBipolar MinimumThrottleOutput( HamJet::Types::HJTypes::PropulsionLineLocation location );
    static HamJet::Types::HJTypes::PercentageShortBipolar MaximumThrottleOutput( HamJet::Types::HJTypes::PropulsionLineLocation location );
    static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopCurrent( HamJet::Types::HJTypes::PropulsionLineLocation location );
    static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopPulseTime( HamJet::Types::HJTypes::PropulsionLineLocation location );
    static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopCurrent( HamJet::Types::HJTypes::PropulsionLineLocation location );
    static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopPulseTime( HamJet::Types::HJTypes::PropulsionLineLocation location );
    static HamJet::Types::HJTypes::Discrete ForceOpenLoop( HamJet::Types::HJTypes::PropulsionLineLocation location );

private:
    // NOTE that even tho' the interface is all static, this is not quite a static class (due
    // to the virtual functions) - So we don't delete the constructor.
    // BUT we do make it private as it is intended to only be called by the Init() function.
    SDUDisplayAdjustmentsBackup() = default;


    static VesselAdjustmentsRecord _vesselAdjustments;
    static PropulsionLineAdjustmentsRecord _propulsionLineAdjustments[];

    static AdjustmentsRecordHeader* const _precords[];

};

}
// namespace AVX3
