/// Manages the Adjustments Ownership for the other classes in this Node.
///

// Includes
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"

#include "PCUPropulsionLineAdjustmentsOwner.h"
#include "PropulsionControlAdjustments.h"
#include "PCUPropulsionLineParameters.h"

#include "HJDataUtilities/Convert.h"
#include "Context.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::DataAccess;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;

namespace
{
    // Local Data
    AVX3::PropulsionLineAdjustmentsRecord adjustmentData;

    Steppable<HamJet::Types::HJTypes::PercentageShortBipolar, 10> propulsionLineMinimumThrottle;
    Steppable<HamJet::Types::HJTypes::PercentageShortBipolar, 10> propulsionLineMaximumThrottle;
    Steppable<HamJet::Types::HJTypes::PercentageShortBipolar, 4> propulsionLineSteeringOpenLoopCurrent;
    Steppable<HamJet::Types::HJTypes::PercentageShortBipolar, 4> propulsionLineSteeringOpenLoopPulseTime;
    Steppable<HamJet::Types::HJTypes::PercentageShortBipolar, 4> propulsionLineReverseOpenLoopCurrent;
    Steppable<HamJet::Types::HJTypes::PercentageShortBipolar, 4> propulsionLineReverseOpenLoopPulseTime;
    EnumSteppable<HamJet::Types::HJTypes::Discrete, uint8_t, &HamJet::Types::IsValid> propulsionLineForceOpenLoopBackup;
    EnumSteppable<PropulsionLinePowerModeLock, uint8_t, HamJet::Types::IsValid> propulsionLinePowerModeLock;
    EnumSteppable<HamJet::Types::HJTypes::Discrete, uint8_t, &HamJet::Types::IsValid> dpOverride;
}


namespace AVX3
{
// Local Data

// Class Implementation

// Accessor methods for Adjustments - All values are guaranteed to be 'In Range'
// Even tho' these are short (maybe one-line) functions, we still put them in the .cpp file
// so that they can be mocked by Unit Tests (and we mock them mercilessly!)

PercentageShortBipolar PropulsionControlAdjustments::PropulsionLineThrottleOutputMinimum()
{
    return propulsionLineMinimumThrottle;
}

PercentageShortBipolar PropulsionControlAdjustments::PropulsionLineThrottleOutputMaximum()
{
    return propulsionLineMaximumThrottle;
}

PercentageShortBipolar PropulsionControlAdjustments::PropulsionLineSteeringOpenLoopCurrent()
{
    return propulsionLineSteeringOpenLoopCurrent;
}

PercentageShortBipolar PropulsionControlAdjustments::PropulsionLineSteeringOpenLoopPulseTime()
{
    return propulsionLineSteeringOpenLoopPulseTime;
}

PercentageShortBipolar PropulsionControlAdjustments::PropulsionLineReverseOpenLoopCurrent()
{
    return propulsionLineReverseOpenLoopCurrent;
}

PercentageShortBipolar PropulsionControlAdjustments::PropulsionLineReverseOpenLoopPulseTime()
{
    return propulsionLineReverseOpenLoopPulseTime;
}

PercentageBipolar PropulsionControlAdjustments::ThrottleOutputMinimumAdjustment()
{
    return ThrottleOutputAbsoluteAdjustment( propulsionLineMinimumThrottle );
}

PercentageBipolar PropulsionControlAdjustments::ThrottleOutputMaximumAdjustment()
{
    return ThrottleOutputAbsoluteAdjustment( propulsionLineMaximumThrottle );
}

Discrete PropulsionControlAdjustments::PropulsionLineForceOpenLoopBackup()
{
    return propulsionLineForceOpenLoopBackup;
}

PropulsionLinePowerModeLock PropulsionControlAdjustments::PropulsionLinePowerModeLock()
{
    return propulsionLinePowerModeLock;
}

Discrete PropulsionControlAdjustments::DPOverride()
{
    return dpOverride;
}

PercentageBipolar PropulsionControlAdjustments::ThrottleOutputAbsoluteAdjustment( PercentageShortBipolar& throttleAdjustment )
{
    // Effective Range of Throttle Output Minimum Adjustment is 0-10 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    constexpr auto throttleOutputAdjustmentRangeMin = Convert::ConstantTo<PercentageBipolar>( -10.0 );
    constexpr auto throttleOutputAdjustmentRangeMax = Convert::ConstantTo<PercentageBipolar>( 10.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    return Convert::ScaleToReducedRange( Convert::TypeTo<PercentageBipolar, PercentageShortBipolar>( throttleAdjustment ),
                                         throttleOutputAdjustmentRangeMin,
                                         throttleOutputAdjustmentRangeMax );
}


void PCUPropulsionLineAdjustmentsOwner::Init()
{
    // This instantiates the Singleton instance of the PCUPropulsionLineAdjustmentsOwner!
    static PCUPropulsionLineAdjustmentsOwner instance;
    // and all its data
    static AdjustmentsOwnerData adjustmentOwnerData( adjustmentData );
    AdjustmentsOwner::Init( AdjustmentsOwner::DataVector( adjustmentOwnerData ) );
}

void PCUPropulsionLineAdjustmentsOwner::Load()
{
    adjustmentData.SetLocation( Context::PropulsionLineLocation() );

    AdjustmentsOwner::Load();

    if ( _status == ErrorInvalid )
    {
        // Invalid file! This should actually never happen, but probably means the CRC is bad.
        // Restore it to it's default values...
        PropulsionLineAdjustmentsRecord defaultRecord;
        adjustmentData = defaultRecord;
        adjustmentData.SetLocation( Context::PropulsionLineLocation() );
        UpdateCRC( adjustmentData );
        SaveFile( &adjustmentData );
        _status = ErrorDefaulted;
    }

    propulsionLineMinimumThrottle.Set( adjustmentData.MinimumThrottleOutput.Value );
    propulsionLineMaximumThrottle.Set( adjustmentData.MaximumThrottleOutput.Value );
    propulsionLineSteeringOpenLoopCurrent.Set( adjustmentData.SteeringOpenLoopCurrent.Value );
    propulsionLineSteeringOpenLoopPulseTime.Set( adjustmentData.SteeringOpenLoopPulseTime.Value );
    propulsionLineReverseOpenLoopCurrent.Set( adjustmentData.ReverseOpenLoopCurrent.Value );
    propulsionLineReverseOpenLoopPulseTime.Set( adjustmentData.ReverseOpenLoopPulseTime.Value );
    propulsionLineForceOpenLoopBackup.Set( adjustmentData.ForceOpenLoopBackup.Value );
    propulsionLinePowerModeLock.Set( adjustmentData.PowerModeLock.Value );
    dpOverride.Set( adjustmentData.DPOverride.Value );

    // Notify that we are 'Initialised'
    // Any changes to any Adjustments after this will be notified with an 'AdjustmentItemUpdated' Trigger
    AdjustmentsInitialised();
}


bool AdjustmentsOwner::IsMasterForRecord( AdjustmentsRecordID recordID )
{
    // NOTE that ONLY the 'Active' Leader is regarded as the 'Master'.
    // We deliberately don't allow a 'Standdown' Leader to be the Master
    // as trying to synchronise Adjustments Records would be a friggin' nightmare - so
    // we simplify it to just "Active Rules OK".
    // PENDING:(WLF:) Need to check this with Systems...
    switch ( recordID )
    {
        // Master for Propulsion Line Adjustments only
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsPortOuter:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsStarboardOuter:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsPortInner:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsStarboardInner:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentre:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentrePort:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentreStarboard:
            return ( LeadershipManager::State() == LeadershipState::Active );
        default:
            return false;
    }
}


bool PCUPropulsionLineAdjustmentsOwner::SyncItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, uint8_t value )
{
    // Call the base 'SyncItem()' to do most of the work for us...
    bool changed = Adjustments::SyncItem( recordID, itemID, value );

    // If something changed, update our Steppable...
    if ( changed )
    {
        switch ( itemID )
        {
            case AdjustmentItemID::MinimumThrottleOutput:
                propulsionLineMinimumThrottle.Set( value );
                break;

            case AdjustmentItemID::MaximumThrottleOutput:
                propulsionLineMaximumThrottle.Set( value );
                break;

            case AdjustmentItemID::SteeringOpenLoopCurrent:
                propulsionLineSteeringOpenLoopCurrent.Set( value );
                break;

            case AdjustmentItemID::SteeringOpenLoopPulseTime:
                propulsionLineSteeringOpenLoopPulseTime.Set( value );
                break;

            case AdjustmentItemID::ReverseOpenLoopCurrent:
                propulsionLineReverseOpenLoopCurrent.Set( value );
                break;

            case AdjustmentItemID::ReverseOpenLoopPulseTime:
                propulsionLineReverseOpenLoopPulseTime.Set( value );
                break;

            case AdjustmentItemID::ForceOpenLoopBackup:
                propulsionLineForceOpenLoopBackup.Set( value );
                break;

            case AdjustmentItemID::PowerModeLock:
                propulsionLinePowerModeLock.Set( value );
                break;

            case AdjustmentItemID::DPOverride:
                dpOverride.Set( value );
                break;

            default:
                break;
        }
    }
    return changed;
}

bool PCUPropulsionLineAdjustmentsOwner::IncDecItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, IncDec change )
{
    bool changed = false;

    // NOTE that only the 'Active' (Master) can change values...
    if ( (_status == ErrorOK) &&
         OperatingConditionManager::IsOperational() &&
         IsMasterForRecord( recordID ) )
    {
        uint8_t value;

        switch ( itemID )
        {
            case AdjustmentItemID::MinimumThrottleOutput:
                changed = DoIncDec( change, adjustmentData.MinimumThrottleOutput, propulsionLineMinimumThrottle );
                value = propulsionLineMinimumThrottle;
                break;

            case AdjustmentItemID::MaximumThrottleOutput:
                changed = DoIncDec( change, adjustmentData.MaximumThrottleOutput, propulsionLineMaximumThrottle );
                value = propulsionLineMaximumThrottle;
                break;

            case AdjustmentItemID::SteeringOpenLoopCurrent:
                changed = DoIncDec( change, adjustmentData.SteeringOpenLoopCurrent, propulsionLineSteeringOpenLoopCurrent );
                value = propulsionLineSteeringOpenLoopCurrent;
                break;

            case AdjustmentItemID::SteeringOpenLoopPulseTime:
                changed = DoIncDec( change, adjustmentData.SteeringOpenLoopPulseTime, propulsionLineSteeringOpenLoopPulseTime );
                value = propulsionLineSteeringOpenLoopPulseTime;
                break;

            case AdjustmentItemID::ReverseOpenLoopCurrent:
                changed = DoIncDec( change, adjustmentData.ReverseOpenLoopCurrent, propulsionLineReverseOpenLoopCurrent );
                value = propulsionLineReverseOpenLoopCurrent;
                break;

            case AdjustmentItemID::ReverseOpenLoopPulseTime:
                changed = DoIncDec( change, adjustmentData.ReverseOpenLoopPulseTime, propulsionLineReverseOpenLoopPulseTime );
                value = propulsionLineReverseOpenLoopPulseTime;
                break;

            case AdjustmentItemID::ForceOpenLoopBackup:
                changed = DoIncDec( change, adjustmentData.ForceOpenLoopBackup, propulsionLineForceOpenLoopBackup );
                value = propulsionLineForceOpenLoopBackup.Value();
                break;

            case AdjustmentItemID::PowerModeLock:
                changed = DoIncDec( change, adjustmentData.PowerModeLock, propulsionLinePowerModeLock );
                value = propulsionLinePowerModeLock.Value();
                break;

            case AdjustmentItemID::DPOverride:
                changed = DoIncDec( change, adjustmentData.DPOverride, dpOverride );
                value = dpOverride.Value();
                break;

            default:
                break;
        }
        if ( changed )
        {
            ItemChanged( change, recordID, itemID, value );
        }
    }
    return changed;
}

}
