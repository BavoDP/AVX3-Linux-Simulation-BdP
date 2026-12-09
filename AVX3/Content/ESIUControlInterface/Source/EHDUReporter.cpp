
#include "EHDUReporter.h"

#include "ESIUControlInterfaceModelManager.h"
#include "ESIUControlInterfaceParameters.h"
#include "HJNetworkComms/NetworkService.h"
#include "XCPTypeConvert.h"
#include "ESIUControlInterface.h"
#include "ElectricalSystemDirector.h"
#include "EnergyStorageSystemDirector.h"

#include "HamRTime/Collections/IncrementIterator.h"
#include "DanfossEHDUUpdater.h"
#include "CorvusEHDUUpdater.h"
#include "HJECSEHDUUpdater.h"
#include "ChargeControllerDirector.h"
#include "ESIUAddressManager.h"
#include "HJTypes/Types.h"
#include "HJTypes/Utilities.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "EthernetMuxManager.h"

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Models;
using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;

struct Updater
{
    // Populates a vessel wide message
    template<typename PG>
    using UpdaterFunction = void( * )( PG& );

    // Populates an electrical-system wide message.
    template<typename PG>
    using ScopeUpdaterFunction = void( * )( PG&, HJTypes::ElectricalSystemScope );

    // Populates a message per instance I of a device.
    template<typename PG, typename I>
    using InstanceUpdaterFunction = void( * )( PG&, I );

    // Populates an electrical-system wide message per instance I of a device.
    template<typename PG, typename I>
    using ScopeAndInstanceUpdaterFunction = void( * )( PG&, HJTypes::ElectricalSystemScope, I );

    // Populates a message per instance (J) of a sub-device of another instance (I), e.g., per inverter attached to a house load instance.
    template<typename PG, typename I, typename J>
    using SubInstanceUpdaterFunction = void( * )( PG&, I, J );

    // Iterates through instances of devices.
    template<typename T>
    using InstanceIterator = Span<IncrementIterator<T>>;

    // Iterates through instances of devices.
    template<typename T>
    using InstanceIteratorFunction = InstanceIterator<T>( * )( void );

    // Iterates through instances of sub-devices of another instance.
    template<typename I, typename T>
    using SubInstanceIteratorFunction = Span<IncrementIterator<T>>( * )( I );

    // Defines a *Sender* struct that facilitates change detection and rate-limiting for a PG associated with a PropulsionLineLocation.
    // Change detection is performed on the PG and the Location. So if we are sending for multiple P-Lines in succession then a change will always
    // be detected and we will send at the RateLimitedSender's high rate. Typically this is not an issue as we're only binding the ESIU to
    // a single P-Line. If we're binding to multiple P-Lines then we might want to re-evaluate this behaviour.
    template<typename PG>
    struct PropulsionLineSender
    {
        void DetectChange( bool& changed, const PG& pg, HJTypes::PropulsionLineLocation location )
        {
            PGLocationPair pair { pg, location };
            _changeDetector.DetectChange( changed, pair );
        }

        RateLimitedSender Sender = {};

    private:
        using PGLocationPair = Pair<PG, HJTypes::PropulsionLineLocation>;

        ChangeDetector<PGLocationPair> _changeDetector = {};
    };

    // PENDING: To support multiple Electrical System Scopes in the same ESIU (which is supported elsewhere) with an EHDUReporter,
    // these UpdaterFunctions - and the implementations to which they point - will need to be made to include the Scope as an argument.
    // For now, only those that strictly require the Scope for checking Error SubCodes have had the Scope added in.
    // Gensets
    InstanceIteratorFunction<XCTypes::Genset> pIterateGensets;
    InstanceUpdaterFunction<XCProtocol::GensetElectricMachineStatus, XCTypes::Genset> pUpdateGensetElectricMachineStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::GensetEngineStatus, XCTypes::Genset> pUpdateGensetEngineStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::GensetStatus, XCTypes::Genset> pUpdateGensetStatus = nullptr;

    // Genset converters
    SubInstanceIteratorFunction<XCTypes::Genset, XCTypes::ElectricConverter> pIterateGensetConverters = nullptr;
    SubInstanceUpdaterFunction<XCProtocol::ElectricConverterStatus, XCTypes::Genset, XCTypes::ElectricConverter> pUpdateGensetElectricConverterStatus = nullptr;

    // House Load
    InstanceIteratorFunction<XCTypes::HouseLoad> pIterateHouseLoads = nullptr;
    InstanceUpdaterFunction<XCProtocol::HouseLoadStatus, XCTypes::HouseLoad> pUpdateHouseLoadStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::HouseLoadTransformerStatus, XCTypes::HouseLoad> pUpdateHouseLoadTransformerStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::HouseLoadFeedback, XCTypes::HouseLoad> pUpdateHouseLoadFeedback = nullptr;

    // House Load inverters
    SubInstanceIteratorFunction<XCTypes::HouseLoad, XCTypes::ElectricConverter> pIterateHouseConverters = nullptr;
    SubInstanceUpdaterFunction<XCProtocol::ElectricConverterStatus, XCTypes::HouseLoad, XCTypes::ElectricConverter> pUpdateHouseConverterStatus = nullptr;

    // Propulsion inverters
    SubInstanceIteratorFunction<HJTypes::PropulsionLineLocation, XCTypes::ElectricConverter> pIteratePropulsionInverters = nullptr;
    SubInstanceUpdaterFunction<XCProtocol::ElectricConverterStatus, HJTypes::PropulsionLineLocation, XCTypes::ElectricConverter> pUpdatePropulsionInverterStatus = nullptr;

    // Electric machine
    InstanceUpdaterFunction<XCProtocol::ElectricMachineStatus, HJTypes::PropulsionLineLocation> pUpdateElectricMachineStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::ElectricMachineTemperatures, HJTypes::PropulsionLineLocation> pUpdateElectricMachineTemperatures = nullptr;
    InstanceUpdaterFunction<XCProtocol::ElectricMachineFeedback, HJTypes::PropulsionLineLocation> pUpdateElectricMachineFeedback = nullptr;

    // Hybrid Powertrain
    // Note that this updater ONLY needs to update the Electric PRopulsion fields, not the whole message
    InstanceUpdaterFunction<XCProtocol::HybridPowertrainStatus, HJTypes::PropulsionLineLocation> pUpdateElectricPropulsionStatus = nullptr;

    // DC-Link
    UpdaterFunction<XCProtocol::DCLinkStatus> pUpdateDCLinkStatus = nullptr;

    // Battery DC/DC Converters
    InstanceIteratorFunction<XCTypes::ElectricConverter> pIterateBatteryConverters = nullptr;
    InstanceUpdaterFunction<XCProtocol::ElectricConverterStatus, XCTypes::ElectricConverter> pUpdateBatteryConverterStatus = nullptr;

    // Battery String Group
    InstanceIteratorFunction<XCTypes::BatteryStringGroup> pIterateBatteryStringGroups = nullptr;
    InstanceUpdaterFunction<XCProtocol::BatteryStringGroupFilterStatus, XCTypes::BatteryStringGroup> pUpdateBatteryStringGroupFilterStatus = nullptr;

    // Note - these ones update intermediate structs, not messages, as we need to combine information from
    // different systems.
    InstanceUpdaterFunction<ECSBatteryStringGroupStatus, XCTypes::BatteryStringGroup> pUpdateECSBatteryStringGroupStatus = nullptr;
    InstanceUpdaterFunction<ESSBatteryStringGroupStatus, XCTypes::BatteryStringGroup> pUpdateESSBatteryStringGroupStatus = nullptr;
    UpdaterFunction<ECSBatterySystemStatus> pUpdateECSBatterySystemStatus = nullptr;

    // Battery system status
    UpdaterFunction<XCProtocol::BatterySystemStatus> pUpdateBatterySystemStatus = nullptr;
    UpdaterFunction<XCProtocol::BatterySystemPowerStatus> pUpdateBatterySystemPowerStatus = nullptr;
    UpdaterFunction<XCProtocol::BatterySystemEnvironmentStatus> pUpdateBatterySystemEnvironmentStatus = nullptr;

    // Battery strings
    InstanceIteratorFunction<XCTypes::BatteryString> pIterateBatteryStrings = nullptr;
    InstanceUpdaterFunction<XCProtocol::BatteryStringStatus, XCTypes::BatteryString> pUpdateBatteryStringStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::BatteryStringElectricalStatus, XCTypes::BatteryString> pUpdateBatteryStringElectricalStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::BatteryCellVoltages, XCTypes::BatteryString> pUpdateBatteryCellVoltages = nullptr;
    InstanceUpdaterFunction<XCProtocol::BatteryCellStatus, XCTypes::BatteryString> pUpdateBatteryCellStatus = nullptr;
    InstanceUpdaterFunction<XCProtocol::BatteryCellTemperatures, XCTypes::BatteryString> pUpdateBatteryCellTemperatures = nullptr;

    // Battery stacks
    InstanceIteratorFunction<XCTypes::BatteryStack> pIterateBatteryStacks = nullptr;
    InstanceUpdaterFunction<XCProtocol::BatteryStackStatus, XCTypes::BatteryStack> pUpdateBatteryStackStatus = nullptr;
};

namespace
{
    Updater _updater = {};

    template<typename I>
    using DoForInstance = void( * )( I );

    template<typename I, typename T>
    using DoForSubInstance = void( * )( I, T );

    using DoForPropulsionLine = void( * )( HJTypes::PropulsionLineLocation );

    template<typename I>
    void ForEachInstance( Updater::InstanceIterator<I> iterateInstances, DoForInstance<I> doForInstance )
    {
        for ( const auto instance : iterateInstances )
        {
            doForInstance( instance );
        }
    }

    template<typename I>
    void ForEachInstance( Updater::InstanceIteratorFunction<I> piterateInstances, DoForInstance<I> doForInstance )
    {
        if ( piterateInstances != nullptr )
        {
            ForEachInstance( piterateInstances(), doForInstance );
        }
    }

    template<typename I, typename T>
    void ForEachSubInstance( Updater::SubInstanceIteratorFunction<I, T> piterateSubInstances,
                             I functionInstance,
                             DoForSubInstance<I, T> doForSubInstance )
    {
        if ( piterateSubInstances != nullptr )
        {
            auto range = piterateSubInstances( functionInstance );
            for ( const auto instance : range )
            {
                doForSubInstance( functionInstance, instance );
            }
        }
    }

    void ForEachPropulsionLine( DoForPropulsionLine doForPLine )
    {
        const auto& systemModel = ESIUControlInterfaceModelManager::Instance().SystemModel();
        for ( const auto& iter : systemModel.PropulsionLines() )
        {
            auto plineLocation = iter.Item().BoundLocation();
            doForPLine( plineLocation );
        }
    }

    template<typename PG>
    void UpdateAndSendPLineMessage( Updater::InstanceUpdaterFunction<PG, HJTypes::PropulsionLineLocation> updaterFunction, HJTypes::PropulsionLineLocation pline )
    {
        if ( updaterFunction != nullptr )
        {
            PG message;
            updaterFunction( message, pline );
            EHDUReporter::SendPropulsionLinePG( message, pline );
        }
    }

    template<typename PG>
    void UpdateAndSendPLineMessageOnChange( Updater::InstanceUpdaterFunction<PG, HJTypes::PropulsionLineLocation> updaterFunction,
                                            HJTypes::PropulsionLineLocation pline,
                                            Updater::PropulsionLineSender<PG>& sender )
    {
        if ( updaterFunction != nullptr )
        {
            PG message;
            updaterFunction( message, pline );

            bool changed = false;
            sender.DetectChange( changed, message, pline );

            EHDUReporter::SendPropulsionLinePGOnChange( sender.Sender, changed, message, pline );
        }
    }

    template<typename PG, typename I>
    void UpdateAndSendPLineInstanceMessage( Updater::SubInstanceUpdaterFunction<PG,HJTypes::PropulsionLineLocation, I> updaterFunction,
                                                   HJTypes::PropulsionLineLocation pline,
                                                   I instance )
    {
        if ( updaterFunction != nullptr )
        {
            PG message;
            updaterFunction( message, pline, instance );
            EHDUReporter::SendPropulsionLinePG( message, pline );
        }
    }

    template<typename PG>
    void UpdateAndSendHVMessage( Updater::UpdaterFunction<PG> updaterFunction )
    {
        if ( updaterFunction != nullptr )
        {
            for ( const auto& scope : ElectricalSystemLookup::ElectricalSystemScopes() )
            {
                PG message;
                updaterFunction( message );
                EHDUReporter::SendHVSystemPG( message, scope );
            }
        }
    }

    template<typename PG>
    void UpdateAndSendScopeHVMessage( Updater::ScopeUpdaterFunction<PG> updaterFunction )
    {
        if ( updaterFunction != nullptr )
        {
            for ( const auto& scope : ElectricalSystemLookup::ElectricalSystemScopes() )
            {
                PG message;
                updaterFunction( message, scope );
                EHDUReporter::SendHVSystemPG( message, scope );
            }
        }
    }

    template<typename PG, typename I>
    void UpdateAndSendInstanceHVMessage( Updater::InstanceUpdaterFunction<PG, I> updaterFunction, I instance )
    {
        if ( updaterFunction != nullptr )
        {
            for ( const auto& scope : ElectricalSystemLookup::ElectricalSystemScopes() )
            {
                PG message;
                updaterFunction( message, instance );
                EHDUReporter::SendHVSystemPG( message, scope );
            }
        }
    }

    template<typename PG, typename I>
    void UpdateAndSendScopeAndInstanceHVMessage( Updater::ScopeAndInstanceUpdaterFunction<PG, I> updaterFunction, I instance )
    {
        if ( updaterFunction != nullptr )
        {
            for ( const auto& scope : ElectricalSystemLookup::ElectricalSystemScopes() )
            {
                PG message;
                updaterFunction( message, scope, instance );
                EHDUReporter::SendHVSystemPG( message, scope );
            }
        }
    }

    template<typename PG, typename I, typename J>
    void UpdateAndSendSubInstanceHVMessage( Updater::SubInstanceUpdaterFunction<PG, I, J> updaterFunction, I instance, J subInstance )
    {
        if ( updaterFunction != nullptr )
        {
            for ( const auto& scope : ElectricalSystemLookup::ElectricalSystemScopes() )
            {
                PG message;
                updaterFunction( message, instance, subInstance );
                EHDUReporter::SendHVSystemPG( message, scope );
            }
        }
    }

    template<typename T>
    T CalculateEngineEquivalentRPM( T jetShaftRPM, XCTypes::TransmissionGear shaftEngagement, HJTypes::PropulsionLineLocation location )
    {
        HJTypes::RatioHigh ratio;

        if ( shaftEngagement == XCTypes::TransmissionGear::Reverse )
        {
            ratio = ESIUControlInterfaceParameters::GearboxBackflushRatio( location );
        }
        else if ( shaftEngagement == XCTypes::TransmissionGear::Neutral )
        {
            ratio = HJTypes::RatioHigh::FromConstant( 0 );
        }
        else
        {
            ratio = ESIUControlInterfaceParameters::GearboxDriveRatio( location );
        }

        const auto equivalentEngineRPM = Convert::MultiplyByRatio( jetShaftRPM, ratio, true );

        // fall back to jet shaft RPM if the gearbox ratio is not fitted or out of range
        return IsInRange( equivalentEngineRPM ) ?
            ToNumericXCType<T>( equivalentEngineRPM ) :
            ToNumericXCType<T>( jetShaftRPM );
    }

    XCTypes::ShoreChargingPlugState PlugState( ChargeControllerManager::InletStatusFlags inletStatus )
    {
        if ( inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugConnected ) )
        {
            if ( inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugLocked ) )
            {
                return XCTypes::ShoreChargingPlugState::PlugConnectedAndLocked;
            }
            else if ( inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugLockInProgress ) )
            {
                return XCTypes::ShoreChargingPlugState::PlugConnectedAndLockInProgress;
            }
            else
            {
                return XCTypes::ShoreChargingPlugState::PlugConnected;
            }
        }
        else if ( inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugNotPresent ) )
        {
            return XCTypes::ShoreChargingPlugState::PlugNotConnected;
        }
        else
        {
            return XCTypes::ShoreChargingPlugState::Invalid;
        }
    }

    void UpdateHybridPowertrainStatus( XCProtocol::HybridPowertrainStatus& message, HJTypes::PropulsionLineLocation location )
    {
        // This message has no dependency on third-party model, so has been implemented in the common namespace

        auto& avxModel = ESIUControlInterfaceModelManager::Instance().SystemModel();
        auto* ppropulsionLine = avxModel.FindPropulsionLine( location );

        if ( _updater.pUpdateElectricPropulsionStatus != nullptr )
        {
            _updater.pUpdateElectricPropulsionStatus( message, location );
        }

        if ( ppropulsionLine != nullptr )
        {
            auto& shaftEngagementSource = ppropulsionLine->ControlShaftEngagementFeedback();
            auto shaftEngagement = ToTransmissionGear( shaftEngagementSource.Value( HJTypes::GearboxState::Unknown ) );
            message.ShaftEngagement = shaftEngagement;

            // Must be kept aligned with the SDU implementation (http://hamctl/trac/ticket/10574).
            // In *any* gearbox state other than Backflush apply the Drive ratio. If we're in Neutral but the shaft is
            // turning (e.g. due to trailing) we still should display a non-zero number for feedback.
            const auto shaftEngagementForFeedback = ( shaftEngagement == XCTypes::TransmissionGear::Reverse ) ?
                XCTypes::TransmissionGear::Reverse :
                XCTypes::TransmissionGear::Drive;
            const auto& jetShaftRPM = ppropulsionLine->IndicationJetShaftSpeedFeedback().Value( HJTypes::RPM::NotFitted );
            message.PropulsionLineRPM = CalculateEngineEquivalentRPM(
                ToNumericXCType<XCTypes::RPMBipolar>( jetShaftRPM ),
                shaftEngagementForFeedback,
                location );

            auto powerMode = ppropulsionLine->PowerMode().Value( AVX3Types::PropulsionLinePowerMode::Invalid );
            message.PowerMode = ToPropulsionLinePowerMode( powerMode );

            const auto& zeroThrustStop = ppropulsionLine->ZeroThrustElectricStopIsActive();
            if ( !zeroThrustStop.IsDysfunctional() )
            {
                message.ZeroThrustElectricStopStatus = zeroThrustStop.Value( true ) ?
                    XCTypes::Discrete::On : XCTypes::Discrete::Off;
            }
            else
            {
                message.ZeroThrustElectricStopStatus = XCTypes::Discrete::NotFitted;
            }

            auto upcomingEvent = ppropulsionLine->UpcomingEvent().Value( AVX3Types::PropulsionLineEvent::None );
            auto eventCountdown = ppropulsionLine->UpcomingEventCountdown().Value( HJTypes::TimeIntervalShorter::Error );

            message.ZeroThrustElectricStopTimeout = XCTypes::TimeIntervalShort::NotFitted;
            message.EngineStopTimeout = XCTypes::TimeIntervalShort::NotFitted;

            if ( IsInRange( eventCountdown ) )
            {
                if ( upcomingEvent == AVX3Types::PropulsionLineEvent::ZeroThrustElectricStop )
                {
                    message.ZeroThrustElectricStopTimeout = ToNumericXCType<XCTypes::TimeIntervalShort>( eventCountdown );
                }
                else if ( upcomingEvent == AVX3Types::PropulsionLineEvent::EngineStop )
                {
                    message.EngineStopTimeout = ToNumericXCType<XCTypes::TimeIntervalShort>( eventCountdown );
                }
            }
        }
    }

    void UpdateHybridPowertrainModeLimits( XCProtocol::HybridPowertrainModeLimits& message, HJTypes::PropulsionLineLocation location )
    {
        auto& avxModel = ESIUControlInterfaceModelManager::Instance().SystemModel();
        auto* propulsionOutputController = avxModel.FindPropulsionOutputController( location );

        if ( propulsionOutputController != nullptr )
        {
            auto toEngineEqRPM = [&]( const Source<HJTypes::RPM>& limitSource )
            {
                HJTypes::RPM engineEq = CalculateEngineEquivalentRPM( limitSource.Value( HJTypes::RPM::NotFitted ),
                                                                      XCTypes::TransmissionGear::Drive,
                                                                      location );
                return ToNumericXCType<XCTypes::RPM>( engineEq );
            };

            message.MaximumElectricRPM = toEngineEqRPM( propulsionOutputController->HybridMaximumElectricRPM() );
            message.MaximumDieselRPM = toEngineEqRPM( propulsionOutputController->HybridMaximumDieselRPM() );
            message.MaximumGenerationRPM = toEngineEqRPM( propulsionOutputController->HybridMaximumGenerationRPM() );
            message.MaximumBoostRPM = toEngineEqRPM( propulsionOutputController->HybridMaximumBoostRPM() );
        }
    }

    void UpdateHybridPowertrainDemand( XCProtocol::HybridPowertrainDemand& message, HJTypes::PropulsionLineLocation location )
    {
        auto& avxModel = ESIUControlInterfaceModelManager::Instance().SystemModel();
        auto* propulsionOutputController = avxModel.FindPropulsionOutputController( location );
        auto* propulsionLine = avxModel.FindPropulsionLine( location );

        _DEBUG_ASSERT_( propulsionLine != nullptr && propulsionOutputController != nullptr );
        if ( propulsionLine != nullptr && propulsionOutputController != nullptr )
        {
            auto& shaftEngagementSource = propulsionLine->ControlShaftEngagementFeedback();
            auto shaftEngagement = ToTransmissionGear( shaftEngagementSource.Value( HJTypes::GearboxState::Unknown ) );

            auto rpmOutput = propulsionOutputController->ControlResponseRPMOutput().Value( HJTypes::RPM::NotFitted );
            auto engineEqRPM = CalculateEngineEquivalentRPM( rpmOutput, shaftEngagement, location );
            message.PropulsionLineRPM = ToNumericXCType<XCTypes::RPM>( engineEqRPM );
        }
    }

    void UpdateHybridPowertrainLimits( XCProtocol::HybridPowertrainLimits& message, HJTypes::PropulsionLineLocation location )
    {
        auto& avxModel = ESIUControlInterfaceModelManager::Instance().SystemModel();
        auto* propulsionOutputController = avxModel.FindPropulsionOutputController( location );

        _DEBUG_ASSERT_( propulsionOutputController != nullptr );
        if ( propulsionOutputController != nullptr )
        {
            auto idleRPM = CalculateEngineEquivalentRPM( propulsionOutputController->IdleRPM().Value( HJTypes::RPM::NotFitted ),
                                                         XCTypes::TransmissionGear::Drive,
                                                         location );
            auto maximumRPM = CalculateEngineEquivalentRPM( propulsionOutputController->MaximumRPM().Value( HJTypes::RPM::NotFitted ),
                                                            XCTypes::TransmissionGear::Drive,
                                                            location );
            auto maximumGenerationPowerPoint = CalculateEngineEquivalentRPM( propulsionOutputController->MaximumGenerationPowerRPM().Value( HJTypes::RPM::NotFitted ),
                                                                             XCTypes::TransmissionGear::Drive,
                                                                             location );

            message.IdleRPM = ToNumericXCType<XCTypes::RPM>( idleRPM );
            message.MaximumRPM = ToNumericXCType<XCTypes::RPM>( maximumRPM );
            message.MaximumGenerationPowerPoint = ToNumericXCType<XCTypes::RPM>( maximumGenerationPowerPoint );
        }
    }

    // This iterator lives here as we determine the shore charging status directly from the ChargeControllerManager
    // so it makes sense to do the same for iterating the inlets.
    Updater::InstanceIterator<XCTypes::ShoreChargingInlet> IterateChargingInlets()
    {
        // PENDING: Place-holder, returning a single shore charging inlet.
        return MakeRangeCounted( XCTypes::ShoreChargingInlet::FromConstant( 1 ), 1 );
    }

    void UpdateHighVoltagePowerSystemStatus( HamJet::Protocols::XCProtocol::HighVoltagePowerSystemStatus& message )
    {
        message.StartStopStatus = XCTypes::ElectricalSystemStartStopStatus::NotFitted;
        if ( ElectricalSystemDirector::Exists() )
        {
            const auto& electricalSystemManager = ElectricalSystemDirector::Instance();
            message.StartStopStatus = ToElectricalSystemStartStopStatus( electricalSystemManager.StartStopStatus() );
            message.PowerMode = ToElectricalSystemPowerMode( electricalSystemManager.ElectricalSystemPowerModeFeedback() );
            message.ResetIsRequired = electricalSystemManager.SystemResetIsRequired() ||
                                      EthernetMuxManager::AnyPeerSystemResetIsRequired();
        }
    }

    void UpdateShoreChargingInletStatus( XCProtocol::ShoreChargingInletStatus& message, XCTypes::ShoreChargingInlet inlet )
    {
        using InletStatusFlags = Flags16<HJTypes::ShoreChargingInletStatusFlagID>;

        message.Inlet = inlet;

        if ( ChargeControllerDirector::Exists() && IsInRange( inlet ) )
        {
            const auto& chargeControllerManager = ChargeControllerDirector::Instance();

            const uint32_t inletIndex = inlet.BaseValue() - 1;
            message.PlugState = PlugState( chargeControllerManager.InletStatus( inletIndex ) );
            message.ChargeState = ToShoreChargingChargeState( chargeControllerManager.ChargeState( inletIndex ) );

            const auto disconnectorState = ToDiscrete( chargeControllerManager.DisconnectorState( inletIndex ) );
            // PENDING - The CCL only reports one disconnecter state!
            message.HighSideDisconnectorState = disconnectorState;
            message.LowSideDisconnectorState = disconnectorState;

            // PENDING: CCL doesn't report fuse states, and for Fullers there aren't any shore-charging fuses!
            message.HighSideFuseState = XCTypes::Discrete::NotFitted;
            message.LowSideFuseState = XCTypes::Discrete::NotFitted;

            // High-level Faults:
            message.Faults = chargeControllerManager.FaultSummary( inletIndex ).Value();
        }
    }

    void UpdateShoreChargingSystemStatus( XCProtocol::ShoreChargingSystemStatus& message )
    {
        if ( EnergyStorageSystemDirector::Exists() && ChargeControllerDirector::Exists() )
        {
            const auto& ess = EnergyStorageSystemDirector::Instance();
            const auto& chargeControllerManager = ChargeControllerDirector::Instance();

            const auto inletStatus = chargeControllerManager.InletStatus();

            // Online whenever a plug is connected, else Offline
            // PENDING - Confirm with Marilyn that this is the desired behaviour
            if ( inletStatus.Contains( HJTypes::ShoreChargingInletStatusFlagID::PlugConnected ) )
            {
                message.Status = XCTypes::OperationalStatus::Online;
            }
            else
            {
                message.Status = XCTypes::OperationalStatus::Offline;
            }

            static constexpr HJTypes::ShoreChargingInletStatusFlagID inletFaultFlags[] = {
                HJTypes::ShoreChargingInletStatusFlagID::CommsFault,
                HJTypes::ShoreChargingInletStatusFlagID::LockFault,
                HJTypes::ShoreChargingInletStatusFlagID::PlugFault
            };
            message.HasFault = inletStatus.ContainsAny( inletFaultFlags );
            message.ChargeTimeRemaining = ( chargeControllerManager.ChargingIsInProgress() ) ?
                                          ToNumericXCType<XCTypes::TimeIntervalCoarse>( ess.TimeToFullCharge() ) :
                                          XCTypes::TimeIntervalCoarse::NotFitted;

            // PENDING - Where do we get this from?
            message.TargetStateOfCharge = XCTypes::PercentageShort::NotFitted;
            message.ChargePermissionIsGranted = chargeControllerManager.ChargePermissionIsGranted();
        }
    }

    void UpdateChargingInletElectricalStatus( XCProtocol::ShoreChargingInletElectricalStatus& message, XCTypes::ShoreChargingInlet inlet )
    {
        message.Inlet = inlet;
        if ( ChargeControllerDirector::Exists() && IsInRange( inlet ) )
        {
            const auto& chargeControllerManager = ChargeControllerDirector::Instance();
            const uint32_t inletIndex = inlet.BaseValue() - 1;
            const auto quantities = chargeControllerManager.ChargeQuantities( inletIndex );
            message.Voltage = ToNumericXCType<XCTypes::Voltage>( quantities.Voltage );
            message.Current = ToNumericXCType<XCTypes::CurrentBipolarUltraHigh>( quantities.Current );
            message.Power = ToNumericXCType<XCTypes::PowerBipolar>( quantities.Power );
        }
    }

    void UpdateChargingInletTemperatureStatus( XCProtocol::ShoreChargingInletTemperatureStatus& message, XCTypes::ShoreChargingInlet inlet )
    {
        message.Inlet = inlet;
        if ( ChargeControllerDirector::Exists() && IsInRange( inlet ) )
        {
            const auto& chargeControllerManager = ChargeControllerDirector::Instance();
            const uint32_t inletIndex = inlet.BaseValue() - 1;
            const auto temperatures = chargeControllerManager.TemperatureMeasurements( inletIndex );
            message.HighSideInletTemperature = ToNumericXCType<XCTypes::Temperature>( temperatures.DCInletHighSide );
            message.LowSideInletTemperature = ToNumericXCType<XCTypes::Temperature>( temperatures.DCInletLowSide );
        }
    }

    void UpdateBatteryStringGroupStatus( XCProtocol::BatteryStringGroupStatus& message, XCTypes::BatteryStringGroup batteryStringGroup )
    {
        message.BatteryStringGroup = batteryStringGroup;

        ECSBatteryStringGroupStatus ecsStatus = {};
        if ( _updater.pUpdateECSBatteryStringGroupStatus != nullptr )
        {
            _updater.pUpdateECSBatteryStringGroupStatus( ecsStatus, batteryStringGroup );
        }

        ESSBatteryStringGroupStatus essStatus = {};
        if ( _updater.pUpdateESSBatteryStringGroupStatus != nullptr )
        {
            _updater.pUpdateESSBatteryStringGroupStatus( essStatus, batteryStringGroup );
        }

        message.Status = ecsStatus.Status;
        message.HasFault = ecsStatus.HasFault || essStatus.HasFault;
        message.InLocal = ecsStatus.InLocal || essStatus.InLocal;
        message.BatteryBusVoltage = ecsStatus.BusVoltage;
        message.Power = ecsStatus.Power;
        message.Current = ecsStatus.Current;
    }

    void UpdateBatterySystemStatus( XCProtocol::BatterySystemStatus& message )
    {
        // Defer to the ESS Update function to update most of the fields
        if ( _updater.pUpdateBatterySystemStatus != nullptr )
        {
            _updater.pUpdateBatterySystemStatus( message );
        }

        // .. but we need to fold in a little information from the ECS
        ECSBatterySystemStatus ecsStatus = {};
        if ( _updater.pUpdateECSBatterySystemStatus != nullptr )
        {
            _updater.pUpdateECSBatterySystemStatus( ecsStatus );
        }

        message.Status = ToOperationalStatus( HJTypes::Utilities::CombinedStatus( ToOperationalStatus( message.Status ), ecsStatus.OperationalStatus ) );
        message.HasFault = message.HasFault || ecsStatus.HasFault;
        message.InLocal = message.InLocal || ecsStatus.InLocal;
    }

    void SendHybridPowertrainStatus()
    {
        ForEachPropulsionLine(
            []( HJTypes::PropulsionLineLocation pline )
        {
            // No dependency on 3rd party model, so we populate message with generic function.
            UpdateAndSendPLineMessage<XCProtocol::HybridPowertrainStatus>( UpdateHybridPowertrainStatus, pline );
        } );
    }

    void SendHybridPowertrainModeLimits()
    {
        ForEachPropulsionLine(
            []( HJTypes::PropulsionLineLocation pline )
        {
            // No dependency on 3rd party model, so we populate message with generic function.
            UpdateAndSendPLineMessage<XCProtocol::HybridPowertrainModeLimits>( UpdateHybridPowertrainModeLimits, pline );
        } );
    }

    void SendHybridPowertrainDemand()
    {
        ForEachPropulsionLine(
            []( HJTypes::PropulsionLineLocation pline )
        {
            // No dependency on 3rd party model, so we populate message with generic function.
            UpdateAndSendPLineMessage<XCProtocol::HybridPowertrainDemand>( UpdateHybridPowertrainDemand, pline );
        } );
    }

    void SendHybridPowertrainLimits()
    {
        ForEachPropulsionLine(
            []( HJTypes::PropulsionLineLocation pline )
        {
            // No dependency on 3rd party model, so we populate message with generic function.
            UpdateAndSendPLineMessage<XCProtocol::HybridPowertrainLimits>( UpdateHybridPowertrainLimits, pline );
        } );
    }

    void SendGensetElectricMachineStatus()
    {
        ForEachInstance<XCTypes::Genset>( _updater.pIterateGensets,
                                          []( XCTypes::Genset genset )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::GensetElectricMachineStatus, XCTypes::Genset>( _updater.pUpdateGensetElectricMachineStatus, genset );
        } );
    }

    void SendGensetEngineStatus()
    {
        ForEachInstance<XCTypes::Genset>( _updater.pIterateGensets,
                                          []( XCTypes::Genset genset )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::GensetEngineStatus, XCTypes::Genset>( _updater.pUpdateGensetEngineStatus, genset );
        } );
    }

    void SendGensetStatus()
    {
        ForEachInstance<XCTypes::Genset>( _updater.pIterateGensets,
                                          []( XCTypes::Genset genset )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::GensetStatus, XCTypes::Genset>( _updater.pUpdateGensetStatus, genset );
        } );
    }

    void SendGensetConverterStatus()
    {
        static const auto send = []( XCTypes::Genset genset, XCTypes::ElectricConverter converter )
        {
            UpdateAndSendSubInstanceHVMessage( _updater.pUpdateGensetElectricConverterStatus, genset, converter );
        };

        ForEachInstance<XCTypes::Genset>( _updater.pIterateGensets,
                                          []( XCTypes::Genset genset )
        {
            ForEachSubInstance<XCTypes::Genset, XCTypes::ElectricConverter>( _updater.pIterateGensetConverters, genset, send );
        } );
    }

    void SendHouseLoadStatus()
    {
        ForEachInstance<XCTypes::HouseLoad>( _updater.pIterateHouseLoads,
                                             []( XCTypes::HouseLoad houseLoad )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::HouseLoadStatus, XCTypes::HouseLoad>( _updater.pUpdateHouseLoadStatus, houseLoad );
        } );
    }

    void SendHouseLoadTransformerStatus()
    {
        ForEachInstance<XCTypes::HouseLoad>( _updater.pIterateHouseLoads,
                                             []( XCTypes::HouseLoad houseLoad )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::HouseLoadTransformerStatus, XCTypes::HouseLoad>( _updater.pUpdateHouseLoadTransformerStatus, houseLoad );
        } );
    }

    void SendHouseLoadFeedback()
    {
        ForEachInstance<XCTypes::HouseLoad>( _updater.pIterateHouseLoads,
                                             []( XCTypes::HouseLoad houseLoad )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::HouseLoadFeedback, XCTypes::HouseLoad>( _updater.pUpdateHouseLoadFeedback, houseLoad );
        } );
    }

    void SendHouseInverterStatus()
    {
        static const auto send = []( XCTypes::HouseLoad houseLoad, XCTypes::ElectricConverter converter )
        {
            UpdateAndSendSubInstanceHVMessage( _updater.pUpdateHouseConverterStatus, houseLoad, converter );
        };

        ForEachInstance<XCTypes::HouseLoad>( _updater.pIterateHouseLoads,
                                             []( XCTypes::HouseLoad houseLoad )
        {
            ForEachSubInstance<XCTypes::HouseLoad, XCTypes::ElectricConverter>( _updater.pIterateHouseConverters, houseLoad, send );
        } );
    }

    void SendPropulsionInverterStatus()
    {
        static const auto send = []( HJTypes::PropulsionLineLocation pline, XCTypes::ElectricConverter converter )
        {
            UpdateAndSendPLineInstanceMessage( _updater.pUpdatePropulsionInverterStatus, pline, converter );
        };

        ForEachPropulsionLine( []( HJTypes::PropulsionLineLocation pline )
        {
            ForEachSubInstance<HJTypes::PropulsionLineLocation, XCTypes::ElectricConverter>( _updater.pIteratePropulsionInverters, pline, send );
        } );
    }

    void SendElectricMachineStatus()
    {
        ForEachPropulsionLine(
            []( HJTypes::PropulsionLineLocation pline )
        {
            UpdateAndSendPLineMessage<XCProtocol::ElectricMachineStatus>( _updater.pUpdateElectricMachineStatus, pline );
        } );
    }

    void SendElectricMachineTemperatures()
    {
        ForEachPropulsionLine(
            []( HJTypes::PropulsionLineLocation pline )
        {
            UpdateAndSendPLineMessage<XCProtocol::ElectricMachineTemperatures>( _updater.pUpdateElectricMachineTemperatures, pline );
        } );
    }

    void SendElectricMachineFeedback()
    {
        ForEachPropulsionLine(
            []( HJTypes::PropulsionLineLocation pline )
        {
            UpdateAndSendPLineMessage<XCProtocol::ElectricMachineFeedback>( _updater.pUpdateElectricMachineFeedback, pline );
        } );
    }

    void SendDCLinkStatus()
    {
        UpdateAndSendHVMessage<XCProtocol::DCLinkStatus>( _updater.pUpdateDCLinkStatus );
    }

    void SendHighVoltagePowerSystemStatus()
    {
        UpdateAndSendHVMessage( UpdateHighVoltagePowerSystemStatus );
    }

    void SendShoreChargingSystemStatus()
    {
        UpdateAndSendHVMessage( UpdateShoreChargingSystemStatus );
    }

    void SendShoreChargingInletStatus()
    {
        ForEachInstance<XCTypes::ShoreChargingInlet>( IterateChargingInlets,
                                                      []( XCTypes::ShoreChargingInlet inlet )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::ShoreChargingInletStatus>( UpdateShoreChargingInletStatus, inlet );
        } );
    }

    void SendShoreChargingInletElectricalStatus()
    {
        ForEachInstance<XCTypes::ShoreChargingInlet>( IterateChargingInlets,
                                                      []( XCTypes::ShoreChargingInlet inlet )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::ShoreChargingInletElectricalStatus>( UpdateChargingInletElectricalStatus, inlet );
        } );
    }

    void SendShoreChargingInletTemperatureStatus()
    {
        ForEachInstance<XCTypes::ShoreChargingInlet>( IterateChargingInlets,
                                                      []( XCTypes::ShoreChargingInlet inlet )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::ShoreChargingInletTemperatureStatus>( UpdateChargingInletTemperatureStatus, inlet );
        } );
    }

    void SendBatteryConverterStatus()
    {
        ForEachInstance<XCTypes::ElectricConverter>( _updater.pIterateBatteryConverters,
                                                     []( XCTypes::ElectricConverter batteryConverter )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::ElectricConverterStatus, XCTypes::ElectricConverter>( _updater.pUpdateBatteryConverterStatus, batteryConverter );
        } );
    }

    void SendBatteryStringGroupStatus()
    {
        ForEachInstance<XCTypes::BatteryStringGroup>( _updater.pIterateBatteryStringGroups,
                                                     []( XCTypes::BatteryStringGroup batteryStringGroup )
        {
            UpdateAndSendInstanceHVMessage<XCProtocol::BatteryStringGroupStatus, XCTypes::BatteryStringGroup>( UpdateBatteryStringGroupStatus, batteryStringGroup );
        } );
    }

    void SendBatteryStringGroupFilterStatus()
    {
        ForEachInstance<XCTypes::BatteryStringGroup>( _updater.pIterateBatteryStringGroups,
                                                     []( XCTypes::BatteryStringGroup batteryStringGroup )
        {
            UpdateAndSendInstanceHVMessage( _updater.pUpdateBatteryStringGroupFilterStatus, batteryStringGroup );
        } );
    }

    void SendBatterySystemStatus()
    {
        UpdateAndSendHVMessage( UpdateBatterySystemStatus );
        UpdateAndSendHVMessage( _updater.pUpdateBatterySystemPowerStatus );
        UpdateAndSendHVMessage( _updater.pUpdateBatterySystemEnvironmentStatus );
    }

    void SendBatteryStringStatus()
    {
        ForEachInstance<XCTypes::BatteryString>( _updater.pIterateBatteryStrings,
                                                      []( XCTypes::BatteryString string )
        {
            UpdateAndSendInstanceHVMessage( _updater.pUpdateBatteryStringStatus, string );
        } );
    }

    void SendBatteryStringElectricalStatus()
    {
        ForEachInstance<XCTypes::BatteryString>( _updater.pIterateBatteryStrings,
                                                 []( XCTypes::BatteryString string )
        {
            UpdateAndSendInstanceHVMessage( _updater.pUpdateBatteryStringElectricalStatus, string );
        } );
    }

    void SendBatteryCellVoltages()
    {
        ForEachInstance<XCTypes::BatteryString>( _updater.pIterateBatteryStrings,
                                                 []( XCTypes::BatteryString string )
        {
            UpdateAndSendInstanceHVMessage( _updater.pUpdateBatteryCellVoltages, string );
        } );
    }

    void SendBatteryCellStatus()
    {
        ForEachInstance<XCTypes::BatteryString>( _updater.pIterateBatteryStrings,
        []( XCTypes::BatteryString string )
        {
            UpdateAndSendInstanceHVMessage( _updater.pUpdateBatteryCellStatus, string );
        } );
    }

    void SendBatteryCellTemperatures()
    {
        ForEachInstance<XCTypes::BatteryString>( _updater.pIterateBatteryStrings,
                                                 []( XCTypes::BatteryString string )
                                                 {
                                                     UpdateAndSendInstanceHVMessage( _updater.pUpdateBatteryCellTemperatures, string );
                                                 } );
    }

    void SendBatteryStackStatus()
    {
        ForEachInstance<XCTypes::BatteryStack>( _updater.pIterateBatteryStacks,
                                                []( XCTypes::BatteryStack stack )
        {
            UpdateAndSendInstanceHVMessage( _updater.pUpdateBatteryStackStatus, stack );
        } );
    }
}

void EHDUReporter::HandleNewParametersLoaded()
{
    _updater = {};

    const auto esiType = ESIUControlInterfaceParameters::ElectricalSystemInterfaceType();
    if ( esiType == HJTypes::ElectricalSystemInterfaceType::DanfossEditronControlSystem )
    {
        _updater.pIterateGensets = DanfossEHDUUpdater::IterateGensets;
        _updater.pUpdateGensetElectricMachineStatus = DanfossEHDUUpdater::UpdateGensetElectricMachineStatus;
        _updater.pUpdateGensetEngineStatus = DanfossEHDUUpdater::UpdateGensetEngineStatus;
        _updater.pUpdateGensetStatus = DanfossEHDUUpdater::UpdateGensetStatus;

        _updater.pIterateGensetConverters = DanfossEHDUUpdater::IterateGensetConverters;
        _updater.pUpdateGensetElectricConverterStatus = DanfossEHDUUpdater::UpdateGensetConverterStatus;

        _updater.pIterateHouseLoads = DanfossEHDUUpdater::IterateHouseLoads;
        _updater.pUpdateHouseLoadStatus = DanfossEHDUUpdater::UpdateHouseLoadStatus;
        _updater.pUpdateHouseLoadTransformerStatus = DanfossEHDUUpdater::UpdateHouseLoadTransformerStatus;
        _updater.pUpdateHouseLoadFeedback = DanfossEHDUUpdater::UpdateHouseLoadFeedback;

        _updater.pIterateHouseConverters = DanfossEHDUUpdater::IterateHouseConverters;
        _updater.pUpdateHouseConverterStatus = DanfossEHDUUpdater::UpdateHouseLoadConverterStatus;

        _updater.pIteratePropulsionInverters = DanfossEHDUUpdater::IteratePropulsionInverters;
        _updater.pUpdatePropulsionInverterStatus = DanfossEHDUUpdater::UpdatePropulsionInverterStatus;

        _updater.pUpdateElectricMachineStatus = DanfossEHDUUpdater::UpdateElectricMachineStatus;
        _updater.pUpdateElectricMachineTemperatures = DanfossEHDUUpdater::UpdateElectricMachineTemperatures;
        _updater.pUpdateElectricMachineFeedback = DanfossEHDUUpdater::UpdateElectricMachineFeedback;
        _updater.pUpdateElectricPropulsionStatus  = DanfossEHDUUpdater::UpdateElectricPropulsionStatus;

        _updater.pUpdateDCLinkStatus = DanfossEHDUUpdater::UpdateDCLinkStatus;

        _updater.pIterateBatteryConverters = DanfossEHDUUpdater::IterateBatteryConverters;
        _updater.pUpdateBatteryConverterStatus = DanfossEHDUUpdater::UpdateBatteryConverterStatus;

        _updater.pIterateBatteryStringGroups = DanfossEHDUUpdater::IterateBatteryStringGroups;
        _updater.pUpdateECSBatteryStringGroupStatus = DanfossEHDUUpdater::UpdateBatteryStringGroupStatus;
        _updater.pUpdateECSBatterySystemStatus = DanfossEHDUUpdater::UpdateBatterySystemStatus;
        _updater.pUpdateBatteryStringGroupFilterStatus = DanfossEHDUUpdater::UpdateBatteryStringGroupFilterStatus;
    }
    else if ( esiType == HJTypes::ElectricalSystemInterfaceType::HJECS )
    {
        _updater.pUpdateDCLinkStatus = HJECSEHDUUpdater::UpdateDCLinkStatus;
    }

    const auto essType = ESIUControlInterfaceParameters::EnergyStorageSystemInterfaceType();
    if ( essType == HJTypes::EnergyStorageSystemInterfaceType::Corvus )
    {
        _updater.pUpdateBatterySystemStatus = CorvusEHDUUpdater::UpdateBatterySystemStatus;
        _updater.pUpdateBatterySystemPowerStatus = CorvusEHDUUpdater::UpdateBatterySystemPowerStatus;
        _updater.pUpdateBatterySystemEnvironmentStatus = CorvusEHDUUpdater::UpdateBatterySystemEnvironmentStatus;

        _updater.pUpdateESSBatteryStringGroupStatus = CorvusEHDUUpdater::UpdateBatteryStringGroupStatus;

        _updater.pIterateBatteryStrings = CorvusEHDUUpdater::IterateBatteryStrings;
        _updater.pUpdateBatteryStringStatus = CorvusEHDUUpdater::UpdateBatteryStringStatus;
        _updater.pUpdateBatteryStringElectricalStatus = CorvusEHDUUpdater::UpdateBatteryStringElectricalStatus;
        _updater.pUpdateBatteryCellVoltages = CorvusEHDUUpdater::UpdateBatteryCellVoltages;
        _updater.pUpdateBatteryCellStatus = CorvusEHDUUpdater::UpdateBatteryCellStatus;
        _updater.pUpdateBatteryCellTemperatures = CorvusEHDUUpdater::UpdateBatteryCellTemperatures;

        _updater.pIterateBatteryStacks = CorvusEHDUUpdater::IterateBatteryStacks;
        _updater.pUpdateBatteryStackStatus = CorvusEHDUUpdater::UpdateBatteryStackStatus;
    }
}

void EHDUReporter::Tick()
{
    if ( !ESIUControlInterface::NodeRecordExists() ||
         !ESIUControlInterface::Configuration().EHDUInterfaceIsFitted ||
         ( _networkReference == Network::NoNetwork ) ||
         !SystemModelManager::Exists() )
    {
        return;
    }

    // Tick() is called at 100ms interval.
    // counter is used for scheduling messages which occur at slower intervals than this
    static uint32_t counter = 0;

    if ( counter % 2 == 0 )
    {
        // On even ticks we send each of these "high-rate" messages. Note that due to the limited size of the BusPort's
        // send queue, we cannot enqueue more than approximately 10 frames at once. To avoid this issue we manually spread the
        // enqueued frames out amongst the available ticks.

        // These PGs are sent at low rate or on-change.
        SendHybridPowertrainStatus();
        SendHybridPowertrainModeLimits();
        SendHybridPowertrainDemand();
        SendHybridPowertrainLimits();

        switch ( ( counter / 2 ) % 10 )
        {
            case 0:
                SendGensetElectricMachineStatus();
                SendGensetEngineStatus();
                SendGensetStatus();
                break;
            case 1:
                SendGensetConverterStatus();
                break;
            case 2:
                SendHouseLoadStatus();
                SendHouseLoadTransformerStatus();
                SendHouseLoadFeedback();
                SendHouseInverterStatus();
                break;
            case 3:
                SendElectricMachineTemperatures();
                SendElectricMachineStatus();
                SendElectricMachineFeedback();
                break;
            case 4:
                SendPropulsionInverterStatus();
                SendDCLinkStatus();
                SendHighVoltagePowerSystemStatus();
                break;
            case 5:
                SendBatterySystemStatus();
                break;
            case 6:
                SendShoreChargingSystemStatus();
                SendShoreChargingInletStatus();
                SendShoreChargingInletElectricalStatus();
                SendShoreChargingInletTemperatureStatus();
                break;
            default:
                // Send nothing
                break;
        }
    }
    else
    {
        // On odd ticks we send these messages, for which we send more instances of the message, e.g., for each battery string.
        // On F2569 we have 12x battery strings, so we get up to 12 PGs sent on each tick.
        switch ( ( counter / 2 ) % 10 )
        {
            case 0:
                SendBatteryStringGroupStatus();
                break;
            case 1:
                SendBatteryStringGroupFilterStatus();
                break;
            case 2:
                SendBatteryConverterStatus();
                break;
            case 3:
                SendBatteryStringStatus();
                break;
            case 4:
                SendBatteryCellStatus();
                break;
            case 5:
                SendBatteryCellVoltages();
                break;
            case 6:
                SendBatteryCellTemperatures();
                break;
            case 7:
                SendBatteryStackStatus();
                break;
            case 9:
                SendBatteryStringElectricalStatus();
                break;
            default:
                // Send nothing
                break;
        }
    }

    counter++;
}

void EHDUReporter::SendPropulsionLinePG( BaseProtocol::IParameterGroup& pg, HJTypes::PropulsionLineLocation pline )
{
    XCTypes::Address propulsionAddress = ESIUAddressManager::GetElectricPropulsionAddress( pline );

    if ( ( propulsionAddress != XCTypes::Address::Null ) &&
         ( _networkReference != Network::NoNetwork ) )
    {
        Network::NetworkService::SendFrom( &pg,
                                           static_cast<ISO11783Protocol::Address>( propulsionAddress.BaseValue() ),
                                           _networkReference,
                                           ISO11783Protocol::AddressGlobal );
    }
}

void EHDUReporter::SendPropulsionLinePGOnChange( RateLimitedSender& sender,
                                                 bool changed,
                                                 BaseProtocol::IParameterGroup& pg,
                                                 HJTypes::PropulsionLineLocation pline )
{
    XCTypes::Address propulsionAddress = ESIUAddressManager::GetElectricPropulsionAddress( pline );

    if ( ( propulsionAddress != XCTypes::Address::Null ) &&
         ( _networkReference != Network::NoNetwork ) )
    {
        sender.SendFrom( &pg,
                         static_cast<ISO11783Protocol::Address>( propulsionAddress.BaseValue() ),
                         changed,
                         _networkReference,
                         ISO11783Protocol::AddressGlobal );
    }
}

void EHDUReporter::SendHVSystemPG( BaseProtocol::IParameterGroup& pg, HamJet::Types::HJTypes::ElectricalSystemScope scope )
{
    const XCTypes::Address hvSystemAddress = ESIUAddressManager::GetHVPowerSystemAddress( scope );

    if ( ( hvSystemAddress != XCTypes::Address::Null ) &&
            ( _networkReference != Network::NoNetwork ) )
    {
        Network::NetworkService::SendFrom( &pg,
                                            static_cast<ISO11783Protocol::Address>( hvSystemAddress.BaseValue() ),
                                            _networkReference,
                                            ISO11783Protocol::AddressGlobal );
    }
}
