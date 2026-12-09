#include "DanfossECSModel/ACHouseLoad.h"
#include "DanfossECSModel/DanfossECSModel.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::Types::DanfossECSTypes;
using namespace HamJet::Types;
using namespace HamJet::RTE::Patterns;

using HamJet::Types::HJTypes::OperationalStatus;
using HamJet::Types::HJTypes::MonitoredStatus;

namespace
{
    MonitoredStatus TemperatureStatus( const ACHouseLoad& houseLoad,
                                       TransformerFaultFlagID overTempFault,
                                       TransformerWarningFlagID pt100InvalidFault,
                                       TransformerWarningFlagID overTempWarning )
    {
        if ( houseLoad.TransformerFaults().Contains( overTempFault ) ||
             houseLoad.TransformerWarnings().Contains( pt100InvalidFault ) )
        {
            return MonitoredStatus::Alarm;
        }
        else if ( houseLoad.TransformerWarnings().Contains( overTempWarning ) )
        {
            return MonitoredStatus::Warning;
        }
        else
        {
            return MonitoredStatus::OK;
        }
    }

    MonitoredStatus InverterBasedStatus( const ACHouseLoad& houseLoad,
                                         const V2HouseLoadInverterFault1Flags& faults )
    {
        // PENDING - No Warning flags from Danfoss for any of these - add parameters?
        if ( std::any_of( houseLoad.Inverters().begin(),
                          houseLoad.Inverters().end(),
                          [faults]( const auto& iter )
                          {
                              return iter.Item().V2Faults1().ContainsAny( faults );
                          } )
           )
        {
            return MonitoredStatus::Alarm;
        }
        else
        {
            return MonitoredStatus::OK;
        }
    }
}

bool ACHouseLoad::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =  visitor.Visit( _frequency ) &&
                        visitor.Visit( _acVoltage ) &&
                        visitor.Visit( _dcVoltage ) &&
                        visitor.Visit( _current ) &&
                        visitor.Visit( _power ) &&
                        visitor.Visit( _transformerFaults ) &&
                        visitor.Visit( _transformerWarnings ) &&
                        visitor.Visit( _transformerUWindingTemperature ) &&
                        visitor.Visit( _transformerVWindingTemperature ) &&
                        visitor.Visit( _transformerWWindingTemperature ) &&
                        visitor.Visit( _moduleState ) &&
                        visitor.Visit( _filterTemperature ) &&
                        _controlModule.Host( visitor );
    for ( auto& iter : _inverters )
    {
        keepHosting &= iter.Item().Host( visitor );
    }
    return keepHosting;
}

bool ACHouseLoad::Host( IVisitor<IndexedSystemFunction&>& visitor )
{
    bool keepHosting = visitor.Visit( *this );

    for ( auto& iter : _inverters )
    {
        keepHosting = keepHosting && iter.Item().Host( visitor );
    }
    return keepHosting;
}


void ACHouseLoad::SetParentSystem( DanfossECSModel& powner )
{
    _powner = &( powner );
    powner.AddACHouseLoad( *this );
}

OperationalStatus ACHouseLoad::OperationalStatus() const
{
    if ( const auto moduleState = _moduleState.DiscretionaryValue();
         moduleState.HasValue() )
    {
        switch ( moduleState.Value() )
        {

            case HotelModuleState::Offline:
            case HotelModuleState::Tripped:
            case HotelModuleState::ReadyToStart:
                return OperationalStatus::Offline;
            case HotelModuleState::StartingInGridMode:
            case HotelModuleState::StartingInShoreMode:
                return OperationalStatus::PendingOnline;
            case HotelModuleState::OnlineInGridMode:
            case HotelModuleState::OnlineInShoreMode:
                return OperationalStatus::Online;
            case HotelModuleState::StoppingInGridMode:
            case HotelModuleState::StoppingInShoreMode:
                return OperationalStatus::PendingOffline;
            case HotelModuleState::Unknown:
                return OperationalStatus::Invalid;
            default:
                _DEBUG_ASSERT_( false );
                return OperationalStatus::Invalid;
        }
    }
    return OperationalStatus::Invalid;
}

bool ACHouseLoad::HasFault() const
{
    bool anyInverterHasFault = std::any_of( _inverters.begin(), _inverters.end(),
                                            []( const auto& iter )
                                            {
                                                return iter.Item().HasFault();
                                            } );

    // Check sub-systems
    if ( anyInverterHasFault || TransformerHasFault() || FilterHasFault() )
    {
        return true;
    }

    // V2 Style Local Registers
    if ( ModuleState().Equals( HotelModuleState::Tripped ) )
    {
        return true;
    }

    // No V1 support here!

    // OK or don't know
    return false;
}

bool ACHouseLoad::IsInLocal() const
{
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& iter )
                        {
                            return iter.Item().IsInLocal();
                        } );
}

bool ACHouseLoad::TransformerHasFault() const
{
    // These are warnings but we treat them as faults
    static constexpr TransformerWarningFlagID pt100InvalidWarnings[] =
    {
      TransformerWarningFlagID::UWindingPt100Invalid,
      TransformerWarningFlagID::VWindingPt100Invalid,
      TransformerWarningFlagID::WWindingPt100Invalid
    };
    return TransformerFaults().ContainsAnyExcept( TransformerFaultFlagID::FilterOverTemperatureFault ) ||
           TransformerWarnings().ContainsAny( pt100InvalidWarnings );
}

bool ACHouseLoad::FilterHasFault() const
{
    return TransformerFaults().Contains( TransformerFaultFlagID::FilterOverTemperatureFault ) ||
           TransformerWarnings().Contains( TransformerWarningFlagID::FilterPt100Invalid );
}

bool ACHouseLoad::RedundantPowerSupplyFailure() const
{
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& iter )
                        {
                            return iter.Item().RedundantPowerSupplyFailure();
                        } );
}

HJTypes::Discrete ACHouseLoad::BreakerState() const
{
    if ( _powner != nullptr )
    {
        static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
        const auto* pecs = _powner->EditronControlSystems().ItemIfExists( 0 );

        if ( pecs == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return HJTypes::Discrete::NotFitted;
        }
        const auto ecsStatus = pecs->ECSStatusWord();
        if ( ecsStatus.IsError() )
        {
            return HJTypes::Discrete::Error;
        }
        else if ( ecsStatus.IsNotFitted() )
        {
            return HJTypes::Discrete::NotFitted;
        }
        else if ( ecsStatus.Value().Contains( DanfossECSTypes::ECSStatusFlagID::HouseInverterBreakerClosed ) )
        {
            return HJTypes::Discrete::On;
        }
        else
        {
            return HJTypes::Discrete::Off;
        }
    }
    return HJTypes::Discrete::NotFitted;
}

bool ACHouseLoad::BreakerIsOpen() const
{
    return BreakerState() == HJTypes::Discrete::Off;
}

MonitoredStatus ACHouseLoad::DCVoltageStatus() const
{
    constexpr V2HouseLoadInverterFault1FlagID faults[] = { V2HouseLoadInverterFault1FlagID::DCOverVoltage,
                                                           V2HouseLoadInverterFault1FlagID::DCUnderVoltage };
    return InverterBasedStatus( *this, faults );
}

MonitoredStatus ACHouseLoad::CurrentStatus() const
{
    constexpr V2HouseLoadInverterFault1FlagID faults[] = { V2HouseLoadInverterFault1FlagID::ACOverCurrent };
    return InverterBasedStatus( *this, faults );
}

MonitoredStatus ACHouseLoad::FrequencyStatus() const
{
    constexpr V2HouseLoadInverterFault1FlagID faults[] = { V2HouseLoadInverterFault1FlagID::OverFrequency,
                                                           V2HouseLoadInverterFault1FlagID::UnderFrequency };
    return InverterBasedStatus( *this, faults );
}

MonitoredStatus ACHouseLoad::TransformerUWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              TransformerFaultFlagID::UWindingOverTemperatureFault,
                              TransformerWarningFlagID::UWindingPt100Invalid,
                              TransformerWarningFlagID::UWindingOverTemperatureWarning );
}

MonitoredStatus ACHouseLoad::TransformerVWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              TransformerFaultFlagID::VWindingOverTemperatureFault,
                              TransformerWarningFlagID::VWindingPt100Invalid,
                              TransformerWarningFlagID::VWindingOverTemperatureWarning );
}

MonitoredStatus ACHouseLoad::TransformerWWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              TransformerFaultFlagID::WWindingOverTemperatureFault,
                              TransformerWarningFlagID::WWindingPt100Invalid,
                              TransformerWarningFlagID::WWindingOverTemperatureWarning );
}

MonitoredStatus ACHouseLoad::FilterTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              TransformerFaultFlagID::FilterOverTemperatureFault,
                              TransformerWarningFlagID::FilterPt100Invalid,
                              TransformerWarningFlagID::FilterOverTemperatureWarning );
}
