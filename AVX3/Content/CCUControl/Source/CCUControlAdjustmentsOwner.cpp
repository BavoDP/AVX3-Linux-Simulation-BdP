/// Manages the Adjustments Ownership for the other classes in this Node.
///

// Includes
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"

#include "CCUControlAdjustmentsOwner.h"
#include "CCUControlParameters.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "HJDataUtilities/Convert.h"
#include "Context.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::DataAccess;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Models::SystemModels::AVX3;


namespace
{
    // Local Data
    AVX3::VesselAdjustmentsRecord vesselAdjustmentData;
    AVX3::PropulsionLineAdjustmentsRecord propulsionLineAdjustmentData;

    EnumSteppable<IlluminationStep, uint8_t, HamJet::Types::IsValid> areaIlluminationLevels[SystemConstraints::MaximumAreas];
    EnumSteppable<Discrete, uint8_t, &HamJet::Types::IsValid> nightVisionMode;
    EnumSteppable<IlluminationStep, uint8_t, HamJet::Types::IsValid> areaNightVisionIlluminationLevels[SystemConstraints::MaximumAreas];
    Steppable<PercentageShort, 4> gain;
    Steppable<PercentageShort, 10> vesselIdleThrottle;
    Steppable<PercentageShortBipolar, 10> vesselZeroSpeed;
    Steppable<PercentageShortBipolar, 10> vesselDeadAhead;
    Steppable<PercentageShort, 10> engineSync;

    Steppable<PercentageShortBipolar, 10> propulsionLineMinimumThrottle;
    Steppable<PercentageShortBipolar, 10> propulsionLineMaximumThrottle;
    Steppable<PercentageShortBipolar, 4> propulsionLineSteeringOpenLoopCurrent;
    Steppable<PercentageShortBipolar, 4> propulsionLineSteeringOpenLoopPulseTime;
    Steppable<PercentageShortBipolar, 4> propulsionLineReverseOpenLoopCurrent;
    Steppable<PercentageShortBipolar, 4> propulsionLineReverseOpenLoopPulseTime;
    EnumSteppable<Discrete, uint8_t, &HamJet::Types::IsValid> propulsionLineForceOpenLoopBackup;


    // Local Functions
    PercentageShortBipolar OpenLoopCurrentAbsoluteAdjustment( PercentageShortBipolar openLoopCurrentAdjustment )
    {
        // Effective Range of Open Loop Current Adjustment is 0-20 %
        constexpr auto openLoopCurrentAdjustmentRangeMin = Convert::ConstantTo<PercentageShortBipolar>( -20.0 );
        constexpr auto openLoopCurrentAdjustmentRangeMax = Convert::ConstantTo<PercentageShortBipolar>( 20.0 );

        // Adjustments are ALWAYS guaranteed to be 'In Range'
        return Convert::ScaleToReducedRange( openLoopCurrentAdjustment,
                                             openLoopCurrentAdjustmentRangeMin,
                                             openLoopCurrentAdjustmentRangeMax );
    }

    PercentageShortBipolar OpenLoopPulseTimeAbsoluteAdjustment( PercentageShortBipolar openloopPulseTimeAdjustment )
    {
        // Effective Range of Open Loop Pulse Time Adjustment is 0-20 %
        constexpr auto openLoopPulseTimeAdjustmentRangeMin = Convert::ConstantTo<PercentageShortBipolar>( -20.0 );
        constexpr auto openLoopPulseTimeAdjustmentRangeMax = Convert::ConstantTo<PercentageShortBipolar>( 20.0 );

        // Adjustments are ALWAYS guaranteed to be 'In Range'
        return Convert::ScaleToReducedRange( openloopPulseTimeAdjustment,
                                             openLoopPulseTimeAdjustmentRangeMin,
                                             openLoopPulseTimeAdjustmentRangeMax );
    }
}

namespace AVX3
{
// Class Implementation

// Accessor methods for Adjustments - All values are guaranteed to be 'In Range'
// Even tho' these are short (maybe one-line) functions, we still put them in the .cpp file
// so that they can be mocked by Unit Tests (and we mock them mercilessly!)

IlluminationStep VesselControlAdjustments::AreaIlluminationLevel( uint_fast8_t areaIndex )
{
    _DEBUG_ASSERT_INFO_( areaIndex < SystemConstraints::MaximumAreas, "Illegal areaIndex in CCUControlAdjustmentsOwner::AreaIlluminationLevel" );
    if ( areaIndex >= SystemConstraints::MaximumAreas )
    {
        return IlluminationStep::Off;
    }
    if ( NightVisionMode() == Discrete::On )
    {
        return areaNightVisionIlluminationLevels[ areaIndex ];
    }
    return areaIlluminationLevels[ areaIndex ];
}

Discrete VesselControlAdjustments::NightVisionMode()
{
    return nightVisionMode;
}

PercentageShort VesselControlAdjustments::Gain()
{
    return gain;
}

PercentageShort VesselControlAdjustments::VesselIdleThrottle()
{
    return vesselIdleThrottle;
}

PercentageShortBipolar VesselControlAdjustments::VesselZeroSpeed()
{
    return vesselZeroSpeed;
}

PercentageShortBipolar VesselControlAdjustments::VesselDeadAhead()
{
    return vesselDeadAhead;
}

PercentageShort VesselControlAdjustments::EngineSync()
{
    return engineSync;
}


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

PropulsionLinePowerModeLock PropulsionControlAdjustments::PropulsionLinePowerModeLock()
{
    // PENDING: FP Merge: Not implemented for CCU yet!
    return PropulsionLinePowerModeLock::None;
}


Discrete PropulsionControlAdjustments::PropulsionLineForceOpenLoopBackup()
{
    return propulsionLineForceOpenLoopBackup;
}

Discrete PropulsionControlAdjustments::DPOverride()
{
    // PENDING: DP: Not supported in AVXexpress - probably never will be (and if it ever is we'll most likely need DPIUs on the Ring Bus)
    return Discrete::NotFitted;
}


PercentageShortBipolar JetControlAdjustments::SteeringOpenLoopCurrentAdjustment()
{
    return OpenLoopCurrentAbsoluteAdjustment( PropulsionControlAdjustments::PropulsionLineSteeringOpenLoopCurrent() );
}

PercentageShortBipolar JetControlAdjustments::SteeringOpenLoopPulseTimeAdjustment()
{
    return OpenLoopPulseTimeAbsoluteAdjustment( PropulsionControlAdjustments::PropulsionLineSteeringOpenLoopPulseTime() );
}

PercentageShortBipolar JetControlAdjustments::ReverseOpenLoopCurrentAdjustment()
{
    return OpenLoopCurrentAbsoluteAdjustment( PropulsionControlAdjustments::PropulsionLineReverseOpenLoopCurrent() );
}

PercentageShortBipolar JetControlAdjustments::ReverseOpenLoopPulseTimeAdjustment()
{
    return OpenLoopPulseTimeAbsoluteAdjustment( PropulsionControlAdjustments::PropulsionLineReverseOpenLoopPulseTime() );
}

ErrorNo JetControlAdjustments::Status()
{
    return Adjustments::Status();
}


PercentageShort VesselControlAdjustments::IdleThrottleAdjustment()
{
    // Effective Range of Vessel Idle Throttle Adjustment is 0-MaximumIdleAdjustment %, should default to 25%

    constexpr auto idleThrottleAdjustmentRangeMin = Convert::ConstantTo<PercentageShort>( 0 );
    auto idleThrottleAdjustmentRangeMax = DEPRECATEDVesselControlParameters::MaximumIdleThrottleAdjustment();

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    return Convert::ScaleToReducedRange( PercentageShort( vesselIdleThrottle ),
                                         idleThrottleAdjustmentRangeMin,
                                         idleThrottleAdjustmentRangeMax );
}

PercentageBipolar VesselControlAdjustments::ZeroSpeedAdjustment()
{
    // Effective Range of Vessel Zero-Speed Adjustment is +/-15 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    //      : #6595 (http://hamctl/trac/ticket/6595)
    constexpr auto zeroSpeedAdjustmentRangeMin = Convert::ConstantTo<PercentageBipolar>( -15.0 );
    constexpr auto zeroSpeedAdjustmentRangeMax = Convert::ConstantTo<PercentageBipolar>( 15.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    // NOTE that we do the scaling in the Type with the best resolution (i.e. - not the 'Short' one)
    return Convert::ScaleToReducedRange( Convert::TypeTo<PercentageBipolar>( PercentageShortBipolar( vesselZeroSpeed ) ),
                                         zeroSpeedAdjustmentRangeMin,
                                         zeroSpeedAdjustmentRangeMax );
}

PercentageBipolar VesselControlAdjustments::DeadAheadAdjustment()
{
    // Effective Range of Vessel Zero-Speed Adjustment is +/-15 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    //      : #6595 (http://hamctl/trac/ticket/6595)
    constexpr auto deadAheadAdjustmentRangeMin = Convert::ConstantTo<PercentageBipolar>( -15.0 );
    constexpr auto deadAheadAdjustmentRangeMax = Convert::ConstantTo<PercentageBipolar>( 15.0 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    // NOTE that we do the scaling in the Type with the best resolution (i.e. - not the 'Short' one)
    return Convert::ScaleToReducedRange( Convert::TypeTo<PercentageBipolar>( PercentageShortBipolar( vesselDeadAhead ) ),
                                         deadAheadAdjustmentRangeMin,
                                         deadAheadAdjustmentRangeMax );
}

PercentageUnipolar VesselControlAdjustments::EngineSyncAdjustment()
{
    // Effective Range of Engine Sync Threshold Adjustment is 0-12 %
    // Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design
    //              \2016-04 Node Application Architecture\Work\Adjustments\AVX Adjustments Summary.xlsx"
    constexpr auto engineSyncAdjustmentRangeMin = Convert::ConstantTo<PercentageUnipolar>( 0 );
    constexpr auto engineSyncAdjustmentRangeMax = Convert::ConstantTo<PercentageUnipolar>( 12 );

    // Adjustments are ALWAYS guaranteed to be 'In Range'
    // NOTE that we do the scaling in the Type with the best resolution (i.e. - not the 'Short' one)
    return Convert::ScaleToReducedRange( Convert::TypeTo<PercentageUnipolar>( PercentageShort( engineSync ) ),
                                         engineSyncAdjustmentRangeMin,
                                         engineSyncAdjustmentRangeMax );
}


bool VesselControlAdjustments::IncDecThreeAxisGain( IncDec change )
{
    return CCUControlAdjustmentsOwner::IncDecThreeAxisGain( change );
}

bool CCUControlAdjustmentsOwner::IncDecThreeAxisGain( IncDec change )
{
    return Highlander::Instance().IncDecItem( vesselAdjustmentData.RecordID,
                                              AdjustmentItemID::ThreeAxisGain, change );
}


bool VesselControlAdjustments::IncDecAreaIllumination( uint_fast8_t areaIndex, IncDec change )
{
    return CCUControlAdjustmentsOwner::IncDecAreaIllumination( areaIndex, change );
}

bool CCUControlAdjustmentsOwner::IncDecAreaIllumination( uint_fast8_t areaIndex, IncDec change )
{
    _DEBUG_ASSERT_INFO_( areaIndex < SystemConstraints::MaximumAreas, "Illegal areaIndex in VCUControlAdjustmentsOwner::IncDecAreaIllumination()" );
    if ( areaIndex < SystemConstraints::MaximumAreas )
    {
        uint_fast8_t baseIndex = ( nightVisionMode == Discrete::On ) ? (uint_fast8_t)AdjustmentItemID::NightVisionIlluminationLevelArea0
                                                                     : (uint_fast8_t)AdjustmentItemID::IlluminationLevelArea0;
        AdjustmentItemID id = static_cast<AdjustmentItemID>( baseIndex + areaIndex );
        if ( ( change != IncDec::Decrement ) ||
             ( VesselControlAdjustments::AreaIlluminationLevel( areaIndex ) > IlluminationStep::Minimum ) ||
             DEPRECATEDVesselControlParameters::IlluminationOffIsAllowed() )
        {
            return Highlander::Instance().IncDecItem( AdjustmentsRecordID::VesselAdjustments,
                                                      id, change );
        }
    }
    return false;
}


void CCUControlAdjustmentsOwner::CheckAdjustments()
{
    if ( Status() == ErrorNo::ErrorNotInitialised )
    {
        return;
    }

    bool changed = false;
    if ( !DEPRECATEDVesselControlParameters::IlluminationOffIsAllowed() )
    {
        for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumAreas; i++ )
        {
            // Check all the 'normal' Dimming Levels...
            if ( areaIlluminationLevels[i] == IlluminationStep::Off )
            {
                areaIlluminationLevels[i].Set( (uint8_t)IlluminationStep::Minimum );
                auto* precordItem = (&vesselAdjustmentData.IlluminationLevelArea0) + i;
                precordItem->Value = areaIlluminationLevels[i].Value();
                // Record EVERY change in the Generation - that way if we were out-of-sync with our Peer, we should still be out-of-sync
                // by Generation - which is easier to resolve than being out by data value...
                vesselAdjustmentData.Generation = NextGeneration( vesselAdjustmentData.Generation );
                changed = true;
            }
            // Check all the 'NVIS' Dimming Levels...
            if ( areaNightVisionIlluminationLevels[i] == IlluminationStep::Off )
            {
                areaNightVisionIlluminationLevels[i].Set( (uint8_t)IlluminationStep::Minimum );
                auto* precordItem = (&vesselAdjustmentData.NightVisionIlluminationLevelArea0) + i;
                precordItem->Value = areaNightVisionIlluminationLevels[i].Value();
                // Record EVERY change in the Generation - that way if we were out-of-sync with our Peer, we should still be out-of-sync
                // by Generation - which is easier to resolve than being out by data value...
                vesselAdjustmentData.Generation = NextGeneration( vesselAdjustmentData.Generation );
                changed = true;
            }
        }
    }
    {
        bool allowed = DEPRECATEDVesselControlParameters::NightVisionModeIsAllowed();
        // NOTE that this desired functionality depends on:
        //  - Discrete Off/On == 0/1 and VALID; and
        //  - Discrete Error == 2 and INVALID (so far this is the same as what all Discrete Adjustments rely on); and
        //  - Discrete Not-Fitted == 3 and VALID (and "Not-Fitted" is normally regarded as "Valid but out-of-range")
        if ( !allowed )
        {
            // We will check below if this has caused a change or not...
            nightVisionMode.Set( Discrete::NotFitted );
        }
        else if ( nightVisionMode == Discrete::NotFitted )
        {
            // Just been allowed - default to 'Off'
            nightVisionMode.Set( Discrete::Off );
        }
        else
        {
            // Nothing to do!
        }
        if ( vesselAdjustmentData.NightVisionMode.Value != nightVisionMode.Value() )
        {
            vesselAdjustmentData.NightVisionMode.Value = nightVisionMode.Value();
            // Record EVERY change in the Generation - that way if we were out-of-sync with our Peer, we should still be out-of-sync
            // by Generation - which is easier to resolve than being out by data value...
            vesselAdjustmentData.Generation = NextGeneration( vesselAdjustmentData.Generation );
            changed = true;
        }
    }
    if ( changed )
    {
        SaveAsGeneration( vesselAdjustmentData, vesselAdjustmentData.Generation );
    }
}


void CCUControlAdjustmentsOwner::Init()
{
    // This instantiates the Singleton instance of the CCUControlAdjustmentsOwner!
    static CCUControlAdjustmentsOwner instance;
    // and all its data
    static AdjustmentsOwnerData vesselAdjustmentOwnerData( vesselAdjustmentData );
    static AdjustmentsOwnerData propulsionLineAdjustmentOwnerData( propulsionLineAdjustmentData );

    AdjustmentsOwner::DataVector dataVector( vesselAdjustmentOwnerData );
    dataVector.Add( propulsionLineAdjustmentOwnerData );
    AdjustmentsOwner::Init( dataVector );
}

void CCUControlAdjustmentsOwner::Load()
{
    propulsionLineAdjustmentData.SetLocation( Context::PropulsionLineLocation() );

    AdjustmentsOwner::Load();

    if ( _status == ErrorInvalid )
    {
        // Invalid file! This should actually never happen, but probably means the CRC is bad.
        // Restore it to it's default values...
        VesselAdjustmentsRecord vesselDefault;
        vesselAdjustmentData = vesselDefault;
        UpdateCRC( vesselAdjustmentData );
        SaveFile( &vesselAdjustmentData );
        PropulsionLineAdjustmentsRecord propulsionLineDefault;
        propulsionLineAdjustmentData = propulsionLineDefault;
        propulsionLineAdjustmentData.SetLocation( Context::PropulsionLineLocation() );
        UpdateCRC( propulsionLineAdjustmentData );
        SaveFile( &propulsionLineAdjustmentData );
        _status = ErrorDefaulted;
    }

    areaIlluminationLevels[0].Set( vesselAdjustmentData.IlluminationLevelArea0.Value );
    areaIlluminationLevels[1].Set( vesselAdjustmentData.IlluminationLevelArea1.Value );
    areaIlluminationLevels[2].Set( vesselAdjustmentData.IlluminationLevelArea2.Value );
    areaIlluminationLevels[3].Set( vesselAdjustmentData.IlluminationLevelArea3.Value );
    areaIlluminationLevels[4].Set( vesselAdjustmentData.IlluminationLevelArea4.Value );
    areaIlluminationLevels[5].Set( vesselAdjustmentData.IlluminationLevelArea5.Value );
    nightVisionMode.Set( vesselAdjustmentData.NightVisionMode.Value );
    areaNightVisionIlluminationLevels[0].Set( vesselAdjustmentData.NightVisionIlluminationLevelArea0.Value );
    areaNightVisionIlluminationLevels[1].Set( vesselAdjustmentData.NightVisionIlluminationLevelArea1.Value );
    areaNightVisionIlluminationLevels[2].Set( vesselAdjustmentData.NightVisionIlluminationLevelArea2.Value );
    areaNightVisionIlluminationLevels[3].Set( vesselAdjustmentData.NightVisionIlluminationLevelArea3.Value );
    areaNightVisionIlluminationLevels[4].Set( vesselAdjustmentData.NightVisionIlluminationLevelArea4.Value );
    areaNightVisionIlluminationLevels[5].Set( vesselAdjustmentData.NightVisionIlluminationLevelArea5.Value );
    gain.Set( vesselAdjustmentData.ThreeAxisGain.Value );
    vesselIdleThrottle.Set( vesselAdjustmentData.VesselIdleThrottle.Value );
    vesselZeroSpeed.Set( vesselAdjustmentData.VesselZeroSpeed.Value );
    vesselDeadAhead.Set( vesselAdjustmentData.VesselDeadAhead.Value );
    engineSync.Set( vesselAdjustmentData.EngineSync.Value );

    propulsionLineMinimumThrottle.Set( propulsionLineAdjustmentData.MinimumThrottleOutput.Value );
    propulsionLineMaximumThrottle.Set( propulsionLineAdjustmentData.MaximumThrottleOutput.Value );
    propulsionLineSteeringOpenLoopCurrent.Set( propulsionLineAdjustmentData.SteeringOpenLoopCurrent.Value );
    propulsionLineSteeringOpenLoopPulseTime.Set( propulsionLineAdjustmentData.SteeringOpenLoopPulseTime.Value );
    propulsionLineReverseOpenLoopCurrent.Set( propulsionLineAdjustmentData.ReverseOpenLoopCurrent.Value );
    propulsionLineReverseOpenLoopPulseTime.Set( propulsionLineAdjustmentData.ReverseOpenLoopPulseTime.Value );
    propulsionLineForceOpenLoopBackup.Set( propulsionLineAdjustmentData.ForceOpenLoopBackup.Value );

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
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::VesselAdjustments:
            return ( LeadershipManager::State() == LeadershipState::Active );
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsPortOuter:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsStarboardOuter:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsPortInner:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsStarboardInner:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentre:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentrePort:
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::PropulsionLineAdjustmentsCentreStarboard:
            return ( ( LeadershipManager::State() == LeadershipState::Active ) ||
                     ( LeadershipManager::State() == LeadershipState::Standby ) );
        default:
            return false;
    }
}


bool CCUControlAdjustmentsOwner::SyncItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, uint8_t value )
{
    // Call the base 'SyncItem()' to do most of the work for us...
    bool changed = Adjustments::SyncItem( recordID, itemID, value );

    // If something changed, update our Steppable...
    if ( changed )
    {
        switch ( itemID )
        {
        case AdjustmentItemID::IlluminationLevelArea0:
        case AdjustmentItemID::IlluminationLevelArea1:
        case AdjustmentItemID::IlluminationLevelArea2:
        case AdjustmentItemID::IlluminationLevelArea3:
        case AdjustmentItemID::IlluminationLevelArea4:
        case AdjustmentItemID::IlluminationLevelArea5:
            // These are in a contiguous array - and the AdjustmentItemID's are contiguous too...
            areaIlluminationLevels[(uint_fast8_t)itemID - (uint_fast8_t)AdjustmentItemID::IlluminationLevelArea0].Set( value );
            break;

        case AdjustmentItemID::NightVisionMode:
            nightVisionMode.Set( value );
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea0:
        case AdjustmentItemID::NightVisionIlluminationLevelArea1:
        case AdjustmentItemID::NightVisionIlluminationLevelArea2:
        case AdjustmentItemID::NightVisionIlluminationLevelArea3:
        case AdjustmentItemID::NightVisionIlluminationLevelArea4:
        case AdjustmentItemID::NightVisionIlluminationLevelArea5:
            // These are in a contiguous array - and the AdjustmentItemID's are contiguous too...
            areaNightVisionIlluminationLevels[(uint_fast8_t)itemID - (uint_fast8_t)AdjustmentItemID::NightVisionIlluminationLevelArea0].Set( value );
            break;

        case AdjustmentItemID::ThreeAxisGain:
            gain.Set( value );
            break;

        case AdjustmentItemID::VesselIdleThrottle:
            vesselIdleThrottle.Set( value );
            break;

        case AdjustmentItemID::VesselZeroSpeed:
            vesselZeroSpeed.Set( value );
            break;

        case AdjustmentItemID::VesselDeadAhead:
            vesselDeadAhead.Set( value );
            break;

        case AdjustmentItemID::EngineSync:
            engineSync.Set( value );
            break;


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

        default:
            break;
        }
    }
    return changed;
}


bool CCUControlAdjustmentsOwner::IncDecItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, IncDec change )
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
        case AdjustmentItemID::IlluminationLevelArea0:
            changed = DoIncDec( change, vesselAdjustmentData.IlluminationLevelArea0, areaIlluminationLevels[0] );
            value = areaIlluminationLevels[0].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea1:
            changed = DoIncDec( change, vesselAdjustmentData.IlluminationLevelArea1, areaIlluminationLevels[1] );
            value = areaIlluminationLevels[1].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea2:
            changed = DoIncDec( change, vesselAdjustmentData.IlluminationLevelArea2, areaIlluminationLevels[2] );
            value = areaIlluminationLevels[2].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea3:
            changed = DoIncDec( change, vesselAdjustmentData.IlluminationLevelArea3, areaIlluminationLevels[3] );
            value = areaIlluminationLevels[3].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea4:
            changed = DoIncDec( change, vesselAdjustmentData.IlluminationLevelArea4, areaIlluminationLevels[4] );
            value = areaIlluminationLevels[4].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea5:
            changed = DoIncDec( change, vesselAdjustmentData.IlluminationLevelArea5, areaIlluminationLevels[5] );
            value = areaIlluminationLevels[5].Value();
            break;

        case AdjustmentItemID::NightVisionMode:
            changed = DoIncDec( change, vesselAdjustmentData.NightVisionMode, nightVisionMode );
            value = nightVisionMode.Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea0:
            changed = DoIncDec( change, vesselAdjustmentData.NightVisionIlluminationLevelArea0, areaNightVisionIlluminationLevels[0] );
            value = areaNightVisionIlluminationLevels[0].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea1:
            changed = DoIncDec( change, vesselAdjustmentData.NightVisionIlluminationLevelArea1, areaNightVisionIlluminationLevels[1] );
            value = areaNightVisionIlluminationLevels[1].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea2:
            changed = DoIncDec( change, vesselAdjustmentData.NightVisionIlluminationLevelArea2, areaNightVisionIlluminationLevels[2] );
            value = areaNightVisionIlluminationLevels[2].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea3:
            changed = DoIncDec( change, vesselAdjustmentData.NightVisionIlluminationLevelArea3, areaNightVisionIlluminationLevels[3] );
            value = areaNightVisionIlluminationLevels[3].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea4:
            changed = DoIncDec( change, vesselAdjustmentData.NightVisionIlluminationLevelArea4, areaNightVisionIlluminationLevels[4] );
            value = areaNightVisionIlluminationLevels[4].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea5:
            changed = DoIncDec( change, vesselAdjustmentData.NightVisionIlluminationLevelArea5, areaNightVisionIlluminationLevels[5] );
            value = areaNightVisionIlluminationLevels[5].Value();
            break;

        case AdjustmentItemID::ThreeAxisGain:
            changed = DoIncDec( change, vesselAdjustmentData.ThreeAxisGain, gain );
            value = gain;
            break;

        case AdjustmentItemID::VesselIdleThrottle:
            changed = DoIncDec( change, vesselAdjustmentData.VesselIdleThrottle, vesselIdleThrottle );
            value = vesselIdleThrottle;
            break;

        case AdjustmentItemID::VesselZeroSpeed:
            changed = DoIncDec( change, vesselAdjustmentData.VesselZeroSpeed, vesselZeroSpeed );
            value = (uint8_t)( (int8_t)vesselZeroSpeed );
            break;

        case AdjustmentItemID::VesselDeadAhead:
            changed = DoIncDec( change, vesselAdjustmentData.VesselDeadAhead, vesselDeadAhead );
            value = (uint8_t)( (int8_t)vesselDeadAhead );
            break;

        case AdjustmentItemID::EngineSync:
            changed = DoIncDec( change, vesselAdjustmentData.EngineSync, engineSync );
            value = engineSync;
            break;


        case AdjustmentItemID::MinimumThrottleOutput:
            changed = DoIncDec( change, propulsionLineAdjustmentData.MinimumThrottleOutput, propulsionLineMinimumThrottle );
            value = propulsionLineMinimumThrottle;
            break;

        case AdjustmentItemID::MaximumThrottleOutput:
            changed = DoIncDec( change, propulsionLineAdjustmentData.MaximumThrottleOutput, propulsionLineMaximumThrottle );
            value = propulsionLineMaximumThrottle;
            break;

        case AdjustmentItemID::SteeringOpenLoopCurrent:
            changed = DoIncDec( change, propulsionLineAdjustmentData.SteeringOpenLoopCurrent, propulsionLineSteeringOpenLoopCurrent );
            value = propulsionLineSteeringOpenLoopCurrent;
            break;

        case AdjustmentItemID::SteeringOpenLoopPulseTime:
            changed = DoIncDec( change, propulsionLineAdjustmentData.SteeringOpenLoopPulseTime, propulsionLineSteeringOpenLoopPulseTime );
            value = propulsionLineSteeringOpenLoopPulseTime;
            break;

        case AdjustmentItemID::ReverseOpenLoopCurrent:
            changed = DoIncDec( change, propulsionLineAdjustmentData.ReverseOpenLoopCurrent, propulsionLineReverseOpenLoopCurrent );
            value = propulsionLineReverseOpenLoopCurrent;
            break;

        case AdjustmentItemID::ReverseOpenLoopPulseTime:
            changed = DoIncDec( change, propulsionLineAdjustmentData.ReverseOpenLoopPulseTime, propulsionLineReverseOpenLoopPulseTime );
            value = propulsionLineReverseOpenLoopPulseTime;
            break;

        case AdjustmentItemID::ForceOpenLoopBackup:
            changed = DoIncDec( change, propulsionLineAdjustmentData.ForceOpenLoopBackup, propulsionLineForceOpenLoopBackup );
            value = propulsionLineForceOpenLoopBackup.Value();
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


ErrorNo VesselControlAdjustments::Status()
{
    return CCUControlAdjustmentsOwner::Status();
}

}
// namespace AVX3
