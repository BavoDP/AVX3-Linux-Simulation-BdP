#include "DanfossECSModel/SystemControl.h"
#include "DanfossECSModel/DanfossECSModel.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;

bool SystemControl::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _socHighLimit ) &&
        visitor.Visit( _socLowLimit ) &&
        visitor.Visit( _socLowLowLimit ) &&
        visitor.Visit( _batteryConnectionMode ) &&
        visitor.Visit( _currentVesselMode ) &&
        visitor.Visit( _vesselModeFeedback ) &&
        visitor.Visit( _vesselModeChangeNotCompleted ) &&
        visitor.Visit( _allowedVesselModes ) &&
        visitor.Visit( _fallbackMode ) &&
        visitor.Visit( _vesselStatusWord1 ) &&
        visitor.Visit( _manualEnableStatus ) &&
        visitor.Visit( _manualDisableStatus ) &&
        visitor.Visit( _socHighLimitCommand ) &&
        visitor.Visit( _socLowLimitCommand ) &&
        visitor.Visit( _socLowLowLimitCommand ) &&
        visitor.Visit( _fuseStatus ) &&
        visitor.Visit( _acIsolatorStatus ) &&
        visitor.Visit( _vesselWarnings ) &&
        visitor.Visit( _fuseWarnings ) &&
        visitor.Visit( _iasStatusWord ) &&
        visitor.Visit( _vesselResetFaultsRequest ) &&
        visitor.Visit( _moduleManualEnableRequest ) &&
        visitor.Visit( _moduleManualDisableRequest ) &&
        visitor.Visit( _iasLiveCounter ) &&
        visitor.Visit( _seriesModeCommand ) &&
        visitor.Visit( _gensetPowerLimitForConstantLoadMode ) &&
        visitor.Visit( _alarmStatusWord ) &&
        visitor.Visit( _batteryConnectionModeCommand ) &&
        visitor.Visit( _shoreModeRequest ) &&
        visitor.Visit( _shoreModeStatus ) &&
        visitor.Visit( _storeDCCurrentLimitBuck ) &&
        visitor.Visit( _modeResetFeedback ) &&
        visitor.Visit( _modeResetCommand ) &&
        visitor.Visit( _minimumNumberOfGensetsCommand ) &&
        visitor.Visit( _totalESSChargePowerLimit );

    return keepHosting;
}

void SystemControl::SetParentSystem( DanfossECSModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.SetSystemControl( *this );
}
