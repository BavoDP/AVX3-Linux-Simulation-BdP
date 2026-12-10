/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "SDUConsoleParameters.h"
#include "SDUConsole.h"

using namespace AVX3;
using namespace HamJet::Types;

DataItem<bool> SDUConsoleParameters::_sounderIsDisabled( false );
DataItem<bool> SDUConsoleParameters::_disableVesselPositionDataLogging( false );
DataItem<bool> SDUConsoleParameters::_sduBackupIsFitted( false );
DataItem<HJTypes::VesselPropulsionType> SDUConsoleParameters::_propulsionType( HJTypes::VesselPropulsionType::InternalCombustion );
DataItem<bool> SDUConsoleParameters::_hybridBoostModeIsFitted( false );
DataItem<bool> SDUConsoleParameters::_hybridGenerationModeIsFitted( false );
DataItem<bool> SDUConsoleParameters::_hybridAutomaticModeIsFitted( false );


void SDUConsoleParameters::Init()
{
    if ( SDUConsole::NodeRecordExists() )
    {
        _sounderIsDisabled.Set( SDUConsole::Parameters().Sounder.Disabled );
        _disableVesselPositionDataLogging.Set( SDUConsole::Parameters().Logging.DisableVesselPositionData );

        _propulsionType.Set( SDUConsole::Configuration().Vessel.PropulsionType );
        _hybridBoostModeIsFitted.Set( SDUConsole::Configuration().Vessel.HybridBoostModeIsFitted );
        _hybridGenerationModeIsFitted.Set( SDUConsole::Configuration().Vessel.HybridGenerationModeIsFitted );
        _hybridAutomaticModeIsFitted.Set( SDUConsole::Configuration().Vessel.HybridAutomaticModeIsFitted );

        _sduBackupIsFitted.Set( SDUConsole::Configuration().Vessel.SDUBackupIsFitted );
    }
    else
    {
        _sounderIsDisabled.ResetToDefault();
        _disableVesselPositionDataLogging.ResetToDefault();
        _propulsionType.ResetToDefault();

        _hybridBoostModeIsFitted.ResetToDefault();
        _hybridGenerationModeIsFitted.ResetToDefault();
        _hybridAutomaticModeIsFitted.ResetToDefault();

        _sduBackupIsFitted.ResetToDefault();
    }
    NewParametersLoaded();
}

bool SDUConsoleParameters::SounderIsDisabled()
{
    return _sounderIsDisabled.Value();
}

bool SDUConsoleParameters::DisableVesselPositionDataLogging()
{
    return _disableVesselPositionDataLogging.Value();
}

HJTypes::VesselPropulsionType SDUConsoleParameters::PropulsionType()
{
    return _propulsionType.Value();
}

bool SDUConsoleParameters::HybridBoostModeIsFitted()
{
    return _hybridBoostModeIsFitted.Value();
}

bool SDUConsoleParameters::HybridGenerationModeIsFitted()
{
    return _hybridGenerationModeIsFitted.Value();
}

bool SDUConsoleParameters::HybridAutomaticModeIsFitted()
{
    return _hybridAutomaticModeIsFitted.Value();
}

bool SDUConsoleParameters::SDUBackupIsFitted()
{
    return _sduBackupIsFitted.Value();
}
