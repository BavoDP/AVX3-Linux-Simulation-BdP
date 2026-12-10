
#include "DanfossEHDUUpdater.h"

#include "DanfossECSModelManager.h"
#include "XCPTypeConvert.h"
#include "ElectricalSystemSubCode.h"
#include "HJTypes/Convert.h"
#include "ThresholdBasedMonitor.h"
#include "ElectricMachineManager.h"
#include "ESIUControlInterfaceParameters.h"
#include "ESIUAddressManager.h"
#include "EHDUReporter.h"
#include "ElectricalSystemDirector.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Models::System;

using HamJet::Types::AVX3Types::ElectricalSystemErrorID;
using HamJet::Types::XCTypes::MonitoredStatus;

namespace
{
    const DanfossECS::ElectricPropulsionLine* FindElectricPropulsionLine( HJTypes::PropulsionLineLocation location )
    {
        return DanfossECSModelManager::Instance().SystemModel().FindElectricPropulsionLine( location );
    }

    const DanfossECS::Genset* FindGenset( XCTypes::Genset genset )
    {
        if ( genset == XCTypes::Genset::FromConstant( 1 ) )
        {
            // PENDING - We only currently support a single Genset per Electrical System
            return DanfossECSModelManager::Instance().SystemModel().Genset();
        }
        return nullptr;
    }

    const DanfossECS::GensetInverter* FindGensetInverter( XCTypes::Genset genset, XCTypes::ElectricConverter converter )
    {
        const auto* pgenset = FindGenset( genset );
        if ( ( pgenset == nullptr ) || !IsInRange( converter ) )
        {
            return nullptr;
        }
        return pgenset->Inverters().ItemIfExists( converter.BaseValue() - 1 );
    }

    const DanfossECS::Inverter* FindPropulsionInverter( HJTypes::PropulsionLineLocation location, XCTypes::ElectricConverter converter )
    {
        const auto* ppline = FindElectricPropulsionLine( location );
        if ( ( ppline == nullptr ) || !IsInRange( converter ) )
        {
            return nullptr;
        }
        return ppline->Inverters().ItemIfExists( converter.BaseValue() - 1 );
    }

    const DanfossECS::DCDCConverter* FindBatteryConverter( XCTypes::ElectricConverter converter )
    {
        if ( !IsInRange( converter ) )
        {
            return nullptr;
        }

        const auto& ecsModel = DanfossECSModelManager::Instance().SystemModel();
        const uint32_t deviceIndex = 0;
        return ecsModel.FindDCDCConverter( HJTypes::ElectricalSystemFunction::BatteryStringGroup, converter.BaseValue() - 1, deviceIndex );
    }

    const DanfossECS::BatteryStringGroup* FindBatteryStringGroup( XCTypes::BatteryStringGroup batteryStringGroup )
    {
        if ( !IsInRange( batteryStringGroup ) )
        {
            return nullptr;
        }

        const auto& ecsModel = DanfossECSModelManager::Instance().SystemModel();
        return ecsModel.FindBatteryStringGroup( batteryStringGroup.BaseValue() - 1 );
    }

    HJTypes::InstanceLonger ElectricConverterInstance( XCTypes::ElectricConverter converter )
    {
        static_assert( HJTypes::InstanceLonger::Scale == XCTypes::ElectricConverter::Scale );
        // XCTypes is 1-based, HJTypes is 0-based
        static_assert( HJTypes::InstanceLonger::Minimum + 1 == XCTypes::ElectricConverter::Minimum );
        // Every value can fit in the Instance
        static_assert( HJTypes::InstanceLonger::Maximum >= XCTypes::ElectricConverter::Maximum - 1 );

        if ( IsInRange( converter ) )
        {
            return static_cast<HJTypes::InstanceLonger>( converter.BaseValue() - 1 );
        }
        else
        {
            return HJTypes::InstanceLonger::None;
        }
    }

    const DanfossECS::ACHouseLoad* FindHouseLoad( XCTypes::HouseLoad houseLoad )
    {
        if ( !IsInRange( houseLoad ) )
        {
            return nullptr;
        }
        return DanfossECSModelManager::Instance().SystemModel().FindACHouseLoad( houseLoad.BaseValue() - 1);
    }

    const DanfossECS::HouseInverter* FindHouseLoadInverter( XCTypes::HouseLoad houseLoad, XCTypes::ElectricConverter converter )
    {
        const auto* phouseLoad = FindHouseLoad( houseLoad );
        if ( ( phouseLoad == nullptr ) || !IsInRange( converter ) )
        {
            return nullptr;
        }
        return phouseLoad->Inverters().ItemIfExists( converter.BaseValue() - 1 );
    }

    ElectricalSystemSubCode PropulsionInverterSubCode( HJTypes::PropulsionLineLocation location, XCTypes::ElectricConverter converter )
    {
        return ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>
        (
            HJTypes::Convert::ToLocationBasedElectricalSystemScope( location ),
            ElectricConverterInstance( converter )
        );
    }

    ElectricalSystemSubCode BatteryConverterSubCode( HJTypes::ElectricalSystemScope scope, XCTypes::ElectricConverter converter )
    {
        return ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance>
        (
            scope,
            ElectricConverterInstance( converter )
        );
    }

    void PopulateElectricConverterStatus( XCProtocol::ElectricConverterStatus& message,
                                          const DanfossECS::IConverter* pconverter )
    {
        if ( pconverter != nullptr )
        {
            message.Status = ToOperationalStatus( pconverter->OperationalStatus() );
            message.HasFault = pconverter->HasFault();
            message.InLocal = pconverter->IsInLocal();
            message.DisconnectorState = XCTypes::Discrete::NotFitted;
            message.FuseState = ToDiscrete( pconverter->FuseState() );
            message.DisconnectorState = ToDiscrete( pconverter->DisconnectorState() );

            if ( pconverter->JunctionTemperature().IsNotFitted() &&
                 pconverter->BasePlateTemperature().IsNotFitted() )
            {
                // If neither Junction nor Base Plate temps are fitted, report the HighestTemp as the both
                // This is a little naughty as it could be misleading, but this only happens on Aria
                XCTypes::MonitoredTemperature inverterTemperature =
                {
                    pconverter->HighestTemperature().ValueAs<XCTypes::Temperature>(),
                    ToMonitoredStatus( pconverter->HighestTemperatureStatus() )
                };
                message.JunctionTemperature = inverterTemperature;
                message.BaseplateTemperature = inverterTemperature;
            }
            else
            {
                message.JunctionTemperature =
                {
                    pconverter->JunctionTemperature().ValueAs<XCTypes::Temperature>(),
                    ToMonitoredStatus( pconverter->JunctionTemperatureStatus() )
                };
                message.BaseplateTemperature =
                {
                    pconverter->BasePlateTemperature().ValueAs<XCTypes::Temperature>(),
                    ToMonitoredStatus( pconverter->BasePlateTemperatureStatus() )
                };
            }
        }
    }

    constexpr DanfossECSTypes::Percentage InvertPercentage( DanfossECSTypes::Percentage percentage )
    {
        // Preserve any out-of-range value
        if ( !percentage.IsInRange() )
        {
            return percentage;
        }
        DanfossECSTypes::Percentage::BaseT inverted = -percentage.BaseValue();
        // If the inverted value is not representable by the in-range domain, return Invalid.
        if ( ( inverted < DanfossECSTypes::Percentage::Minimum ) ||
             ( inverted > DanfossECSTypes::Percentage::Maximum ) )
        {
            return DanfossECSTypes::Percentage::Invalid;
        }
        else
        {
            return DanfossECSTypes::Percentage{ inverted };
        }
    }

    constexpr XCTypes::GensetStatus ToGensetStatus( DanfossECSTypes::GensetModuleState moduleState )
    {
        switch( moduleState )
        {
            case DanfossECSTypes::GensetModuleState::Offline:
                return XCTypes::GensetStatus::Offline;
            case DanfossECSTypes::GensetModuleState::StartingDiesel:
                return XCTypes::GensetStatus::StartingDiesel;
            case DanfossECSTypes::GensetModuleState::StartingInverter:
                return XCTypes::GensetStatus::StartingInverter;
            case DanfossECSTypes::GensetModuleState::Online:
                return XCTypes::GensetStatus::Online;
            case DanfossECSTypes::GensetModuleState::RampingDownDiesel:
                return XCTypes::GensetStatus::RampingDownDiesel;
            case DanfossECSTypes::GensetModuleState::StoppingInverter:
                return XCTypes::GensetStatus::StoppingInverter;
            case DanfossECSTypes::GensetModuleState::StoppingDiesel:
                return XCTypes::GensetStatus::StoppingDiesel;
            case DanfossECSTypes::GensetModuleState::Tripped:
                return XCTypes::GensetStatus::Tripped;
            case DanfossECSTypes::GensetModuleState::ReadyToStart:
                return XCTypes::GensetStatus::ReadyToStart;
            case DanfossECSTypes::GensetModuleState::Unknown:
                return XCTypes::GensetStatus::Invalid;
        }
        return XCTypes::GensetStatus::Invalid;
    }

    constexpr XCTypes::ElectricPropulsionStatus ToElectricPropulsionStatus( DanfossECSTypes::V1ModuleState moduleState )
    {
        switch ( moduleState )
        {
            case DanfossECSTypes::V1ModuleState::Initializing:
            case DanfossECSTypes::V1ModuleState::Offline:
            case DanfossECSTypes::V1ModuleState::AppError:
                return XCTypes::ElectricPropulsionStatus::Offline;
            case DanfossECSTypes::V1ModuleState::PendingOnline:
                return XCTypes::ElectricPropulsionStatus::PendingOnline;
            case DanfossECSTypes::V1ModuleState::Online:
                return XCTypes::ElectricPropulsionStatus::Running;
            case DanfossECSTypes::V1ModuleState::PendingOffline:
                return XCTypes::ElectricPropulsionStatus::PendingOffline;
            case DanfossECSTypes::V1ModuleState::Tripped:
                return XCTypes::ElectricPropulsionStatus::Tripped;
        }
        return XCTypes::ElectricPropulsionStatus::Invalid;
    }

    constexpr XCTypes::ElectricPropulsionStatus ToElectricPropulsionStatus( DanfossECSTypes::PropulsionModuleState moduleState )
    {
        switch( moduleState )
        {
            case DanfossECSTypes::PropulsionModuleState::Offline:
                return XCTypes::ElectricPropulsionStatus::Offline;
            case DanfossECSTypes::PropulsionModuleState::ReadyToStart:
                return XCTypes::ElectricPropulsionStatus::ReadyToStart;
            case DanfossECSTypes::PropulsionModuleState::Running:
                return XCTypes::ElectricPropulsionStatus::Running;
            case DanfossECSTypes::PropulsionModuleState::Tripped:
                return XCTypes::ElectricPropulsionStatus::Tripped;
            case DanfossECSTypes::PropulsionModuleState::Unknown:
                return XCTypes::ElectricPropulsionStatus::Invalid;
        }
        return XCTypes::ElectricPropulsionStatus::Invalid;
    }

    constexpr XCTypes::HouseLoadStatus ToHouseLoadStatus( DanfossECSTypes::HotelModuleState moduleState )
    {
        switch( moduleState )
        {
            case DanfossECSTypes::HotelModuleState::Offline:
                return XCTypes::HouseLoadStatus::Offline;
            case DanfossECSTypes::HotelModuleState::StartingInGridMode:
                return XCTypes::HouseLoadStatus::StartingInGridMode;
            case DanfossECSTypes::HotelModuleState::StartingInShoreMode:
                return XCTypes::HouseLoadStatus::StartingInShoreMode;
            case DanfossECSTypes::HotelModuleState::OnlineInGridMode:
                return XCTypes::HouseLoadStatus::OnlineInGridMode;
            case DanfossECSTypes::HotelModuleState::OnlineInShoreMode:
                return XCTypes::HouseLoadStatus::OnlineInShoreMode;
            case DanfossECSTypes::HotelModuleState::StoppingInShoreMode:
                return XCTypes::HouseLoadStatus::StoppingInShoreMode;
            case DanfossECSTypes::HotelModuleState::StoppingInGridMode:
                return XCTypes::HouseLoadStatus::StoppingInGridMode;
            case DanfossECSTypes::HotelModuleState::Tripped:
                return XCTypes::HouseLoadStatus::Tripped;
            case DanfossECSTypes::HotelModuleState::ReadyToStart:
                return XCTypes::HouseLoadStatus::ReadyToStart;
            case DanfossECSTypes::HotelModuleState::Unknown:
                return XCTypes::HouseLoadStatus::Invalid;
        }
        return XCTypes::HouseLoadStatus::Invalid;
    }

    constexpr XCTypes::BatteryStringGroupStatus ToBatteryStringGroupStatus( DanfossECSTypes::V1ModuleState moduleState )
    {
        switch ( moduleState )
        {
            case DanfossECSTypes::V1ModuleState::Initializing:
            case DanfossECSTypes::V1ModuleState::Offline:
            case DanfossECSTypes::V1ModuleState::AppError:
                return XCTypes::BatteryStringGroupStatus::Offline;
            case DanfossECSTypes::V1ModuleState::PendingOnline:
                // PENDING - This isn't quite right. We could add a generic PendingOnline state to BatteryStringGroupStatus
                //           or we could determine whether the converter is starting or the ESS is starting based on the converter state
                //           and the ESS state. However this is Aria only, so we won't do that for now.
                return XCTypes::BatteryStringGroupStatus::ConverterStarting;
            case DanfossECSTypes::V1ModuleState::Online:
                return XCTypes::BatteryStringGroupStatus::Online;
            case DanfossECSTypes::V1ModuleState::PendingOffline:
                // PENDING - Also not quite right - see above.
                return XCTypes::BatteryStringGroupStatus::ConverterStopping;
            case DanfossECSTypes::V1ModuleState::Tripped:
                return XCTypes::BatteryStringGroupStatus::Tripped;
        }
        return XCTypes::BatteryStringGroupStatus::Invalid;
    }

    constexpr XCTypes::BatteryStringGroupStatus ToBatteryStringGroupStatus( DanfossECSTypes::V2StoreModuleState moduleState )
    {
        switch( moduleState )
        {
            case DanfossECSTypes::V2StoreModuleState::Offline:
                return XCTypes::BatteryStringGroupStatus::Offline;
            case DanfossECSTypes::V2StoreModuleState::ConverterStarting:
            case DanfossECSTypes::V2StoreModuleState::ConverterStartingFromStandby:
                return XCTypes::BatteryStringGroupStatus::ConverterStarting;
            case DanfossECSTypes::V2StoreModuleState::Online:
                return XCTypes::BatteryStringGroupStatus::Online;
            case DanfossECSTypes::V2StoreModuleState::ConverterStopping:
            case DanfossECSTypes::V2StoreModuleState::ConverterStoppingForStandby:
                return XCTypes::BatteryStringGroupStatus::ConverterStopping;
            case DanfossECSTypes::V2StoreModuleState::ReadyToStart:
                return XCTypes::BatteryStringGroupStatus::ReadyToStart;
            case DanfossECSTypes::V2StoreModuleState::Tripped:
                return XCTypes::BatteryStringGroupStatus::Tripped;
            case DanfossECSTypes::V2StoreModuleState::ESSStarting:
                return XCTypes::BatteryStringGroupStatus::ESSStarting;
            case DanfossECSTypes::V2StoreModuleState::ESSStopping:
                return XCTypes::BatteryStringGroupStatus::ESSStopping;
            case DanfossECSTypes::V2StoreModuleState::LimitRampDownWait:
            case DanfossECSTypes::V2StoreModuleState::LimitRampDownWaitForStandby:
                return XCTypes::BatteryStringGroupStatus::RampingDownCurrent;
            case DanfossECSTypes::V2StoreModuleState::Standby:
                return XCTypes::BatteryStringGroupStatus::Standby;
            case DanfossECSTypes::V2StoreModuleState::Unknown:
                return XCTypes::BatteryStringGroupStatus::Invalid;
        }
        return XCTypes::BatteryStringGroupStatus::Invalid;
    }

    constexpr XCTypes::BreakerState ToBreakerState( HJTypes::Discrete state )
    {
        switch ( state )
        {
            case HJTypes::Discrete::Error:
                return XCTypes::BreakerState::Error;
            case HJTypes::Discrete::NotFitted:
                return XCTypes::BreakerState::NotFitted;
            case HJTypes::Discrete::On:
                return XCTypes::BreakerState::Closed;
            case HJTypes::Discrete::Off:
                return XCTypes::BreakerState::Open;
        }
        return XCTypes::BreakerState::NotFitted;
    }
}

namespace AVX3::DanfossEHDUUpdater
{
    InstanceIterator<XCTypes::Genset> IterateGensets()
    {
        // PENDING - We only currently support a single, optional, Genset per Electrical System
        const uint32_t gensetCount = DanfossECSModelManager::Instance().SystemModel().Genset() == nullptr ? 0 : 1;
        return MakeRangeCounted( XCTypes::Genset::FromConstant( 1 ), gensetCount );
    }

    void UpdateGensetEngineStatus( XCProtocol::GensetEngineStatus& message, XCTypes::Genset genset )
    {
        message.Genset = genset;
        const auto* pgenset = FindGenset( genset );
        if ( pgenset != nullptr )
        {
            message.EngineStatus = ToOperationalStatus( pgenset->EngineOperationalStatus() );
            message.RPM = pgenset->EngineSpeed().ValueAs<XCTypes::RPM>();
            message.HasFault = pgenset->EngineHasFault();
            message.InLocal = pgenset->EngineIsInLocal();
        }
    }

    void UpdateGensetStatus( XCProtocol::GensetStatus& message, XCTypes::Genset genset )
    {
        message.Genset = genset;
        const auto* pgenset = FindGenset( genset );
        if ( pgenset != nullptr )
        {
            message.Status = ToGensetStatus( pgenset->ModuleState().ValueOr( DanfossECSTypes::GensetModuleState::Unknown ) );
            message.HasFault = pgenset->HasFault();
            message.InLocal = pgenset->IsInLocal();
            message.Power =
            {
                // #10505 (http://hamctl/trac/ticket/10505)
                // Danfoss reports negative power when genset is generating,
                // but our convention here is to report positive power in this case
                AdditiveInverse( pgenset->PowerFeedback().ValueAs<XCTypes::PowerBipolar>() ),
                // PENDING - Is this required? If so, need to add parameters
                MonitoredStatus::OK
            };
            message.Torque =
            {
                // #10505 (http://hamctl/trac/ticket/10505)
                // Danfoss reports negative torque when genset is generating,
                // but our convention here is to report positive torque in this case
                AdditiveInverse( pgenset->Torque().ValueAs<XCTypes::TorqueBipolar>() ),
                // PENDING - Is this required? If so, need to add parameters
                MonitoredStatus::OK
            };
            // #10505 (http://hamctl/trac/ticket/10505)
            // Danfoss reports negative torque percentage when genset is generating,
            // but our convention here is to report positive load percentage in this case.
            // Becase we report this as a unipolar XCTypes Percentage Short, we can't use the
            // same approach as above to leverage the Discretionary ValueAs function, then invert
            // the resulting value. We need to invert the Danfoss Percentage first, before converting.
            // This means we need to manually map the Error and NotFitted discretionary states, as well as
            // dealing with Out of Range Danfoss values.
            const auto torquePercentage = pgenset->TorquePercentage();
            if ( torquePercentage.IsNotFitted() )
            {
                message.LoadPercentage = { XCTypes::PercentageShort::NotFitted, MonitoredStatus::OK };
            }
            else if ( torquePercentage.IsError() ||
                      !IsInRange( torquePercentage.Value() ) )
            {
                message.LoadPercentage = { XCTypes::PercentageShort::Error, MonitoredStatus::OK };
            }
            else
            {
                // We can't use AdditiveInverse here because DanfossECSTypes::Percentage doesn't have NotFitted/Error.
                message.LoadPercentage =
                {
                    Convert::TypeToWithSpecialValues<XCTypes::PercentageShort>( InvertPercentage( torquePercentage.Value() ) ),
                    // PENDING - Is this required? If so, need to add parameters
                    MonitoredStatus::OK
                };
            }
            message.WarmUpInProgress = ( ElectricalSystemDirector::Instance().GensetWarmUpStatus() == HJTypes::Discrete::On );
        }
    }

    void UpdateGensetElectricMachineStatus( XCProtocol::GensetElectricMachineStatus& message, XCTypes::Genset genset )
    {
        message.Genset = genset;
        const auto* pgenset = FindGenset( genset );
        if ( pgenset != nullptr )
        {
            message.Status = ToOperationalStatus( pgenset->InverterOperationalStatus() );
            message.HasFault = pgenset->ElectricMachineHasFault();
            message.UWindingTemperature =
            {
                pgenset->ElectricMachine().UWindingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( pgenset->EMUWindingTemperatureStatus() )
            };
            message.VWindingTemperature =
            {
                pgenset->ElectricMachine().VWindingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( pgenset->EMVWindingTemperatureStatus() )
            };
            message.WWindingTemperature =
            {
                pgenset->ElectricMachine().WWindingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( pgenset->EMWWindingTemperatureStatus() )
            };
            // Not fitted on Danfoss systems as not a DNV requirement
            message.DBearingTemperature =
            {
                XCTypes::Temperature::NotFitted,
                XCTypes::MonitoredStatus::OK
            };
            message.DBearingTemperature =
            {
                XCTypes::Temperature::NotFitted,
                XCTypes::MonitoredStatus::OK
            };
        }
    }

    InstanceIterator<XCTypes::ElectricConverter> IterateGensetConverters( XCTypes::Genset genset )
    {
        const auto* pgenset = FindGenset( genset );
        const uint32_t converterCount = ( pgenset != nullptr ) ? pgenset->Inverters().Count() : 0;
        return MakeRangeCounted( XCTypes::ElectricConverter::FromConstant( 1 ), converterCount );
    }

    void UpdateGensetConverterStatus( XCProtocol::ElectricConverterStatus& message, XCTypes::Genset genset,
                                      XCTypes::ElectricConverter converter )
    {
        message.Function = XCTypes::ElectricConverterFunction::Genset;
        message.FunctionInstance = static_cast<uint8_t>( genset );
        message.Converter = converter;

        const auto scope = DanfossECSModelManager::Instance().SystemModel().Scope();
        PopulateElectricConverterStatus( message, FindGensetInverter( genset, converter ) );
    }

    InstanceIterator<XCTypes::HouseLoad> IterateHouseLoads()
    {
        const uint32_t houseLoadCount = DanfossECSModelManager::Instance().SystemModel().ACHouseLoads().Count();
        return MakeRangeCounted( XCTypes::HouseLoad::FromConstant( 1 ), houseLoadCount );
    }

    void UpdateHouseLoadStatus( XCProtocol::HouseLoadStatus& message, XCTypes::HouseLoad houseLoad )
    {
        message.HouseLoad = houseLoad;

        const auto* phouseLoad = FindHouseLoad( houseLoad );

        if ( phouseLoad != nullptr )
        {
            message.Status = ToHouseLoadStatus( phouseLoad->ModuleState().ValueOr( DanfossECSTypes::HotelModuleState::Unknown ) );
            message.HasFault = phouseLoad->HasFault();
            message.InLocal = phouseLoad->IsInLocal();
            message.DCLinkVoltage =
            {
                phouseLoad->DCVoltage().ValueAs<XCTypes::VoltageShortish>(),
                ToMonitoredStatus( phouseLoad->DCVoltageStatus() )
            };
            message.BreakerState = ToBreakerState( phouseLoad->BreakerState() );
        }
    }

    void UpdateHouseLoadTransformerStatus( XCProtocol::HouseLoadTransformerStatus& message, XCTypes::HouseLoad houseLoad )
    {
        message.HouseLoad = houseLoad;

        const auto* phouseLoad = FindHouseLoad( houseLoad );

        if ( phouseLoad != nullptr )
        {
            message.TransformerHasFault = phouseLoad->TransformerHasFault();
            message.FilterHasFault = phouseLoad->FilterHasFault();
            message.UWindingTemperature =
            {
                phouseLoad->TransformerUWindingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( phouseLoad->TransformerUWindingTemperatureStatus() )
            };
            message.VWindingTemperature =
            {
                phouseLoad->TransformerVWindingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( phouseLoad->TransformerVWindingTemperatureStatus() )
            };
            message.WWindingTemperature =
            {
                phouseLoad->TransformerWWindingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( phouseLoad->TransformerWWindingTemperatureStatus() )
            };
            message.FilterTemperature =
            {
                phouseLoad->FilterTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( phouseLoad->FilterTemperatureStatus() )
            };
        }
    }

    void UpdateHouseLoadFeedback( XCProtocol::HouseLoadFeedback& message, XCTypes::HouseLoad houseLoad )
    {
        message.HouseLoad = houseLoad;

        const auto* phouseLoad = FindHouseLoad( houseLoad );

        if ( phouseLoad != nullptr )
        {
            message.ACVoltage =
            {
                phouseLoad->ACVoltage().ValueAs<XCTypes::VoltageShortish>(),
                //PENDING: No monitoring for this in the model: add parameters?
                MonitoredStatus::OK
            };
            message.Power =
            {
                // #10505 (http://hamctl/trac/ticket/10505)
                // Danfoss reports negative power for houseload,
                // but our convention here is to report positive power in this case
                AdditiveInverse( phouseLoad->Power().ValueAs<XCTypes::PowerBipolar>() ),
                // PENDING - No monitoring for this in the model: add parameters?
                MonitoredStatus::OK
            };
            message.Current =
            {
                phouseLoad->Current().ValueAs<XCTypes::CurrentBipolarVeryHighShortish>(),
                ToMonitoredStatus( phouseLoad->CurrentStatus() )
            };
            message.Frequency =
            {
                phouseLoad->Frequency().ValueAs<XCTypes::FrequencyShort>(),
                ToMonitoredStatus( phouseLoad->FrequencyStatus() )
            };
        }
    }

    InstanceIterator<XCTypes::ElectricConverter> IterateHouseConverters( XCTypes::HouseLoad houseLoad )
    {
        const auto* phouseLoad = FindHouseLoad( houseLoad );
        const uint32_t converterCount = ( phouseLoad != nullptr ) ? phouseLoad->Inverters().Count() : 0;
        return MakeRangeCounted( XCTypes::ElectricConverter::FromConstant( 1 ), converterCount );
    }

    void UpdateHouseLoadConverterStatus( XCProtocol::ElectricConverterStatus& message, XCTypes::HouseLoad houseLoad, XCTypes::ElectricConverter converter )
    {
        message.Function = XCTypes::ElectricConverterFunction::House;
        message.FunctionInstance = static_cast<uint8_t>( houseLoad );
        message.Converter = converter;

        const auto* pinverter = FindHouseLoadInverter( houseLoad, converter );
        PopulateElectricConverterStatus( message, pinverter );
    }

    InstanceIterator<XCTypes::ElectricConverter> IteratePropulsionInverters( HJTypes::PropulsionLineLocation location )
    {
        const auto* ppline = FindElectricPropulsionLine( location );
        const uint32_t converterCount = ( ppline != nullptr ) ? ppline->Inverters().Count() : 0;
        return MakeRangeCounted( XCTypes::ElectricConverter::FromConstant( 1 ), converterCount );
    }

    void UpdatePropulsionInverterStatus( XCProtocol::ElectricConverterStatus& message,
                                         HJTypes::PropulsionLineLocation location,
                                         XCTypes::ElectricConverter converter )
    {
        message.Function = XCTypes::ElectricConverterFunction::Propulsion;
        message.FunctionInstance = 0;
        message.Converter = converter;

        PopulateElectricConverterStatus( message, FindPropulsionInverter( location, converter ) );
    }

    void UpdateElectricMachineFeedback( XCProtocol::ElectricMachineFeedback& message, HJTypes::PropulsionLineLocation location )
    {
        const auto& ecsModel = DanfossECSModelManager::Instance().SystemModel();
        const auto* pelectricPline = ecsModel.FindElectricPropulsionLine( location );

        message.Location = ESIUAddressManager::GetElectricPropulsionAddress( location );

        if ( pelectricPline != nullptr )
        {
            message.OperatingMode = ToElectricMachineMode( pelectricPline->ModeFeedback() );
            // Normally positive power is into the DC-Link, but this message is an exception because it pre-dates our convention
            // and is already used in AVX w/ (XCP) Hybrid Interface systems. So we use the Danfoss power feedback directly.
            message.Power = pelectricPline->PowerFeedback().ValueAs<XCTypes::PowerBipolar>();
            message.RPM = pelectricPline->RPMFeedback().ValueAs<XCTypes::RPMBipolar>();
            message.Torque = pelectricPline->TorqueFeedback().ValueAs<XCTypes::TorqueBipolar>();

            // PENDING - When in RPM mode, should we also check that the power is what we expect
            // based on the impeller rating?
            message.PowerIsOK = !ElectricMachineManager::PowerUnknown( location ) &&
                                !ElectricMachineManager::PowerNotFollowingUp( location ) &&
                                !ElectricMachineManager::PowerChangedUnexpectedly( location );

            message.RPMControlIsOK = !ElectricMachineManager::RPMChangedUnexpectedly( location ) &&
                                     !ElectricMachineManager::RPMNotFollowingUp( location ) &&
                                     !ElectricMachineManager::RPMUnknown( location );
        }
    }

    void UpdateElectricMachineStatus( XCProtocol::ElectricMachineStatus& message, HJTypes::PropulsionLineLocation location )
    {
        const auto& danfossModel = DanfossECSModelManager::Instance().SystemModel();
        auto* electricPline = danfossModel.FindElectricPropulsionLine( location );
        if ( electricPline != nullptr )
        {
            message.Status = ToOperationalStatus( electricPline->OperationalStatus() );
            message.LoadPercentage =
            {
                electricPline->TorquePercent().ValueAs<XCTypes::PercentageShort>(),
                // PENDING
                MonitoredStatus::OK
            };
            message.HasFault = electricPline->ElectricMachineHasFault();
        }
    }

    void UpdateElectricMachineTemperatures( XCProtocol::ElectricMachineTemperatures& message, HJTypes::PropulsionLineLocation location )
    {
        const auto& danfossModel = DanfossECSModelManager::Instance().SystemModel();
        auto* electricPline = danfossModel.FindElectricPropulsionLine( location );
        if ( electricPline != nullptr )
        {
            const auto& machine = electricPline->ElectricMachine();

            message.NBearingTemperature =
            {
                machine.NEndBearingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( electricPline->EMNEndBearingTemperatureStatus() )
            };
            message.DBearingTemperature =
            {
                machine.DEndBearingTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( electricPline->EMDEndBearingTemperatureStatus() )
            };
            if ( machine.UWindingTemperature().IsNotFitted() &&
                 machine.VWindingTemperature().IsNotFitted() &&
                 machine.WWindingTemperature().IsNotFitted() )
            {
                // If none of the U/V/W winding temperatures are fitted, report the WindingTemperature for all
                // This is a little naughty as it could be misleading, but this only happens on Aria
                XCTypes::MonitoredTemperature windingTemperature =
                {
                    machine.WindingTemperature().ValueAs<XCTypes::Temperature>(),
                    ToMonitoredStatus( electricPline->EMWindingTemperatureStatus() )
                };
                message.UWindingTemperature = windingTemperature;
                message.VWindingTemperature = windingTemperature;
                message.WWindingTemperature = windingTemperature;
            }
            else
            {
                message.UWindingTemperature =
                {
                    machine.UWindingTemperature().ValueAs<XCTypes::Temperature>(),
                    ToMonitoredStatus( electricPline->EMUWindingTemperatureStatus() )
                };
                message.VWindingTemperature =
                {
                    machine.VWindingTemperature().ValueAs<XCTypes::Temperature>(),
                    ToMonitoredStatus( electricPline->EMVWindingTemperatureStatus() )
                };
                message.WWindingTemperature =
                {
                    machine.WWindingTemperature().ValueAs<XCTypes::Temperature>(),
                    ToMonitoredStatus( electricPline->EMWWindingTemperatureStatus() )
                };
            }
        }
    }

    void UpdateElectricPropulsionStatus( XCProtocol::HybridPowertrainStatus& message, HJTypes::PropulsionLineLocation location )
    {
        // Only need to update the Electric Propulsion Status

        const auto& danfossModel = DanfossECSModelManager::Instance().SystemModel();
        auto* electricPline = danfossModel.FindElectricPropulsionLine( location );
        if ( electricPline != nullptr )
        {
            message.ElectricPropulsionHasFault = electricPline->HasFault();
            message.ElectricPropulsionInLocal = electricPline->IsInLocal();
            if ( electricPline->V1ModuleState().HasValue() )
            {
                message.ElectricPropulsionStatus = ToElectricPropulsionStatus( electricPline->V1ModuleState().Value() );
            }
            else
            {
                message.ElectricPropulsionStatus = ToElectricPropulsionStatus( electricPline->V2ModuleState().ValueOr( DanfossECSTypes::PropulsionModuleState::Unknown ) );
            }
        }
    }

    void UpdateDCLinkStatus( XCProtocol::DCLinkStatus& message )
    {
        auto* pdclink = DanfossECSModelManager::Instance().SystemModel().DCLink();
        auto* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
        const auto& electricalSystem = ElectricalSystemDirector::Instance();

        // Note that FuseStatus is included ElectricConverterStatus for each converter connected to the DC-Link
        if ( pdclink != nullptr && psystemControl != nullptr )
        {
            // This Status is used for decisions around Start/Stop Operations.
            // We want Online/Offline to reflect our status determination.
            // PENDING: We could use PendingOffline to mean "Offline but still live",
            // and PendingOnline to mean "Online but not yet achieved the nominal voltage".
            // This would require EHDU changes to align with this scheme.
            // PENDING: This changeset was originally created with a Discrete DC-Link Status, so we are converting back.
            // We are not using the Pending states from that, but perhaps the final logic could be consolidated there.
            const auto dcLinkStatus = HJTypes::Convert::ToDiscrete( electricalSystem.DCLinkStatus() );
            switch ( dcLinkStatus )
            {
                case HJTypes::Discrete::Off:
                    // PENDING: DC-Link is Offline, but may still be live:
                    message.Status = XCTypes::OperationalStatus::Offline;
                    break;
                case HJTypes::Discrete::On:
                    // PENDING: DC-Link is Online, but may not yet have achieved the nominal voltage:
                    message.Status = XCTypes::OperationalStatus::Online;
                    break;
                case HJTypes::Discrete::NotFitted:
                    message.Status = XCTypes::OperationalStatus::NotFitted;
                    break;
                case HJTypes::Discrete::Error:
                default:
                    message.Status = XCTypes::OperationalStatus::Invalid;
                    break;
            }

            // PENDING - Push this into the model itself?
            // Only apply the Low Voltage Monitoring limits when we expect the DC-Link to be at nominal voltage.
            // The corresponding alarm is gated on the same criteria.
            const bool expectNominalVoltage = electricalSystem.ExpectNominalDCLinkVoltage();
            const auto lowVoltageWarningLimit = expectNominalVoltage ?
                ESIUControlInterfaceParameters::DCLinkLowVoltageWarningLimit() :
                HJTypes::VoltageVeryHigh::NotFitted;

            const auto lowVoltageLimit = expectNominalVoltage ?
                ESIUControlInterfaceParameters::DCLinkLowVoltageLimit() :
                HJTypes::VoltageVeryHigh::NotFitted;

            const ThresholdBasedMonitor<XCTypes::MonitoredVoltageShortish> dcLinkVoltageMonitor
            {
                Convert::TypeTo<XCTypes::VoltageShortish>( ESIUControlInterfaceParameters::DCLinkHighVoltageLimit() ),
                Convert::TypeTo<XCTypes::VoltageShortish>( ESIUControlInterfaceParameters::DCLinkHighVoltageWarningLimit() ),
                Convert::TypeTo<XCTypes::VoltageShortish>( lowVoltageWarningLimit ),
                Convert::TypeTo<XCTypes::VoltageShortish>( lowVoltageLimit )
            };
            message.Voltage = dcLinkVoltageMonitor.ConvertAndCheck( pdclink->Voltage() );

            bool hasInsulationFault = pdclink->HasInsulationFault();
            // The insulation monitor is disabled during shore charging, in this case we'll return NotFitted.
            if ( electricalSystem.InsulationMonitorState() == HJTypes::Discrete::On )
            {
                message.InsulationFault = hasInsulationFault ? XCTypes::Discrete::On : XCTypes::Discrete::Off;
            }
            else
            {
                message.InsulationFault = XCTypes::Discrete::NotFitted;
            }

            message.BusFault = pdclink->HasFault();

            // We need to manually add in the insulation status and the voltage status, as they don't count as a bus fault,
            // but do need to be reflected in the overall DC-Link status.
            message.HasFault = message.BusFault ||
                               ( message.InsulationFault == XCTypes::Discrete::On ) ||
                               ( message.Voltage.Status == XCTypes::MonitoredStatus::Alarm );
        }
    }

    InstanceIterator<XCTypes::ElectricConverter> IterateBatteryConverters()
    {
        const auto* pess = DanfossECSModelManager::Instance().SystemModel().EnergyStorageSystem();
        const uint32_t batteryConverterCount = ( pess == nullptr ) ? 0 :
                                               pess->BatteryStringGroups().Count();
        return MakeRangeCounted( XCTypes::ElectricConverter::FromConstant( 1 ), batteryConverterCount );
    }

    void UpdateBatteryConverterStatus( XCProtocol::ElectricConverterStatus& message, XCTypes::ElectricConverter converter )
    {
        message.Function = XCTypes::ElectricConverterFunction::Battery;
        // FunctionInstance is not used for battery converters.
        // PENDING - Although this isn't used, would it be better to set it to "1" for consistency with other fields?
        message.FunctionInstance = 0;
        message.Converter = converter;

        const auto* pbatteryConverter = FindBatteryConverter( converter );
        PopulateElectricConverterStatus( message, pbatteryConverter );
    }

    InstanceIterator<XCTypes::BatteryStringGroup> IterateBatteryStringGroups()
    {
        const auto* pess = DanfossECSModelManager::Instance().SystemModel().EnergyStorageSystem();
        const uint32_t batteryStringGroupCount = ( pess == nullptr ) ? 0 :
                                                 pess->BatteryStringGroups().Count();
        return MakeRangeCounted( XCTypes::BatteryStringGroup::FromConstant( 1 ), batteryStringGroupCount );
    }

    void UpdateBatteryStringGroupStatus( ECSBatteryStringGroupStatus& status, XCTypes::BatteryStringGroup batteryStringGroup )
    {
        const auto* pbatteryStringGroup = FindBatteryStringGroup( batteryStringGroup );

        if ( pbatteryStringGroup != nullptr )
        {
            if ( pbatteryStringGroup->V1ModuleState().HasValue() )
            {
                status.Status = ToBatteryStringGroupStatus( pbatteryStringGroup->V1ModuleState().Value() );
            }
            else
            {
                status.Status = ToBatteryStringGroupStatus( pbatteryStringGroup->V2ModuleState().ValueOr( DanfossECSTypes::V2StoreModuleState::Unknown ) );
            }
            status.HasFault = pbatteryStringGroup->HasFault();
            status.InLocal = false;
            // Danfoss does not report Current directly, so we need to calculate it based on the reported Power and the Battery Bus Voltage.
            // Note this is the Battery side current, not the current into the DC-Link.
            // http://hamctl/trac/ticket/10495
            const auto power = pbatteryStringGroup->Power();
            const auto voltage = pbatteryStringGroup->BatteryBusVoltage();
            XCTypes::CurrentBipolarVeryHighShortish current = XCTypes::CurrentBipolarVeryHighShortish::Error;
            if ( power.HasValue() && voltage.HasValue() )
            {
                current = Convert::FloatTo<XCTypes::CurrentBipolarVeryHighShortish>(
                    Convert::ToFloat( power.Value() ) /
                    Convert::ToFloat( voltage.Value() )
                );
            }
            else if ( power.IsNotFitted() || voltage.IsNotFitted() )
            {
                current = XCTypes::CurrentBipolarVeryHighShortish::NotFitted;
            }
            // else: leave as Error

            status.Power =
            {
                // Danfoss reports positive power *into* the battery, we report the opposite.
                AdditiveInverse( power.ValueAs<XCTypes::PowerBipolar>() ),
                // PENDING
                MonitoredStatus::OK
            };
            status.BusVoltage =
            {
                voltage.ValueAs<XCTypes::VoltageShortish>(),
                // PENDING
                HamJet::Types::XCTypes::MonitoredStatus::OK
            };
            status.Current =
            {
                // Danfoss reports positive current *into* the battery, we report the opposite.
                AdditiveInverse( current ),
                // PENDING
                HamJet::Types::XCTypes::MonitoredStatus::OK
            };
        }
    }

    void UpdateBatterySystemStatus( ECSBatterySystemStatus& status )
    {
        const auto& ecsModel = DanfossECSModelManager::Instance().SystemModel();
        const auto& pess = ecsModel.EnergyStorageSystem();

        if ( pess != nullptr )
        {
            status.OperationalStatus = pess->OperationalStatus();
            status.HasFault = pess->HasFault();
            status.InLocal = pess->IsInLocal();
        }
    }

    void UpdateBatteryStringGroupFilterStatus( XCProtocol::BatteryStringGroupFilterStatus& message, XCTypes::BatteryStringGroup batteryStringGroup )
    {
        message.BatteryStringGroup = batteryStringGroup;

        const auto* pbatteryStringGroup = FindBatteryStringGroup( batteryStringGroup );

        if ( pbatteryStringGroup != nullptr )
        {
            message.HasFault = pbatteryStringGroup->FilterHasFault();

            message.UWindingTemperature =
            {
                pbatteryStringGroup->InductorUTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( pbatteryStringGroup->InductorUTemperatureStatus() )
            };
            message.VWindingTemperature =
            {
                pbatteryStringGroup->InductorVTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( pbatteryStringGroup->InductorVTemperatureStatus() )
            };
            message.WWindingTemperature =
            {
                pbatteryStringGroup->InductorWTemperature().ValueAs<XCTypes::Temperature>(),
                ToMonitoredStatus( pbatteryStringGroup->InductorWTemperatureStatus() )
            };
        }
    }
}
