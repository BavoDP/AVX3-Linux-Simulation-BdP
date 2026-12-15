/// Remote Demand Controller.
/// Owns Sources for Remote Demand Control of Propulsion-Lines, and is bound to a (VCU/CCU) via
/// a link to a RemoteController.
///

// Includes
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "AVX3SystemModel/SystemModel.h"
#include "SystemModelBase/PropulsionLineMap.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    CommonRemoteDemandSources::CommonRemoteDemandSources( AVX3PotentialSourceData& groupedSourceData ) :
        RemoteBackupControllerIsActive{ { AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive, groupedSourceData },
                                        { AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive, groupedSourceData },
                                        { AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive, groupedSourceData },
                                        { AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive, groupedSourceData },
                                        { AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive, groupedSourceData },
                                        { AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive, groupedSourceData }, },
        RemoteMinimumThrottle( AVX3Types::DiagnosticCode::RemoteMinimumThrottleDemand, groupedSourceData ),
        ControlInputAtZeroSpeedPosition
        {
            { AVX3Types::DiagnosticCode::ControlInputAtZeroSpeedPosition, groupedSourceData },
            { AVX3Types::DiagnosticCode::ControlInputAtZeroSpeedPosition, groupedSourceData },
            { AVX3Types::DiagnosticCode::ControlInputAtZeroSpeedPosition, groupedSourceData },
            { AVX3Types::DiagnosticCode::ControlInputAtZeroSpeedPosition, groupedSourceData },
            { AVX3Types::DiagnosticCode::ControlInputAtZeroSpeedPosition, groupedSourceData },
            { AVX3Types::DiagnosticCode::ControlInputAtZeroSpeedPosition, groupedSourceData },
        }
    { }

    RemoteGearboxDemandSources::RemoteGearboxDemandSources( uint16_t timeout, uint16_t overtime ) :
        RemoteGearboxDemand
        {
            { AVX3Types::DiagnosticCode::RemoteGearboxDemand, timeout, overtime },
            { AVX3Types::DiagnosticCode::RemoteGearboxDemand, timeout, overtime },
            { AVX3Types::DiagnosticCode::RemoteGearboxDemand, timeout, overtime },
            { AVX3Types::DiagnosticCode::RemoteGearboxDemand, timeout, overtime },
            { AVX3Types::DiagnosticCode::RemoteGearboxDemand, timeout, overtime },
            { AVX3Types::DiagnosticCode::RemoteGearboxDemand, timeout, overtime },
        }
    { }

    RemoteDirectSurfaceDemandSources::RemoteDirectSurfaceDemandSources( AVX3PotentialSourceData( &groupedSourceData )[SystemConstraints::MaximumPropulsionLines] ) :
        RemoteSteeringDemand
        {
            { AVX3Types::DiagnosticCode::RemoteSteeringDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteSteeringDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteSteeringDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteSteeringDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteSteeringDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteSteeringDemand, groupedSourceData[5] },
        },
        RemoteReverseDemand
        {
            { AVX3Types::DiagnosticCode::RemoteReverseDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteReverseDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteReverseDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteReverseDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteReverseDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteReverseDemand, groupedSourceData[5] },
        },
        RemoteThrottleDemand
        {
            { AVX3Types::DiagnosticCode::RemoteThrottleDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteThrottleDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteThrottleDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteThrottleDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteThrottleDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteThrottleDemand, groupedSourceData[5] },
        },
        RemoteApplySteeringRamp
        {
            { AVX3Types::DiagnosticCode::RemoteApplySteeringRamp, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteApplySteeringRamp, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteApplySteeringRamp, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteApplySteeringRamp, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteApplySteeringRamp, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteApplySteeringRamp, groupedSourceData[5] },
        },
        RemoteApplyReverseRamp
        {
            { AVX3Types::DiagnosticCode::RemoteApplyReverseRamp, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteApplyReverseRamp, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteApplyReverseRamp, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteApplyReverseRamp, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteApplyReverseRamp, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteApplyReverseRamp, groupedSourceData[5] },
        },
        RemoteApplyThrottleRamp
        {
            { AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp, groupedSourceData[5] },
        }
    { }

    RemoteVectoredDemandSources::RemoteVectoredDemandSources( AVX3PotentialSourceData( &groupedSourceData )[SystemConstraints::MaximumPropulsionLines] ) :
        RemoteXDemand
        {
            { AVX3Types::DiagnosticCode::RemoteXDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteXDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteXDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteXDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteXDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteXDemand, groupedSourceData[5] },
        },
        RemoteYDemand
        {
            { AVX3Types::DiagnosticCode::RemoteYDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteYDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteYDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteYDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteYDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteYDemand, groupedSourceData[5] },
        },
        RemoteApplyThrottleRamp
        {
            { AVX3Types::DiagnosticCode::RemoteApplyVectorRamp, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::RemoteApplyVectorRamp, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::RemoteApplyVectorRamp, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::RemoteApplyVectorRamp, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::RemoteApplyVectorRamp, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::RemoteApplyVectorRamp, groupedSourceData[5] },
        }
    { }

    BackupPropulsionDemandSources::BackupPropulsionDemandSources( AVX3PotentialSourceData( &groupedSourceData )[SystemConstraints::MaximumPropulsionLines] ) :
        SteeringDemand
        {
            { AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand, groupedSourceData[5] },
        },
        ReverseDemand
        {
            { AVX3Types::DiagnosticCode::BackupReverseIncDecDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::BackupReverseIncDecDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::BackupReverseIncDecDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::BackupReverseIncDecDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::BackupReverseIncDecDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::BackupReverseIncDecDemand, groupedSourceData[5] },
        },
        ThrottleDemand
        {
            { AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand, groupedSourceData[5] },
        },
        ThrottleIncrementDemand
        {
            { AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand, groupedSourceData[5] },
        },
        ThrottleDecrementDemand
        {
            { AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand, groupedSourceData[0] },
            { AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand, groupedSourceData[1] },
            { AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand, groupedSourceData[2] },
            { AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand, groupedSourceData[3] },
            { AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand, groupedSourceData[4] },
            { AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand, groupedSourceData[5] },
        }
    { }

    RemoteBackupOpenLoopControlSources::RemoteBackupOpenLoopControlSources( AVX3PotentialSourceData& groupedSourceData ) :
        RemoteBackupSteeringInOpenLoop( AVX3Types::DiagnosticCode::RemoteBackupSteeringInOpenLoop, groupedSourceData ),
        RemoteBackupReverseInOpenLoop( AVX3Types::DiagnosticCode::RemoteBackupReverseInOpenLoop, groupedSourceData )
    { }

    FiFiDemandSources::FiFiDemandSources( AVX3PotentialSourceData& groupedSourceData ) :
        FiFiAllowed
        {
            { AVX3Types::DiagnosticCode::FiFiAllowed, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiAllowed, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiAllowed, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiAllowed, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiAllowed, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiAllowed, groupedSourceData },
        },
        RequestingFiFi
        {
            { AVX3Types::DiagnosticCode::RequestingFiFi, groupedSourceData },
            { AVX3Types::DiagnosticCode::RequestingFiFi, groupedSourceData },
            { AVX3Types::DiagnosticCode::RequestingFiFi, groupedSourceData },
            { AVX3Types::DiagnosticCode::RequestingFiFi, groupedSourceData },
            { AVX3Types::DiagnosticCode::RequestingFiFi, groupedSourceData },
            { AVX3Types::DiagnosticCode::RequestingFiFi, groupedSourceData },
        },
        FiFiControlSetThrottleDemand
        {
            { AVX3Types::DiagnosticCode::FiFiControlSetThrottleDemand, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiControlSetThrottleDemand, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiControlSetThrottleDemand, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiControlSetThrottleDemand, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiControlSetThrottleDemand, groupedSourceData },
            { AVX3Types::DiagnosticCode::FiFiControlSetThrottleDemand, groupedSourceData },
        }
    { }

    RemoteDemandController::RemoteDemandController() :
        _commonRemoteDemandGroupData( SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime ),
        _pcommonRemoteDemandSources( nullptr ),
        _premoteGearboxDemandSources( nullptr ),
        _remotePropulsionDemandGroupDataSRT{
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
        },
        _premoteDirectSurfaceDemandSources( nullptr ),
        _remotePropulsionDemandGroupDataVectored{
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
        },
        _premoteVectoredDemandSources( nullptr ),
        _backupPropulsionDemandGroupData{
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
            { SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime },
        },
        _pbackupPropulsionDemandSources( nullptr ),
        _remoteBackupOpenLoopControlGroupData( SystemConstraints::SlowRateExpiryTime, SystemConstraints::SlowRateOvertime ),
        _premoteBackupOpenLoopControlSources( nullptr ),
        _fifiDemandGroupData(),
        _pfifiDemandSources( nullptr )
    { }

    Source<bool>& RemoteDemandController::RemoteBackupControllerIsActive( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pcommonRemoteDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pcommonRemoteDemandSources->RemoteBackupControllerIsActive[index];
    }

    Source<PercentageUnipolar>& RemoteDemandController::RemoteMinimumThrottle()
    {
        _TRACE_ASSERT_( _pcommonRemoteDemandSources != nullptr );
        return _pcommonRemoteDemandSources->RemoteMinimumThrottle;
    }

    Source<bool>& RemoteDemandController::ControlInputAtZeroSpeedPosition( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pcommonRemoteDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pcommonRemoteDemandSources->ControlInputAtZeroSpeedPosition[index];
    }

    Source<GearboxState>& RemoteDemandController::RemoteGearboxDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteGearboxDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteGearboxDemandSources->RemoteGearboxDemand[index];
    }

    Source<PercentageBipolar>& RemoteDemandController::RemoteSteeringDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteDirectSurfaceDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteDirectSurfaceDemandSources->RemoteSteeringDemand[index];
    }

    Source<PercentageBipolar>& RemoteDemandController::RemoteReverseDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteDirectSurfaceDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteDirectSurfaceDemandSources->RemoteReverseDemand[index];
    }

    Source<PercentageUnipolar>& RemoteDemandController::RemoteThrottleDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteDirectSurfaceDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteDirectSurfaceDemandSources->RemoteThrottleDemand[index];
    }

    Source<bool>& RemoteDemandController::RemoteApplySteeringRamp( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteDirectSurfaceDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteDirectSurfaceDemandSources->RemoteApplySteeringRamp[index];
    }

    Source<bool>& RemoteDemandController::RemoteApplyReverseRamp( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteDirectSurfaceDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteDirectSurfaceDemandSources->RemoteApplyReverseRamp[index];
    }

    Source<bool>& RemoteDemandController::RemoteApplyThrottleRamp( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteDirectSurfaceDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteDirectSurfaceDemandSources->RemoteApplyThrottleRamp[index];
    }

    Source<PercentageBipolar>& RemoteDemandController::RemoteXDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteVectoredDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteVectoredDemandSources->RemoteXDemand[index];
    }

    Source<PercentageBipolar>& RemoteDemandController::RemoteYDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteVectoredDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteVectoredDemandSources->RemoteYDemand[index];
    }

    Source<bool>& RemoteDemandController::RemoteApplyVectorThrottleRamp( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _premoteVectoredDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _premoteVectoredDemandSources->RemoteApplyThrottleRamp[index];
    }

    Source<IncDec>& RemoteDemandController::BackupSteeringDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pbackupPropulsionDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pbackupPropulsionDemandSources->SteeringDemand[index];
    }

    Source<IncDec>& RemoteDemandController::BackupReverseDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pbackupPropulsionDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pbackupPropulsionDemandSources->ReverseDemand[index];
    }

    Source<IncDec>& RemoteDemandController::BackupThrottleDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pbackupPropulsionDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pbackupPropulsionDemandSources->ThrottleDemand[index];
    }

    Source<Discrete>& RemoteDemandController::BackupThrottleIncrementDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pbackupPropulsionDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pbackupPropulsionDemandSources->ThrottleIncrementDemand[index];
    }

    Source<Discrete>& RemoteDemandController::BackupThrottleDecrementDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pbackupPropulsionDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pbackupPropulsionDemandSources->ThrottleDecrementDemand[index];
    }

    Source<bool>& RemoteDemandController::RemoteBackupSteeringInOpenLoop()
    {
        _TRACE_ASSERT_( _premoteBackupOpenLoopControlSources != nullptr );
        return _premoteBackupOpenLoopControlSources->RemoteBackupSteeringInOpenLoop;
    }

    Source<bool>& RemoteDemandController::RemoteBackupReverseInOpenLoop()
    {
        _TRACE_ASSERT_( _premoteBackupOpenLoopControlSources != nullptr );
        return _premoteBackupOpenLoopControlSources->RemoteBackupReverseInOpenLoop;
    }

    const Source<bool>& RemoteDemandController::FiFiAllowed( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pfifiDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pfifiDemandSources->FiFiAllowed[index];
    }

    const Source<bool>& RemoteDemandController::RequestingFiFi( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pfifiDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pfifiDemandSources->RequestingFiFi[index];
    }

    const Source<PercentageShorter>& RemoteDemandController::FiFiControlSetThrottleDemand( PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( _pfifiDemandSources != nullptr );
        int32_t index = PropulsionLineMap::Index( location );
        _TRACE_ASSERT_( index >= 0 );
        return _pfifiDemandSources->FiFiControlSetThrottleDemand[index];
    }

    void RemoteDemandController::AddCommonRemoteSources( Heap& sourceHeap )
    {
        _pcommonRemoteDemandSources = new(sourceHeap) CommonRemoteDemandSources( _commonRemoteDemandGroupData );
    }

    void RemoteDemandController::AddRemoteGearboxDemandSources( Heap& sourceHeap )
    {
        _premoteGearboxDemandSources = new(sourceHeap) RemoteGearboxDemandSources( SystemConstraints::FastRateExpiryTime, SystemConstraints::FastRateOvertime );
    }

    void RemoteDemandController::AddRemoteDirectSurfaceDemandSources( Heap& sourceHeap )
    {
        _premoteDirectSurfaceDemandSources = new(sourceHeap) RemoteDirectSurfaceDemandSources( _remotePropulsionDemandGroupDataSRT );
    }

    void RemoteDemandController::AddRemoteVectoredDemandSources( Heap& sourceHeap )
    {
        _premoteVectoredDemandSources = new(sourceHeap) RemoteVectoredDemandSources( _remotePropulsionDemandGroupDataVectored );
    }

    void RemoteDemandController::AddBackupPropulsionDemandSources( Heap& sourceHeap )
    {
        _pbackupPropulsionDemandSources = new( sourceHeap ) BackupPropulsionDemandSources( _backupPropulsionDemandGroupData );
    }

    void RemoteDemandController::AddRemoteBackupOpenLoopControlSources( Heap& sourceHeap )
    {
        _premoteBackupOpenLoopControlSources = new( sourceHeap ) RemoteBackupOpenLoopControlSources( _remoteBackupOpenLoopControlGroupData );
    }

    void RemoteDemandController::AddFiFiDemandSources( Heap& sourceHeap )
    {
        _pfifiDemandSources = new( sourceHeap ) FiFiDemandSources( _fifiDemandGroupData );
    }

    void RemoteDemandController::Tick()
    {
        // Tick RemoteDemandController sources
        if ( _premoteGearboxDemandSources != nullptr )
        {
            SourceEvents eventFlags;
            for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
            {
                _premoteGearboxDemandSources->RemoteGearboxDemand[i].Tick( eventFlags );
            }
            PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteGearboxDemandUpdated, *this, eventFlags );
        }

        SourceEvents eventFlags;
        if ( _pcommonRemoteDemandSources != nullptr )
        {
            for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
            {
                _pcommonRemoteDemandSources->RemoteBackupControllerIsActive[i].Tick( eventFlags );
                _pcommonRemoteDemandSources->ControlInputAtZeroSpeedPosition[i].Tick( eventFlags );

                if ( eventFlags.LatchedSourceExpired )
                {
                    UpdateBackupPropulsionDemandSourceTimeouts( i, _pcommonRemoteDemandSources->RemoteBackupControllerIsActive[i].Value( false ) );
                }
            }

            PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteBackupControlUpdated, *this, eventFlags );

            _pcommonRemoteDemandSources->RemoteMinimumThrottle.Tick( eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _commonRemoteDemandGroupData.Tick();
            PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteCommonDemandUpdated, *this, eventFlags );
        }
        if ( _premoteDirectSurfaceDemandSources != nullptr )
        {
            for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
            {
                _premoteDirectSurfaceDemandSources->RemoteApplySteeringRamp[i].Tick( eventFlags );
                _premoteDirectSurfaceDemandSources->RemoteApplyReverseRamp[i].Tick( eventFlags );
                _premoteDirectSurfaceDemandSources->RemoteApplyThrottleRamp[i].Tick( eventFlags );

                _premoteDirectSurfaceDemandSources->RemoteSteeringDemand[i].Tick( eventFlags );
                _premoteDirectSurfaceDemandSources->RemoteReverseDemand[i].Tick( eventFlags );
                _premoteDirectSurfaceDemandSources->RemoteThrottleDemand[i].Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _remotePropulsionDemandGroupDataSRT[i].Tick();
            }
        }
        if ( _premoteVectoredDemandSources != nullptr )
        {
            for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
            {
                _premoteVectoredDemandSources->RemoteXDemand[i].Tick( eventFlags );
                _premoteVectoredDemandSources->RemoteYDemand[i].Tick( eventFlags );
                _premoteVectoredDemandSources->RemoteApplyThrottleRamp[i].Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _remotePropulsionDemandGroupDataVectored[i].Tick();
            }
        }
        PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemotePropulsionDemandUpdated, *this, eventFlags );

        if ( _pbackupPropulsionDemandSources != nullptr )
        {
            for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
            {
                _pbackupPropulsionDemandSources->SteeringDemand[i].Tick( eventFlags );
                _pbackupPropulsionDemandSources->ReverseDemand[i].Tick( eventFlags );
                _pbackupPropulsionDemandSources->ThrottleDemand[i].Tick( eventFlags );
                _pbackupPropulsionDemandSources->ThrottleIncrementDemand[i].Tick( eventFlags );
                _pbackupPropulsionDemandSources->ThrottleDecrementDemand[i].Tick( eventFlags );

                // Always Tick the PotentialSourceData LAST!
                _backupPropulsionDemandGroupData[i].Tick();
            }
            PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteBackupPropulsionDemandUpdated, *this, eventFlags );
        }

        if ( _premoteBackupOpenLoopControlSources != nullptr )
        {
            _premoteBackupOpenLoopControlSources->RemoteBackupSteeringInOpenLoop.Tick( eventFlags );
            _premoteBackupOpenLoopControlSources->RemoteBackupReverseInOpenLoop.Tick( eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _remoteBackupOpenLoopControlGroupData.Tick();
        PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteBackupOpenLoopControlUpdated, *this, eventFlags );
    }

        if ( _pfifiDemandSources != nullptr )
        {
            for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
            {
                _pfifiDemandSources->FiFiAllowed[i].Tick( eventFlags );
                _pfifiDemandSources->RequestingFiFi[i].Tick( eventFlags );
                _pfifiDemandSources->FiFiControlSetThrottleDemand[i].Tick( eventFlags );
            }

            // Always Tick the PotentialSourceData LAST!
            _fifiDemandGroupData.Tick();
            PullUpdatedTriggerIfRelevant<RemoteDemandController>( FiFiDemandUpdated, *this, eventFlags );
        }
    }

    bool RemoteDemandController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit RemoteDemandController sources
        bool keepHosting = _pcommonRemoteDemandSources == nullptr ||
                           visitor.Visit( _pcommonRemoteDemandSources->RemoteMinimumThrottle );

        for ( uint_fast8_t i = 0; (i < SystemConstraints::MaximumPropulsionLines) && keepHosting; i++ )
        {
            if ( keepHosting && _pcommonRemoteDemandSources != nullptr )
            {
                keepHosting = visitor.Visit( _pcommonRemoteDemandSources->RemoteBackupControllerIsActive[i] ) &&
                              visitor.Visit( _pcommonRemoteDemandSources->ControlInputAtZeroSpeedPosition[i] );
            }

            if ( keepHosting && _premoteGearboxDemandSources != nullptr )
            {
                keepHosting = visitor.Visit( _premoteGearboxDemandSources->RemoteGearboxDemand[i] );
            }
            if ( keepHosting && _premoteDirectSurfaceDemandSources != nullptr )
            {
                keepHosting =
                    visitor.Visit( _premoteDirectSurfaceDemandSources->RemoteSteeringDemand[i] ) &&
                    visitor.Visit( _premoteDirectSurfaceDemandSources->RemoteReverseDemand[i] ) &&
                    visitor.Visit( _premoteDirectSurfaceDemandSources->RemoteThrottleDemand[i] ) &&
                    visitor.Visit( _premoteDirectSurfaceDemandSources->RemoteApplySteeringRamp[i] ) &&
                    visitor.Visit( _premoteDirectSurfaceDemandSources->RemoteApplyReverseRamp[i] ) &&
                    visitor.Visit( _premoteDirectSurfaceDemandSources->RemoteApplyThrottleRamp[i] );
            }
            if ( keepHosting && _premoteVectoredDemandSources != nullptr )
            {
                keepHosting =
                    visitor.Visit( _premoteVectoredDemandSources->RemoteXDemand[i] ) &&
                    visitor.Visit( _premoteVectoredDemandSources->RemoteYDemand[i] ) &&
                    visitor.Visit( _premoteVectoredDemandSources->RemoteApplyThrottleRamp[i] );
            }
            if ( keepHosting && _pbackupPropulsionDemandSources != nullptr )
            {
                keepHosting =
                    visitor.Visit( _pbackupPropulsionDemandSources->SteeringDemand[i] ) &&
                    visitor.Visit( _pbackupPropulsionDemandSources->ReverseDemand[i] ) &&
                    visitor.Visit( _pbackupPropulsionDemandSources->ThrottleDemand[i] ) &&
                    visitor.Visit( _pbackupPropulsionDemandSources->ThrottleIncrementDemand[i] ) &&
                    visitor.Visit( _pbackupPropulsionDemandSources->ThrottleDecrementDemand[i] );
            }
            if ( keepHosting && _premoteBackupOpenLoopControlSources != nullptr )
            {
                keepHosting =
                    visitor.Visit( _premoteBackupOpenLoopControlSources->RemoteBackupSteeringInOpenLoop ) &&
                    visitor.Visit( _premoteBackupOpenLoopControlSources->RemoteBackupReverseInOpenLoop );
            }
            if ( keepHosting && _pfifiDemandSources != nullptr )
            {
                keepHosting =
                    visitor.Visit( _pfifiDemandSources->FiFiAllowed[i] ) &&
                    visitor.Visit( _pfifiDemandSources->RequestingFiFi[i] ) &&
                    visitor.Visit( _pfifiDemandSources->FiFiControlSetThrottleDemand[i] );
        }
        }

        return keepHosting;
    }


    void RemoteDemandController::EnableDisableControlMethodDependentSources( HJTypes::ControlMethod method )
    {
        bool enableDirectSurface = HJTypes::ControlMethod::DirectSurface == method;
        bool enableThrustVector = HJTypes::ControlMethod::ThrustVector == method;
        for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
        {
            // Track the change of method. It doesn't matter which source as long as the same control method is compared.
            bool directSurfaceIsCurrentlyEnabled = ( _premoteDirectSurfaceDemandSources->RemoteSteeringDemand[i].Status() != SourceStatus::Disabled );
            if ( ( directSurfaceIsCurrentlyEnabled != enableDirectSurface ) && ( _pcommonRemoteDemandSources != nullptr ) )
            {
                // These could change when the mode changes. Wipe the data so the consumer doesn't get the stale values.
                // Alternatively, we could track them in two separate sets but using common sources saves memory.
                _pcommonRemoteDemandSources->RemoteMinimumThrottle.Forget();
                _pcommonRemoteDemandSources->RemoteBackupControllerIsActive[i].Forget();
                _pcommonRemoteDemandSources->ControlInputAtZeroSpeedPosition[i].Forget();
            }

            if ( _premoteDirectSurfaceDemandSources != nullptr )
            {
                _premoteDirectSurfaceDemandSources->RemoteSteeringDemand[i].SetEnabled( enableDirectSurface );
                _premoteDirectSurfaceDemandSources->RemoteReverseDemand[i].SetEnabled( enableDirectSurface );
                _premoteDirectSurfaceDemandSources->RemoteThrottleDemand[i].SetEnabled( enableDirectSurface );
                _premoteDirectSurfaceDemandSources->RemoteApplySteeringRamp[i].SetEnabled( enableDirectSurface );
                _premoteDirectSurfaceDemandSources->RemoteApplyReverseRamp[i].SetEnabled( enableDirectSurface );
                _premoteDirectSurfaceDemandSources->RemoteApplyThrottleRamp[i].SetEnabled( enableDirectSurface );
            }
            if ( _premoteVectoredDemandSources != nullptr )
            {
                _premoteVectoredDemandSources->RemoteXDemand[i].SetEnabled( enableThrustVector );
                _premoteVectoredDemandSources->RemoteYDemand[i].SetEnabled( enableThrustVector );
                _premoteVectoredDemandSources->RemoteApplyThrottleRamp[i].SetEnabled( enableThrustVector );
            }
        }
    }

    void RemoteDemandController::EnableDisableRemoteBackupControlDependentSources()
    {
        bool anyRemoteBackupIsActive = false;
        for ( uint32_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
        {
            anyRemoteBackupIsActive = _pcommonRemoteDemandSources->RemoteBackupControllerIsActive[i].Value( false );
            if ( anyRemoteBackupIsActive )
            {
                break;
            }
        }

        if ( _premoteBackupOpenLoopControlSources != nullptr )
        {
            _premoteBackupOpenLoopControlSources->RemoteBackupSteeringInOpenLoop.SetEnabled( anyRemoteBackupIsActive );
            _premoteBackupOpenLoopControlSources->RemoteBackupReverseInOpenLoop.SetEnabled( anyRemoteBackupIsActive );
        }
    }


    bool RemoteDemandController::LocationIsValid( HJTypes::PropulsionLineLocation location )
    {
        return (PropulsionLineMap::Index( location ) >= 0);
    }


    // Source Updaters - Update Sources by processing incoming messages

    void RemoteDemandController::UpdateRemoteDemandSources( const RemotePropulsionDemand& message,
                                                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* pparentFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                           : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->RemoteDemandController();
            // Check for a bound RemoteDemandController AND a valid Location (we can then safely
            // use the array index below)
            if ( (psourceOwner != nullptr) && LocationIsValid( message.Location ) )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                int32_t index = PropulsionLineMap::Index( message.Location );

                // NOTE that this Processor only update the Common Sources IF we are in the correct Control Method!!!
                // I.e. Updates arriving in a RemotePropulsionVectorDemandMessage are only applied if ControlMethod is currently ThrustVector,
                // and Updates arriving in a RemotePropulsionDemandMessage are only applied if ControlMethod is currently DirectSurface.
                // This is in alignment with the decision in HLDM #207.
                if ( psourceOwner->Parent()->ControlMethod().Equals( HJTypes::ControlMethod::DirectSurface ) )
                {
                    // NOTE ( #7932 ): The call to UpdateRemoteDemandCommonSources() must come first before the trigger RemotePropulsionDemandUpdated.
                    // The _remoteBackupControlIsActive in PropulsionOutputController is dependent on this sequence at it updates the
                    // _remoteBackupControlIsActive in HandleRemotePropulsionDemandUpdated() and not in  HandleRemoteBackupControlUpdated()
                    //
                    UpdateRemoteDemandCommonSources( psourceOwner, index, sourceNetwork,
                                                     message.RemoteBackupControllerIsActive, Convert::TypeToWithSpecialValues<PercentageUnipolar>( message.MinimumThrottle ),
                                                     message.ControlInputAtZeroSpeedPosition, message.Gearbox, pullTrigger );

                    if ( psourceOwner->_premoteDirectSurfaceDemandSources != nullptr )
                    {
                        SourceEvents eventFlags;

                        psourceOwner->_premoteDirectSurfaceDemandSources->RemoteSteeringDemand[index].Update( message.Steering, sourceNetwork, eventFlags );
                        psourceOwner->_premoteDirectSurfaceDemandSources->RemoteReverseDemand[index].Update( message.Reverse, sourceNetwork, eventFlags );
                        psourceOwner->_premoteDirectSurfaceDemandSources->RemoteThrottleDemand[index].Update( message.Throttle, sourceNetwork, eventFlags );

                        psourceOwner->_premoteDirectSurfaceDemandSources->RemoteApplySteeringRamp[index].Update( message.ApplySteeringRamp, sourceNetwork, eventFlags );
                        psourceOwner->_premoteDirectSurfaceDemandSources->RemoteApplyReverseRamp[index].Update( message.ApplyReverseRamp, sourceNetwork, eventFlags );
                        psourceOwner->_premoteDirectSurfaceDemandSources->RemoteApplyThrottleRamp[index].Update( message.ApplyThrottleRamp, sourceNetwork, eventFlags );

                        // Notify users of changes, ONLY if this came from the Leader
                        PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemotePropulsionDemandUpdated, *psourceOwner, eventFlags, pullTrigger );
                    }
                }
            }
        }
    }

    void RemoteDemandController::UpdateRemoteDemandSources( const RemotePropulsionVectorDemand& message,
                                                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* pparentFunction = (psourceNode != nullptr) ? psourceNode->BaseUnit().RemoteController()
                                                         : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->RemoteDemandController();
            // Check for a bound RemoteDemandController AND a valid Location (we can then safely
            // use the array index below)
            if ( (psourceOwner != nullptr) && LocationIsValid( message.Location ) )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                int32_t index = PropulsionLineMap::Index( message.Location );

                // NOTE that this Processor only update the Common Sources IF we are in the correct Control Method!!!
                // I.e. Updates arriving in a RemotePropulsionVectorDemandMessage are only applied if ControlMethod is currently ThrustVector,
                // and Updates arriving in a RemotePropulsionDemandMessage are only applied if ControlMethod is currently DirectSurface.
                // This is in alignment with the decision in HLDM #207.
                if ( psourceOwner->Parent()->ControlMethod().Equals( HJTypes::ControlMethod::ThrustVector ) )
                {
                    // NOTE 1 ( #7932 ): The call to UpdateRemoteDemandCommonSources() must come first before the trigger RemotePropulsionDemandUpdated.
                    // The _remoteBackupControlIsActive in PropulsionOutputController is dependent on this sequence at it updates the
                    // _remoteBackupControlIsActive in HandleRemotePropulsionDemandUpdated() and not in  HandleRemoteBackupControlUpdated()
                    //
                    // NOTE 2: the Control Input At Zero Speed Position is fixed to false under ThrustVector mode.
                    // In theory we can't be in ThrustVector mode if engine is not running. If we ever did, this would
                    // prevent the engine from starting because there could be non-zero reverse/throttle demand.
                    UpdateRemoteDemandCommonSources( psourceOwner, index, sourceNetwork,
                                                     message.RemoteBackupControllerIsActive, Convert::TypeTo<PercentageUnipolar>( message.MinimumThrottle ),
                                                     false, message.Gearbox, pullTrigger );

                    if ( psourceOwner->_premoteVectoredDemandSources != nullptr )
                    {
                        SourceEvents eventFlags;

                        psourceOwner->_premoteVectoredDemandSources->RemoteXDemand[index].Update( message.X, sourceNetwork, eventFlags );
                        psourceOwner->_premoteVectoredDemandSources->RemoteYDemand[index].Update( message.Y, sourceNetwork, eventFlags );
                        psourceOwner->_premoteVectoredDemandSources->RemoteApplyThrottleRamp[index].Update( message.ApplyRamp, sourceNetwork, eventFlags );

                        // Notify users of changes, ONLY if this came from the Leader
                        PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemotePropulsionDemandUpdated, *psourceOwner, eventFlags, pullTrigger );
                    }
                }
            }
        }
    }

    void RemoteDemandController::UpdateRemoteDemandCommonSources( RemoteDemandController* psourceOwner, int32_t index, uint8_t sourceNetwork,
                                                                  bool remoteBackupIsActive, HJTypes::PercentageUnipolar minimumThrottle,
                                                                  bool controlInputAtZeroSpeedPosition, HJTypes::GearboxState gearboxState,
                                                                  bool pullTrigger )
    {
        if ( psourceOwner->_pcommonRemoteDemandSources != nullptr )
        {
            {
                SourceEvents eventFlags;
                // This throttle source is exposed as PercentageUnipolar because that is the standard type on handling throttle.
                // The actual type in the message is limited by the PG space.
                psourceOwner->_pcommonRemoteDemandSources->RemoteMinimumThrottle.Update( minimumThrottle, sourceNetwork, eventFlags );
                psourceOwner->_pcommonRemoteDemandSources->ControlInputAtZeroSpeedPosition[index].Update( controlInputAtZeroSpeedPosition, sourceNetwork, eventFlags );

                // Notify users of changes, ONLY if this came from the Leader
                PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteCommonDemandUpdated, *psourceOwner, eventFlags, pullTrigger );
                // Manually call this one so we're not explicitly reliant on the Triggers/Handlers infrastructure
                if ( pullTrigger && eventFlags.LatchedSourceUpdated )
                {
                    psourceOwner->EnableDisableRemoteBackupControlDependentSources();
                }
            }

            {
                // Use a separate 'Status' for this - it has its own Trigger
                SourceEvents eventFlags;
                psourceOwner->_pcommonRemoteDemandSources->RemoteBackupControllerIsActive[index].Update( remoteBackupIsActive, sourceNetwork, eventFlags );

                if ( eventFlags.LatchedSourceUpdated )
                {
                    psourceOwner->UpdateBackupPropulsionDemandSourceTimeouts( index, remoteBackupIsActive );
                }

                // Notify users of changes, ONLY if this came from the Leader
                PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteBackupControlUpdated, *psourceOwner, eventFlags, pullTrigger );
            }
        }

        if ( psourceOwner->_premoteGearboxDemandSources != nullptr )
        {
            // Use a separate 'Status' for this - it has its own Trigger
            SourceEvents eventFlags;

            psourceOwner->_premoteGearboxDemandSources->RemoteGearboxDemand[index].Update( gearboxState, sourceNetwork, eventFlags );

            // Notify users of changes, ONLY if this came from the Leader
            PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteGearboxDemandUpdated, *psourceOwner, eventFlags, pullTrigger );
        }
    }

    void RemoteDemandController::UpdateBackupPropulsionDemandSources( const BackupPropulsionDemand& message,
                                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork,
                                                                      bool pullTrigger )
    {
        auto* pparentFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController() : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->RemoteDemandController();
            // Check for a bound RemoteDemandController AND a valid Location (we can then safely
            // use the array index below)
            if ( ( psourceOwner != nullptr ) && LocationIsValid( message.Location ) )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                int32_t index = PropulsionLineMap::Index( message.Location );

                if ( psourceOwner->_pbackupPropulsionDemandSources != nullptr )
                {
                    SourceEvents eventFlags;

                    psourceOwner->_pbackupPropulsionDemandSources->SteeringDemand[index].Update( message.SteeringIncDec, sourceNetwork, eventFlags );
                    psourceOwner->_pbackupPropulsionDemandSources->ReverseDemand[index].Update( message.ReverseIncDec, sourceNetwork, eventFlags );
                    psourceOwner->_pbackupPropulsionDemandSources->ThrottleDemand[index].Update( message.ThrottleIncDec, sourceNetwork, eventFlags );

                    psourceOwner->_pbackupPropulsionDemandSources->ThrottleIncrementDemand[index].Update( message.ThrottleIncrement, sourceNetwork, eventFlags );
                    psourceOwner->_pbackupPropulsionDemandSources->ThrottleDecrementDemand[index].Update( message.ThrottleDecrement, sourceNetwork, eventFlags );

                    // Notify users of changes, ONLY if this came from the Leader
                    PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteBackupPropulsionDemandUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }
    }

    void RemoteDemandController::UpdateRemoteBackupOpenLoopControlSources( const VesselControlStatus& message,
                                                                           AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* pparentFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController() : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->RemoteDemandController();
            // Check for a bound RemoteDemandController
            if ( psourceOwner != nullptr )
            {
                if ( psourceOwner->_premoteBackupOpenLoopControlSources != nullptr )
                {
                    SourceEvents eventFlags;

                    psourceOwner->_premoteBackupOpenLoopControlSources->RemoteBackupSteeringInOpenLoop.Update( message.RemoteBackupSteeringInOpenLoop, sourceNetwork, eventFlags );
                    psourceOwner->_premoteBackupOpenLoopControlSources->RemoteBackupReverseInOpenLoop.Update( message.RemoteBackupReverseInOpenLoop, sourceNetwork, eventFlags );

                    // Notify users of changes, ONLY if this came from the Leader
                    PullUpdatedTriggerIfRelevant<RemoteDemandController>( RemoteBackupOpenLoopControlUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }
    }

    void RemoteDemandController::Update( const FiFiDemand& message, AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger )
    {
        auto* pparentFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController() : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->RemoteDemandController();
            // Check for a bound RemoteDemandController
            if ( psourceOwner != nullptr )
            {
                if ( psourceOwner->_pfifiDemandSources != nullptr )
                {
                    SourceEvents eventFlags;

                    static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines == FiFiDemand::FiFiAllowedCapacity,
                                   "FiFiAllowed source array should be sized to track all propulsion lines." );
                    static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines == FiFiDemand::RequestingFiFiCapacity,
                                   "RequestingFiFi source array should be sized to track all propulsion lines." );
                    static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines == FiFiDemand::FiFiControlSetThrottleDemandCapacity,
                                   "FiFiControlSetThrottleDemand source array should be sized to track all propulsion lines." );
                    for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumPropulsionLines; i++ )
                    {
                        psourceOwner->_pfifiDemandSources->FiFiAllowed[i].Update( message.FiFiAllowed[i], sourceNetwork, eventFlags );
                        psourceOwner->_pfifiDemandSources->RequestingFiFi[i].Update( message.RequestingFiFi[i], sourceNetwork, eventFlags );
                        psourceOwner->_pfifiDemandSources->FiFiControlSetThrottleDemand[i].Update( message.FiFiControlSetThrottleDemand[i], sourceNetwork, eventFlags );
                    }

                    // Notify users of changes, ONLY if this came from the Leader
                    PullUpdatedTriggerIfRelevant<RemoteDemandController>( FiFiDemandUpdated, *psourceOwner, eventFlags, pullTrigger );
                }
            }
        }
    }


    void RemoteDemandController::UpdateBackupPropulsionDemandSourceTimeouts( uint32_t index, bool remoteBackupIsActive )
    {
        _backupPropulsionDemandGroupData[index].SetTimeout( remoteBackupIsActive ? SystemConstraints::FastRateExpiryTime
                                                                                 : SystemConstraints::SlowRateExpiryTime );
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
