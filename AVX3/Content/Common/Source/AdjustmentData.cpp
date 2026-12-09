/// Data Structures for Adjustments for ALL Nodes (Records, Items, etc).
/// Expected to be Code-Gen'ed at a later date...
///

// Includes
#include "AdjustmentData.h"

#include "HamRTime/Macros.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


namespace AVX3
{

using AdjustmentItemFinder = AdjustmentItem* (*)(AdjustmentsRecordHeader& record);
using AdjustmentItemFinderMap = HamJet::RTE::Collections::StaticMap<AdjustmentsRecordID, AdjustmentItemFinder>;

static const AdjustmentItemFinderMap AdjustmentItemFinders[] =
{
    { AdjustmentsRecordID::VesselAdjustments, VesselAdjustmentsRecord::FindFirstItem },
    { AdjustmentsRecordID::PropulsionLineAdjustments, PropulsionLineAdjustmentsRecord::FindFirstItem },
};


AdjustmentItem* FindFirstItem( AdjustmentsRecordHeader& record )
{
    const AdjustmentItemFinder* pfinder = AdjustmentItemFinderMap::Find( AdjustmentItemFinders, NUM_ELEMS( AdjustmentItemFinders ),
                                                                         AdjustmentsRecordID( (uint32_t)record.RecordID & 0xF0 ) );
    if ( pfinder != nullptr )
    {
        return (*pfinder)(record);
    }
    return nullptr;
}


bool AdjustmentValueIsValid( AdjustmentItemID itemID, uint8_t value )
{
    switch ( itemID )
    {
    case AdjustmentItemID::None:
        return false;
    case AdjustmentItemID::IlluminationLevelArea0:
    case AdjustmentItemID::IlluminationLevelArea1:
    case AdjustmentItemID::IlluminationLevelArea2:
    case AdjustmentItemID::IlluminationLevelArea3:
    case AdjustmentItemID::IlluminationLevelArea4:
    case AdjustmentItemID::IlluminationLevelArea5:
    case AdjustmentItemID::NightVisionIlluminationLevelArea0:
    case AdjustmentItemID::NightVisionIlluminationLevelArea1:
    case AdjustmentItemID::NightVisionIlluminationLevelArea2:
    case AdjustmentItemID::NightVisionIlluminationLevelArea3:
    case AdjustmentItemID::NightVisionIlluminationLevelArea4:
    case AdjustmentItemID::NightVisionIlluminationLevelArea5:
        return IsValid( (IlluminationStep)value );
    case AdjustmentItemID::ThreeAxisGain:
    case AdjustmentItemID::VesselIdleThrottle:
    case AdjustmentItemID::EngineSync:
        return IsValid( (PercentageShort)value );
    case AdjustmentItemID::VesselZeroSpeed:
    case AdjustmentItemID::VesselDeadAhead:
    case AdjustmentItemID::VesselSwayRotationCompensation:
        return IsValid( (PercentageShortBipolar)value );
    case AdjustmentItemID::MinimumThrottleOutput:
        return IsValid( (PercentageShortBipolar)value );
    case AdjustmentItemID::MaximumThrottleOutput:
        return IsValid( (PercentageShortBipolar)value );
    case AdjustmentItemID::SteeringOpenLoopCurrent:
        return IsValid( (PercentageShortBipolar)value );
    case AdjustmentItemID::SteeringOpenLoopPulseTime:
        return IsValid( (PercentageShortBipolar)value );
    case AdjustmentItemID::ReverseOpenLoopCurrent:
        return IsValid( (PercentageShortBipolar)value );
    case AdjustmentItemID::ReverseOpenLoopPulseTime:
        return IsValid( (PercentageShortBipolar)value );
    case AdjustmentItemID::ForceOpenLoopBackup:
    case AdjustmentItemID::NightVisionMode:
        return IsValid( (Discrete)value );
    case AdjustmentItemID::PowerModeLock:
        return IsValid( (PropulsionLinePowerModeLock)value );
    case AdjustmentItemID::DPOverride:
        return IsValid( (Discrete)value );
    case AdjustmentItemID::JetAnchorThrowLength:
    case AdjustmentItemID::HelmCurve:
    case AdjustmentItemID::VolumeControlArea0:
    case AdjustmentItemID::VolumeControlArea1:
    case AdjustmentItemID::VolumeControlArea2:
    case AdjustmentItemID::VolumeControlArea3:
    case AdjustmentItemID::VolumeControlArea4:
    case AdjustmentItemID::VolumeControlArea5:
    case AdjustmentItemID::Language:
        // These are all TBD at this point!
        // Debug::Assert() to remind us we have work to do...
    default:
        // Don't use ToString() as that will return `nullptr` for anything truly unrecognized - which will crash WriteLine()...
        HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: UNRECOGNIZED or UNHANDLED AdjustmentItemID!!! (%u)", __FUNCTION__, itemID );
        _DEBUG_ASSERT_( false );
    }
    return false;
}

AdjustmentsRecordID PropulsionLineRecordId( PropulsionLineLocation propulsionLineLocation )
{
    if ( IsValid( propulsionLineLocation ) )
    {
        return static_cast<AdjustmentsRecordID>( (uint_fast8_t)AdjustmentsRecordID::PropulsionLineAdjustments + (uint_fast8_t)propulsionLineLocation );
    }

    return AdjustmentsRecordID::None;
}

}
// namespace AVX3
