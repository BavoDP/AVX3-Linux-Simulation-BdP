/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "SDUDisplayParameters.h"
#include "SDUDisplay.h"
#include "SystemModelBase/PropulsionLineMap.h"

using namespace AVX3;
using namespace HamJet::Types;
using HamJet::Models::System::PropulsionLineSpecific;

DataItem<HJTypes::LanguageCode> SDUDisplayParameters::_language{ HJTypes::LanguageCode::English };
DataItem<HJTypes::FourDigitPIN> SDUDisplayParameters::_supportPIN{ HJTypes::FourDigitPIN::Maximum };
DataItem<bool> SDUDisplayParameters::_reverseFeedbackIsInverted{ false };
DataItem<bool> SDUDisplayParameters::_reverseAndThrottleAreSwapped{ false };
DataItem<bool> SDUDisplayParameters::_vesselDisplayOrientationIsInverted{ false };
DataItem<bool> SDUDisplayParameters::_adjustmentsMenuIsEnabled{ false };
DataItem<bool> SDUDisplayParameters::_isLockable{ false };
DataItem<HJTypes::VesselPropulsionType> SDUDisplayParameters::_propulsionType( HJTypes::VesselPropulsionType::InternalCombustion );
DataItem<bool> SDUDisplayParameters::_hybridGenerationModeIsFitted( false );
DataItem<bool> SDUDisplayParameters::_hybridBoostModeIsFitted( false );
DataItem<bool> SDUDisplayParameters::_hybridAutomaticModeIsFitted( false );
DataItem<bool> SDUDisplayParameters::_electricalSystemFaultClearingIsFitted( false );
DataItem<bool> SDUDisplayParameters::_electricalSystemSwitchboardStartIsFitted( false );
DataItem<bool> SDUDisplayParameters::_electricalSystemGensetStartIsFitted( false );
DataItem<bool> SDUDisplayParameters::_electricalSystemStopIsFitted( false );
DataItem<bool> SDUDisplayParameters::_gensetWarmUpIsFitted( false );
DataItem<bool> SDUDisplayParameters::_sduBackupIsFitted( false );
DataItem<bool> SDUDisplayParameters::_showRPMFeedback( false );
DataItem<bool> SDUDisplayParameters::_ffsIsFittedToAnyPropulsionLine( false );

void SDUDisplayParameters::Init()
{
    if ( SDUDisplay::NodeRecordExists() )
    {
        _language.Set( SDUDisplay::Parameters().HMI.Language );
        _supportPIN.Set( SDUDisplay::Parameters().Security.SupportPIN );
        _reverseFeedbackIsInverted.Set( SDUDisplay::Configuration().Local.ReverseIsInverted );
        if ( SDUDisplay::Parameters().OperatingPositionIsFitted )
        {
            _reverseAndThrottleAreSwapped.Set( SDUDisplay::Parameters().OperatingPosition.ReverseAndThrottleAreSwapped );
        }
        else
        {
            // Not applicable
            _reverseAndThrottleAreSwapped.ResetToDefault();
        }
        _vesselDisplayOrientationIsInverted.Set( SDUDisplay::Configuration().Local.VesselDisplayOrientationIsInverted );
        _adjustmentsMenuIsEnabled.Set( SDUDisplay::Parameters().HMI.AdjustmentsMenuIsEnabled );
        _isLockable.Set( SDUDisplay::Configuration().Vessel.IsLockable );
        _propulsionType.Set( SDUDisplay::Configuration().Vessel.PropulsionType );
        _hybridBoostModeIsFitted.Set( SDUDisplay::Configuration().Vessel.HybridBoostModeIsFitted );
        _hybridGenerationModeIsFitted.Set( SDUDisplay::Configuration().Vessel.HybridGenerationModeIsFitted );
        _hybridAutomaticModeIsFitted.Set( SDUDisplay::Configuration().Vessel.HybridAutomaticModeIsFitted );
        _electricalSystemFaultClearingIsFitted.Set( SDUDisplay::Configuration().ElectricalSystem.FaultClearingIsFitted );
        _electricalSystemSwitchboardStartIsFitted.Set( SDUDisplay::Configuration().ElectricalSystem.SwitchboardStartIsFitted );
        _electricalSystemGensetStartIsFitted.Set( SDUDisplay::Configuration().ElectricalSystem.GensetStartIsFitted );
        _electricalSystemStopIsFitted.Set( SDUDisplay::Configuration().ElectricalSystem.StopIsFitted );
        _gensetWarmUpIsFitted.Set( SDUDisplay::Configuration().ElectricalSystem.GensetWarmUpIsFitted );
        _sduBackupIsFitted.Set( SDUDisplay::Configuration().Vessel.SDUBackupIsFitted );
        _showRPMFeedback.Set( SDUDisplay::Parameters().HMI.RPMDisplayIsEnabled );

        const auto& gearboxRatioParameters = SDUDisplay::Parameters().GearboxRatios;
        const uint32_t gearboxRatioParameterCount = SDUDisplay::Parameters().GearboxRatiosCount;
        for ( uint_fast8_t i = 0; i < SDUDisplay::Binding().PropulsionLineCount; i++ )
        {
            const auto& propulsionLineData = SDUDisplay::Binding().PropulsionLine[i];
            // Note that this is the first "Propulsion-Line Aware" Parameter in the SDUDisplay which introduces some complexity,
            // as in the SDUDisplay it sort of seems to naturally fit with Binding ("The Display is bound to a vessel with N PLines, each
            // having a ratio of X" rather than "The Display is configured with Gearbox Ratios of X for N PLines").
            // However for the PCU/CCU it needs to be a parameter so has to be here too.
            // This somewhat was of indexing the parameters should be better once it gets CAPified (right?)
            if ( const auto location = propulsionLineData.PropulsionController.Location;
                 IsValid( location ) && ( i < gearboxRatioParameterCount ) )
            {
                _gearboxDriveRatio[location].Set( gearboxRatioParameters[i].DriveRatio );
                _gearboxDriveHighRatio[location].Set( gearboxRatioParameters[i].DriveHighRatio );
                _gearboxBackflushRatio[location].Set( gearboxRatioParameters[i].BackflushRatio );
            }

            _ffsIsFittedToAnyPropulsionLine.Set( _ffsIsFittedToAnyPropulsionLine.Value() ||
                                                 propulsionLineData.PropulsionController.FFSIsFitted );
        }
    }
    else
    {
        _language.ResetToDefault();
        _supportPIN.ResetToDefault();
        _reverseFeedbackIsInverted.ResetToDefault();
        _reverseAndThrottleAreSwapped.ResetToDefault();
        _vesselDisplayOrientationIsInverted.ResetToDefault();
        _adjustmentsMenuIsEnabled.ResetToDefault();
        _isLockable.ResetToDefault();
        _propulsionType.ResetToDefault();
        _hybridBoostModeIsFitted.ResetToDefault();
        _hybridGenerationModeIsFitted.ResetToDefault();
        _hybridAutomaticModeIsFitted.ResetToDefault();
        _electricalSystemFaultClearingIsFitted.ResetToDefault();
        _electricalSystemSwitchboardStartIsFitted.ResetToDefault();
        _electricalSystemGensetStartIsFitted.ResetToDefault();
        _electricalSystemStopIsFitted.ResetToDefault();
        _gensetWarmUpIsFitted.ResetToDefault();
        _sduBackupIsFitted.ResetToDefault();
        _showRPMFeedback.ResetToDefault();
        _ffsIsFittedToAnyPropulsionLine.ResetToDefault();
        _gearboxDriveRatio.ForAll( []( DataItem<HJTypes::RatioHigh>& ratio ) { ratio.ResetToDefault(); } );
        _gearboxDriveHighRatio.ForAll( []( DataItem<HJTypes::RatioHigh>& ratio ) { ratio.ResetToDefault(); } );
        _gearboxBackflushRatio.ForAll( []( DataItem<HJTypes::RatioHigh>& ratio ) { ratio.ResetToDefault(); } );
    }
    NewParametersLoaded();
}

HamJet::Types::HJTypes::LanguageCode SDUDisplayParameters::Language()
{
    return _language.Value();
}

HamJet::Types::HJTypes::FourDigitPIN SDUDisplayParameters::SupportPin()
{
    return _supportPIN.Value();
}

bool SDUDisplayParameters::ReverseIsInverted()
{
    return _reverseFeedbackIsInverted.Value();
}

bool SDUDisplayParameters::VesselDisplayOrientationIsInverted()
{
    return _vesselDisplayOrientationIsInverted.Value();
}

bool SDUDisplayParameters::ReverseAndThrottleAreSwapped()
{
    return _reverseAndThrottleAreSwapped.Value();
}

bool SDUDisplayParameters::AdjustmentsMenuIsEnabled()
{
    return _adjustmentsMenuIsEnabled.Value();
}

bool SDUDisplayParameters::IsLockable()
{
    return _isLockable.Value();
}

HJTypes::VesselPropulsionType SDUDisplayParameters::PropulsionType()
{
    return _propulsionType.Value();
}

bool SDUDisplayParameters::HybridBoostModeIsFitted()
{
    return _hybridBoostModeIsFitted.Value();
}

bool SDUDisplayParameters::HybridGenerationModeIsFitted()
{
    return _hybridGenerationModeIsFitted.Value();
}

bool SDUDisplayParameters::HybridAutomaticModeIsFitted()
{
    return _hybridAutomaticModeIsFitted.Value();
}

bool SDUDisplayParameters::ElectricalSystemFaultClearingIsFitted()
{
    return _electricalSystemFaultClearingIsFitted.Value();
}

bool SDUDisplayParameters::ElectricalSystemSwitchboardStartIsFitted()
{
    return _electricalSystemSwitchboardStartIsFitted.Value();
}
bool SDUDisplayParameters::ElectricalSystemGensetStartIsFitted()
{
    return _electricalSystemGensetStartIsFitted.Value();
}
bool SDUDisplayParameters::ElectricalSystemStopIsFitted()
{
    return _electricalSystemStopIsFitted.Value();
}

bool SDUDisplayParameters::GensetWarmUpIsFitted()
{
    return _gensetWarmUpIsFitted.Value();
}

bool SDUDisplayParameters::SDUBackupIsFitted()
{
    return _sduBackupIsFitted.Value();
}

bool SDUDisplayParameters::ShowRPMFeedback()
{
    return _showRPMFeedback.Value();
}

bool SDUDisplayParameters::FFSIsFittedToAnyPropulsionLine()
{
    return _ffsIsFittedToAnyPropulsionLine.Value();
}

HJTypes::RatioHigh SDUDisplayParameters::GearboxDriveRatio( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return HJTypes::Ratio::Error;
    }

    return _gearboxDriveRatio[location].Value();
}

HJTypes::RatioHigh SDUDisplayParameters::GearboxDriveHighRatio( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return HJTypes::Ratio::Error;
    }

    return _gearboxDriveHighRatio[location].Value();
}

HJTypes::RatioHigh AVX3::SDUDisplayParameters::GearboxBackflushRatio( HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return HJTypes::Ratio::Error;
    }

    return _gearboxBackflushRatio[location].Value();
}
