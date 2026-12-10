/// Manages the Adjustments Backup for the other classes in this Node.
///

// Includes
#include "HamRTime/Macros.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"

#include "SDUDisplayAdjustmentsBackup.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::DataAccess;

using HamJet::Models::SystemModels::AVX3::SystemConstraints;

namespace AVX3
{

// Local Data
VesselAdjustmentsRecord SDUDisplayAdjustmentsBackup::_vesselAdjustments;
PropulsionLineAdjustmentsRecord SDUDisplayAdjustmentsBackup::_propulsionLineAdjustments[] =
{
    PropulsionLineAdjustmentsRecord( PropulsionLineLocation::PortOuter ),
    PropulsionLineAdjustmentsRecord( PropulsionLineLocation::StarboardOuter ),
    PropulsionLineAdjustmentsRecord( PropulsionLineLocation::PortInner ),
    PropulsionLineAdjustmentsRecord( PropulsionLineLocation::StarboardInner ),
    PropulsionLineAdjustmentsRecord( PropulsionLineLocation::Centre ),
    PropulsionLineAdjustmentsRecord( PropulsionLineLocation::CentrePort ),
    PropulsionLineAdjustmentsRecord( PropulsionLineLocation::CentreStarboard ),
};


AdjustmentsRecordHeader* const SDUDisplayAdjustmentsBackup::_precords[] =
{
    &_vesselAdjustments,
    &_propulsionLineAdjustments[0],
    &_propulsionLineAdjustments[1],
    &_propulsionLineAdjustments[2],
    &_propulsionLineAdjustments[3],
    &_propulsionLineAdjustments[4],
    &_propulsionLineAdjustments[5],
    &_propulsionLineAdjustments[6],
};


// Class Implementation

void SDUDisplayAdjustmentsBackup::Init()
{
    // This instantiates the Singleton instance of the SDUDisplayAdjustmentsBackup!
    static SDUDisplayAdjustmentsBackup instance;

    AdjustmentsBackup::Init( &_precords[0], NUM_ELEMS( _precords ) );
}

void SDUDisplayAdjustmentsBackup::Load()
{
    AdjustmentsBackup::Load();

    if ( _status == ErrorInvalid )
    {
        // Invalid file! This should actually never happen, but probably means the CRC is bad.
        // Restore any bad ones to their default values...
        if ( _vesselAdjustments.Generation == AdjustmentsRecordHeader::DefaultGeneration )
        {
            VesselAdjustmentsRecord defaultRecord;
            _vesselAdjustments = defaultRecord;
            UpdateCRC( _vesselAdjustments );
            SaveFile( &_vesselAdjustments );
        }
        for ( uint_fast8_t i = 0; i < NUM_ELEMS( _propulsionLineAdjustments ); i++ )
        {
            if ( _propulsionLineAdjustments[i].Generation == AdjustmentsRecordHeader::DefaultGeneration )
            {
                PropulsionLineAdjustmentsRecord defaultRecord( static_cast<PropulsionLineLocation>( i ) );
                _propulsionLineAdjustments[i] = defaultRecord;
                UpdateCRC( _propulsionLineAdjustments[i] );
                SaveFile( &_propulsionLineAdjustments[i] );
            }
        }
    }
    _status = ErrorOK;

    // Notify that we are 'Initialised'
    // Any changes to any Adjustments after this will be notified with an 'AdjustmentItemUpdated' Trigger
    AdjustmentsInitialised();
}


Discrete SDUDisplayAdjustmentsBackup::NightVisionMode()
{
    Discrete result( static_cast<Discrete>( _vesselAdjustments.NightVisionMode.Value ) );
    return result;
}

PercentageShort SDUDisplayAdjustmentsBackup::Gain()
{
    PercentageShort result( _vesselAdjustments.ThreeAxisGain.Value );
    return result;
}

PercentageShort SDUDisplayAdjustmentsBackup::VesselIdleThrottle()
{
    PercentageShort result( _vesselAdjustments.VesselIdleThrottle.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::VesselZeroSpeed()
{
    PercentageShortBipolar result( _vesselAdjustments.VesselZeroSpeed.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::VesselDeadAhead()
{
    PercentageShortBipolar result( _vesselAdjustments.VesselDeadAhead.Value );
    return result;
}

PercentageShort SDUDisplayAdjustmentsBackup::EngineSync()
{
    PercentageShort result( _vesselAdjustments.EngineSync.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::MinimumThrottleOutput( PropulsionLineLocation location )
{
    if ( !HamJet::Types::IsValid( location ) )
    {
        return PercentageShortBipolar::Error;
    }

    PercentageShortBipolar result( _propulsionLineAdjustments[(uint8_t)location].MinimumThrottleOutput.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::MaximumThrottleOutput( PropulsionLineLocation location )
{
    if ( !HamJet::Types::IsValid( location ) )
    {
        return PercentageShortBipolar::Error;
    }

    PercentageShortBipolar result( _propulsionLineAdjustments[(uint8_t)location].MaximumThrottleOutput.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::SteeringOpenLoopCurrent( PropulsionLineLocation location )
{
    if ( !HamJet::Types::IsValid( location ) )
    {
        return PercentageShortBipolar::Error;
    }

    PercentageShortBipolar result( _propulsionLineAdjustments[(uint8_t)location].SteeringOpenLoopCurrent.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::SteeringOpenLoopPulseTime( PropulsionLineLocation location )
{
    if ( !HamJet::Types::IsValid( location ) )
    {
        return PercentageShortBipolar::Error;
    }

    PercentageShortBipolar result( _propulsionLineAdjustments[(uint8_t)location].SteeringOpenLoopPulseTime.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::ReverseOpenLoopCurrent( PropulsionLineLocation location )
{
    if ( !HamJet::Types::IsValid( location ) )
    {
        return PercentageShortBipolar::Error;
    }

    PercentageShortBipolar result( _propulsionLineAdjustments[(uint8_t)location].ReverseOpenLoopCurrent.Value );
    return result;
}

PercentageShortBipolar SDUDisplayAdjustmentsBackup::ReverseOpenLoopPulseTime( PropulsionLineLocation location )
{
    if ( !HamJet::Types::IsValid( location ) )
    {
        return PercentageShortBipolar::Error;
    }

    PercentageShortBipolar result( _propulsionLineAdjustments[(uint8_t)location].ReverseOpenLoopPulseTime.Value );
    return result;
}

Discrete SDUDisplayAdjustmentsBackup::ForceOpenLoop( HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    if ( !HamJet::Types::IsValid( location ) )
    {
        return Discrete::Error;
    }

    Discrete result( static_cast<Discrete>( _propulsionLineAdjustments[(uint8_t)location].ForceOpenLoopBackup.Value ) );
    return result;
}

}
// namespace AVX3
