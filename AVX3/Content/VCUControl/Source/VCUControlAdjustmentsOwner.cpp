/// Manages the Adjustments Ownership for the other classes in this Node.
///

// Includes
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"

#include "VCUControlAdjustmentsOwner.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "HamRTime/Patterns/Steppable.h"
#include "HJDataUtilities/Convert.h"

#include "VesselControlParameters.h"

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
    AVX3::VesselAdjustmentsRecord adjustmentData;

    EnumSteppable<IlluminationStep, uint8_t, HamJet::Types::IsValid> areaIlluminationLevels[SystemConstraints::MaximumAreas];
    EnumSteppable<Discrete, uint8_t, &HamJet::Types::IsValid> nightVisionMode;
    EnumSteppable<IlluminationStep, uint8_t, HamJet::Types::IsValid> areaNightVisionIlluminationLevels[SystemConstraints::MaximumAreas];
    Steppable<PercentageShort, 4> gain;
    Steppable<PercentageShort, 10> vesselIdleThrottle;
    Steppable<PercentageShortBipolar, 10> vesselZeroSpeed;
    Steppable<PercentageShortBipolar, 10> vesselDeadAhead;
    Steppable<PercentageShort, 10> engineSync;
}
// Anonymous namespace


namespace AVX3
{
// Class Implementation

// Accessor methods for Adjustments - All values are guaranteed to be 'In Range'
// Even tho' these are short (maybe one-line) functions, we still put them in the .cpp file
// so that they can be mocked by Unit Tests (and we mock them mercilessly!)

IlluminationStep VesselControlAdjustments::AreaIlluminationLevel( uint_fast8_t areaIndex )
{
    _DEBUG_ASSERT_INFO_( areaIndex < SystemConstraints::MaximumAreas, "Illegal areaIndex in VCUControlAdjustmentsOwner::AreaIlluminationLevel()" );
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
    return VCUControlAdjustmentsOwner::IncDecThreeAxisGain( change );
}

bool VCUControlAdjustmentsOwner::IncDecThreeAxisGain( IncDec change )
{
    return Highlander::Instance().IncDecItem( AdjustmentsRecordID::VesselAdjustments,
                                              AdjustmentItemID::ThreeAxisGain, change );
}


bool VesselControlAdjustments::IncDecAreaIllumination( uint_fast8_t areaIndex, IncDec change )
{
    return VCUControlAdjustmentsOwner::IncDecAreaIllumination( areaIndex, change );
}

bool VCUControlAdjustmentsOwner::IncDecAreaIllumination( uint_fast8_t areaIndex, IncDec change )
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


void VCUControlAdjustmentsOwner::CheckAdjustments()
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
                auto* precordItem = (&adjustmentData.IlluminationLevelArea0) + i;
                precordItem->Value = areaIlluminationLevels[i].Value();
                // Record EVERY change in the Generation - that way if we were out-of-sync with our Peer, we should still be out-of-sync
                // by Generation - which is easier to resolve than being out by data value...
                adjustmentData.Generation = NextGeneration( adjustmentData.Generation );
                changed = true;
            }
            // Check all the 'NVIS' Dimming Levels...
            if ( areaNightVisionIlluminationLevels[i] == IlluminationStep::Off )
            {
                areaNightVisionIlluminationLevels[i].Set( (uint8_t)IlluminationStep::Minimum );
                auto* precordItem = (&adjustmentData.NightVisionIlluminationLevelArea0) + i;
                precordItem->Value = areaNightVisionIlluminationLevels[i].Value();
                // Record EVERY change in the Generation - that way if we were out-of-sync with our Peer, we should still be out-of-sync
                // by Generation - which is easier to resolve than being out by data value...
                adjustmentData.Generation = NextGeneration( adjustmentData.Generation );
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
        if ( allowed && (nightVisionMode == Discrete::NotFitted) )
        {
            nightVisionMode.Set( Discrete::Off );
        }
        else if ( !allowed && (nightVisionMode != Discrete::NotFitted) )
        {
            nightVisionMode.Set( Discrete::NotFitted );
        }
        else
        {
            // Nothing to do!
        }
        if ( adjustmentData.NightVisionMode.Value != nightVisionMode.Value() )
        {
            adjustmentData.NightVisionMode.Value = nightVisionMode.Value();
            // Record EVERY change in the Generation - that way if we were out-of-sync with our Peer, we should still be out-of-sync
            // by Generation - which is easier to resolve than being out by data value...
            adjustmentData.Generation = NextGeneration( adjustmentData.Generation );
            changed = true;
        }
    }
    if ( changed )
    {
        SaveAsGeneration( adjustmentData, adjustmentData.Generation );
    }
}


void VCUControlAdjustmentsOwner::Init()
{
    // This instantiates the Singleton instance of the VCUControlAdjustmentsOwner!
    static VCUControlAdjustmentsOwner instance;
    // and all its data
    static AdjustmentsOwnerData adjustmentOwnerData( adjustmentData );
    AdjustmentsOwner::Init( AdjustmentsOwner::DataVector( adjustmentOwnerData ) );
}


void VCUControlAdjustmentsOwner::Load()
{
    AdjustmentsOwner::Load();

    if ( _status == ErrorInvalid )
    {
        // Invalid file! This should actually never happen, but probably means the CRC is bad.
        // Restore it to it's default values...
        VesselAdjustmentsRecord defaultRecord;
        adjustmentData = defaultRecord;
        UpdateCRC( adjustmentData );
        SaveFile( &adjustmentData );
        _status = ErrorDefaulted;
    }

    areaIlluminationLevels[0].Set( adjustmentData.IlluminationLevelArea0.Value );
    areaIlluminationLevels[1].Set( adjustmentData.IlluminationLevelArea1.Value );
    areaIlluminationLevels[2].Set( adjustmentData.IlluminationLevelArea2.Value );
    areaIlluminationLevels[3].Set( adjustmentData.IlluminationLevelArea3.Value );
    areaIlluminationLevels[4].Set( adjustmentData.IlluminationLevelArea4.Value );
    areaIlluminationLevels[5].Set( adjustmentData.IlluminationLevelArea5.Value );
    // NOTE: This code will only ever be required ONCE - when upgrading a Vessel to this version for the first time EVER!
    // At that point, the Adjustments will have the OLD default value of 'PercentageShort::Maximum', which is not a valid
    // IlluminationStep, so we will have just left ALL Illumination Levels at the construction default of '0' (OFF).
    // After this is run once and all Levels have been re-defaulted to IlluminationStep::Maximum, this code will never be
    // required again as the values will never go invalid...
    {
        bool changed = false;
        for ( auto& areaIlluminationLevel : areaIlluminationLevels )
        {
            if ( !HamJet::Types::IsValid( areaIlluminationLevel.Value() ) )
            {
                areaIlluminationLevel.Set( VesselAdjustmentsRecord::DefaultIlluminationLevel );
                changed = true;
            }
        }
        if ( changed )
        {
            adjustmentData.Generation = NextGeneration( adjustmentData.Generation );
            UpdateCRC( adjustmentData );
            SaveFile( &adjustmentData );
        }
    }
    // End of single-use only block
    nightVisionMode.Set( adjustmentData.NightVisionMode.Value );
    areaNightVisionIlluminationLevels[0].Set( adjustmentData.NightVisionIlluminationLevelArea0.Value );
    areaNightVisionIlluminationLevels[1].Set( adjustmentData.NightVisionIlluminationLevelArea1.Value );
    areaNightVisionIlluminationLevels[2].Set( adjustmentData.NightVisionIlluminationLevelArea2.Value );
    areaNightVisionIlluminationLevels[3].Set( adjustmentData.NightVisionIlluminationLevelArea3.Value );
    areaNightVisionIlluminationLevels[4].Set( adjustmentData.NightVisionIlluminationLevelArea4.Value );
    areaNightVisionIlluminationLevels[5].Set( adjustmentData.NightVisionIlluminationLevelArea5.Value );
    gain.Set( adjustmentData.ThreeAxisGain.Value );
    vesselIdleThrottle.Set( adjustmentData.VesselIdleThrottle.Value );
    vesselZeroSpeed.Set( adjustmentData.VesselZeroSpeed.Value );
    vesselDeadAhead.Set( adjustmentData.VesselDeadAhead.Value );
    engineSync.Set( adjustmentData.EngineSync.Value );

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
        // Master for Vessel Adjustments only
        case HamJet::Types::AVX3Types::AdjustmentsRecordID::VesselAdjustments:
            return ( LeadershipManager::State() == LeadershipState::Active );
        default:
            return false;
    }
}


bool VCUControlAdjustmentsOwner::SyncItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, uint8_t value )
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

        default:
            break;
        }
    }
    return changed;
}


bool VCUControlAdjustmentsOwner::IncDecItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, IncDec change )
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
            changed = DoIncDec( change, adjustmentData.IlluminationLevelArea0, areaIlluminationLevels[0] );
            value = areaIlluminationLevels[0].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea1:
            changed = DoIncDec( change, adjustmentData.IlluminationLevelArea1, areaIlluminationLevels[1] );
            value = areaIlluminationLevels[1].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea2:
            changed = DoIncDec( change, adjustmentData.IlluminationLevelArea2, areaIlluminationLevels[2] );
            value = areaIlluminationLevels[2].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea3:
            changed = DoIncDec( change, adjustmentData.IlluminationLevelArea3, areaIlluminationLevels[3] );
            value = areaIlluminationLevels[3].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea4:
            changed = DoIncDec( change, adjustmentData.IlluminationLevelArea4, areaIlluminationLevels[4] );
            value = areaIlluminationLevels[4].Value();
            break;

        case AdjustmentItemID::IlluminationLevelArea5:
            changed = DoIncDec( change, adjustmentData.IlluminationLevelArea5, areaIlluminationLevels[5] );
            value = areaIlluminationLevels[5].Value();
            break;

        case AdjustmentItemID::NightVisionMode:
            changed = DoIncDec( change, adjustmentData.NightVisionMode, nightVisionMode );
            value = nightVisionMode.Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea0:
            changed = DoIncDec( change, adjustmentData.NightVisionIlluminationLevelArea0, areaNightVisionIlluminationLevels[0] );
            value = areaNightVisionIlluminationLevels[0].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea1:
            changed = DoIncDec( change, adjustmentData.NightVisionIlluminationLevelArea1, areaNightVisionIlluminationLevels[1] );
            value = areaNightVisionIlluminationLevels[1].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea2:
            changed = DoIncDec( change, adjustmentData.NightVisionIlluminationLevelArea2, areaNightVisionIlluminationLevels[2] );
            value = areaNightVisionIlluminationLevels[2].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea3:
            changed = DoIncDec( change, adjustmentData.NightVisionIlluminationLevelArea3, areaNightVisionIlluminationLevels[3] );
            value = areaNightVisionIlluminationLevels[3].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea4:
            changed = DoIncDec( change, adjustmentData.NightVisionIlluminationLevelArea4, areaNightVisionIlluminationLevels[4] );
            value = areaNightVisionIlluminationLevels[4].Value();
            break;

        case AdjustmentItemID::NightVisionIlluminationLevelArea5:
            changed = DoIncDec( change, adjustmentData.NightVisionIlluminationLevelArea5, areaNightVisionIlluminationLevels[5] );
            value = areaNightVisionIlluminationLevels[5].Value();
            break;

        case AdjustmentItemID::ThreeAxisGain:
            changed = DoIncDec( change, adjustmentData.ThreeAxisGain, gain );
            value = gain;
            break;

        case AdjustmentItemID::VesselIdleThrottle:
            changed = DoIncDec( change, adjustmentData.VesselIdleThrottle, vesselIdleThrottle );
            value = vesselIdleThrottle;
            break;

        case AdjustmentItemID::VesselZeroSpeed:
            changed = DoIncDec( change, adjustmentData.VesselZeroSpeed, vesselZeroSpeed );
            value = (uint8_t)((int8_t)vesselZeroSpeed);
            break;

        case AdjustmentItemID::VesselDeadAhead:
            changed = DoIncDec( change, adjustmentData.VesselDeadAhead, vesselDeadAhead );
            value = (uint8_t)((int8_t)vesselDeadAhead);
            break;

        case AdjustmentItemID::EngineSync:
            changed = DoIncDec( change, adjustmentData.EngineSync, engineSync );
            value = engineSync;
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
    return VCUControlAdjustmentsOwner::Status();
}

}
// namespace AVX3
