/// Manages the Adjustments Backup for the other classes in this Node.
///
/// @file   LCULocalControlAdjustmentsBackup.cpp
/// @date   20/06/2019
///

// Includes
#include "HamRTime/Macros.h"
#include "AVX3SystemModel/SystemConstraints.h"

#include "OperatingConditionManager.h"
#include "LeadershipManager.h"

#include "LCULocalControlAdjustmentsBackup.h"
#include "Context.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::DataAccess;

using HamJet::Models::SystemModels::AVX3::SystemConstraints;

namespace AVX3
{

    // Local Data
    PropulsionLineAdjustmentsRecord LCULocalControlAdjustmentsBackup::_propulsionLineAdjustments;

    AdjustmentsRecordHeader* const LCULocalControlAdjustmentsBackup::_precords[] =
    {
        &_propulsionLineAdjustments
    };


    // Class Implementation

    void LCULocalControlAdjustmentsBackup::Init()
    {
        // This instantiates the Singleton instance of the LCULocalControlAdjustmentsBackup!
        static LCULocalControlAdjustmentsBackup instance;

        AdjustmentsBackup::Init( &_precords[0], NUM_ELEMS( _precords ) );
    }

    void LCULocalControlAdjustmentsBackup::Load()
    {
        _propulsionLineAdjustments.SetLocation( Context::PropulsionLineLocation() );

        AdjustmentsBackup::Load();

        if ( _status == ErrorInvalid )
        {
            // Invalid file! This should actually never happen, but probably means the CRC is bad.
            // Restore any bad ones to their default values...
            if ( _propulsionLineAdjustments.Generation == AdjustmentsRecordHeader::DefaultGeneration )
            {
                PropulsionLineAdjustmentsRecord defaultRecord;
                _propulsionLineAdjustments = defaultRecord;
                _propulsionLineAdjustments.SetLocation( Context::PropulsionLineLocation() );
                UpdateCRC( _propulsionLineAdjustments );
                SaveFile( &_propulsionLineAdjustments );
            }
        }
        _status = ErrorOK;

        // Notify that we are 'Initialised'
        // Any changes to any Adjustments after this will be notified with an 'AdjustmentItemUpdated' Trigger
        AdjustmentsInitialised();
    }

    PercentageShortBipolar LCULocalControlAdjustmentsBackup::PropulsionLineThrottleOutputMinimum()
    {
        PercentageShortBipolar result( _propulsionLineAdjustments.MinimumThrottleOutput.Value );
        return result;
    }

    PercentageShortBipolar LCULocalControlAdjustmentsBackup::PropulsionLineThrottleOutputMaximum()
    {
        PercentageShortBipolar result( _propulsionLineAdjustments.MaximumThrottleOutput.Value );
        return result;
    }

    PercentageShortBipolar LCULocalControlAdjustmentsBackup::SteeringOpenLoopCurrent()
    {
        PercentageShortBipolar result( _propulsionLineAdjustments.SteeringOpenLoopCurrent.Value );
        return result;
    }

    PercentageShortBipolar LCULocalControlAdjustmentsBackup::SteeringOpenLoopPulseTime()
    {
        PercentageShortBipolar result( _propulsionLineAdjustments.SteeringOpenLoopPulseTime.Value );
        return result;
    }

    PercentageShortBipolar LCULocalControlAdjustmentsBackup::ReverseOpenLoopCurrent()
    {
        PercentageShortBipolar result( _propulsionLineAdjustments.ReverseOpenLoopCurrent.Value );
        return result;
    }

    PercentageShortBipolar LCULocalControlAdjustmentsBackup::ReverseOpenLoopPulseTime()
    {
        PercentageShortBipolar result( _propulsionLineAdjustments.ReverseOpenLoopPulseTime.Value );
        return result;
    }

    Discrete LCULocalControlAdjustmentsBackup::ForceOpenLoopBackup()
    {
        Discrete result( static_cast<Discrete>( _propulsionLineAdjustments.ForceOpenLoopBackup.Value ) );
        return result;
    }

}
