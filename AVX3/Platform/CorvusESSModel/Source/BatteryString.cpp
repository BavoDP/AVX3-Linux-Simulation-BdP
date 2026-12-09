
#include "CorvusESSModel/BatteryString.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Utilities.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE;
using namespace HamJet::Types;

namespace HamJet::Models::System::CorvusESS
{
    using Gen1LayoutFields = CorvusESSTypes::Gen1BatteryStringLayoutBinding::Fields;
    using Gen4LayoutFields = CorvusESSTypes::Gen4BatteryStringLayoutBinding::Fields;
    using Gen4FaultsLayoutFields = CorvusESSTypes::Gen4BatteryStringFaultsLayoutBinding::Fields;

    BatteryString::BatteryString( uint16_t globalIndex,
                                  const Gen1LayoutBinder& layoutBinder,
                                  HamJet::Comms::Modbus::ModbusTCPClient& client,
                                  const BatterySystemController& controller ) :
        IndexedSystemFunction{ globalIndex },
        _status( layoutBinder.BindRegister( Gen1LayoutFields::StatusOffset ), client ),
        _stateOfCharge( layoutBinder.BindRegister( Gen1LayoutFields::StateOfChargeOffset ), client ),
        _averageStateOfCharge( layoutBinder.BindRegister( Gen1LayoutFields::AverageStateOfChargeOffset ), client ),
        _gen1StateOfHealth( layoutBinder.BindRegister( Gen1LayoutFields::StateOfHealthOffset ), client ),
        _totalVoltage( layoutBinder.BindRegister( Gen1LayoutFields::TotalVoltageOffset ), client ),
        _current( layoutBinder.BindRegister( Gen1LayoutFields::CurrentOffset ), client ),
        _cellMinimumVoltage( layoutBinder.BindRegister( Gen1LayoutFields::CellMinimumVoltageOffset ), client ),
        _cellMaximumVoltage( layoutBinder.BindRegister( Gen1LayoutFields::CellMaximumVoltageOffset ), client ),
        _cellAverageVoltage( layoutBinder.BindRegister( Gen1LayoutFields::CellAverageVoltageOffset ), client ),
        _cellMinimumTemperature( layoutBinder.BindRegister( Gen1LayoutFields::CellMinimumTemperatureOffset ), client ),
        _cellMaximumTemperature( layoutBinder.BindRegister( Gen1LayoutFields::CellMaximumTemperatureOffset ), client ),
        _cellAverageTemperature( layoutBinder.BindRegister( Gen1LayoutFields::CellAverageTemperatureOffset ), client ),
        _cellMinimumBalance( layoutBinder.BindRegister( Gen1LayoutFields::CellMinimumBalanceOffset ), client ),
        _cellMaximumBalance( layoutBinder.BindRegister( Gen1LayoutFields::CellMaximumBalanceOffset ), client ),
        _cellAverageBalance( layoutBinder.BindRegister( Gen1LayoutFields::CellAverageBalanceOffset ), client ),
        _controller( controller )
    {
    }

    BatteryString::BatteryString( uint16_t globalIndex,
                                  const Gen4LayoutBinder& layoutBinder,
                                  const Gen4FaultsLayoutBinder& faultsLayoutBinder,
                                  HamJet::Comms::Modbus::ModbusTCPClient& client,
                                  const BatterySystemController& controller ) :
        IndexedSystemFunction{ globalIndex },
        _stateOfCharge( layoutBinder.BindRegister( Gen4LayoutFields::StateOfChargeOffset ), client ),
        _averageStateOfCharge( layoutBinder.BindRegister( Gen4LayoutFields::AverageStateOfChargeOffset ), client ),
        _totalVoltage( layoutBinder.BindRegister( Gen4LayoutFields::StringVoltageOffset ), client ),
        _busVoltage( layoutBinder.BindRegister( Gen4LayoutFields::StringBusVoltageOffset ), client ),
        _current( layoutBinder.BindRegister( Gen4LayoutFields::CurrentOffset ), client ),
        _detailedStatus( layoutBinder.BindRegister( Gen4LayoutFields::DetailedStatusOffset ), client ),
        _gen4StateOfHealth( layoutBinder.BindRegister( Gen4LayoutFields::StateOfHealthOffset ), client ),
        _gen4CellMinimumVoltage( layoutBinder.BindRegister( Gen4LayoutFields::CellMinimumVoltageOffset ), client ),
        _gen4CellMaximumVoltage( layoutBinder.BindRegister( Gen4LayoutFields::CellMaximumVoltageOffset ), client ),
        _gen4CellAverageVoltage( layoutBinder.BindRegister( Gen4LayoutFields::CellAverageVoltageOffset ), client ),
        _gen4CellMinimumTemperature( layoutBinder.BindRegister( Gen4LayoutFields::CellMinimumTemperatureOffset ), client ),
        _gen4CellMaximumTemperature( layoutBinder.BindRegister( Gen4LayoutFields::CellMaximumTemperatureOffset ), client ),
        _gen4CellAverageTemperature( layoutBinder.BindRegister( Gen4LayoutFields::CellAverageTemperatureOffset ), client ),
        _gen4RedundancyLostStatus( layoutBinder.BindRegister( Gen4LayoutFields::RedundancyLostOffset ), client ),
        _faultFlags( faultsLayoutBinder.BindRegister( Gen4FaultsLayoutFields::StringFaultFlagsOffset ), client ),
        _warningFlags( faultsLayoutBinder.BindRegister( Gen4FaultsLayoutFields::StringWarningFlagsOffset ), client ),
        _controller( controller )
    {
    }

    void BatteryString::SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client )
    {
        _status.SetClient( client );
        _stateOfCharge.SetClient( client );
        _averageStateOfCharge.SetClient( client );
        _gen1StateOfHealth.SetClient( client );
        _totalVoltage.SetClient( client );
        _busVoltage.SetClient( client );
        _current.SetClient( client );
        _cellMinimumVoltage.SetClient( client );
        _cellMaximumVoltage.SetClient( client );
        _cellAverageVoltage.SetClient( client );
        _cellMinimumTemperature.SetClient( client );
        _cellMaximumTemperature.SetClient( client );
        _cellAverageTemperature.SetClient( client );
        _cellMinimumBalance.SetClient( client );
        _cellMaximumBalance.SetClient( client );
        _cellAverageBalance.SetClient( client );
        _detailedStatus.SetClient( client );
        _gen4StateOfHealth.SetClient( client );
        _gen4CellMinimumVoltage.SetClient( client );
        _gen4CellMaximumVoltage.SetClient( client );
        _gen4CellAverageVoltage.SetClient( client );
        _gen4CellMaximumTemperature.SetClient( client );
        _gen4CellMinimumTemperature.SetClient( client );
        _gen4CellAverageTemperature.SetClient( client );
        _gen4RedundancyLostStatus.SetClient( client );
        _faultFlags.SetClient( client );
        _warningFlags.SetClient( client );
    }

    bool BatteryString::Host( Patterns::IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting =
            visitor.Visit( _status ) &&
            visitor.Visit( _stateOfCharge ) &&
            visitor.Visit( _averageStateOfCharge ) &&
            visitor.Visit( _gen1StateOfHealth ) &&
            visitor.Visit( _totalVoltage ) &&
            visitor.Visit( _busVoltage ) &&
            visitor.Visit( _current ) &&
            visitor.Visit( _cellMinimumVoltage ) &&
            visitor.Visit( _cellMaximumVoltage ) &&
            visitor.Visit( _cellAverageVoltage ) &&
            visitor.Visit( _cellMinimumTemperature ) &&
            visitor.Visit( _cellMaximumTemperature ) &&
            visitor.Visit( _cellAverageTemperature ) &&
            visitor.Visit( _cellMinimumBalance ) &&
            visitor.Visit( _cellMaximumBalance ) &&
            visitor.Visit( _cellAverageBalance ) &&
            visitor.Visit( _detailedStatus ) &&
            visitor.Visit( _gen4StateOfHealth ) &&
            visitor.Visit( _gen4CellMinimumVoltage ) &&
            visitor.Visit( _gen4CellMaximumVoltage ) &&
            visitor.Visit( _gen4CellAverageVoltage ) &&
            visitor.Visit( _gen4CellMaximumTemperature ) &&
            visitor.Visit( _gen4CellMinimumTemperature ) &&
            visitor.Visit( _gen4CellAverageTemperature ) &&
            visitor.Visit( _gen4RedundancyLostStatus ) &&
            visitor.Visit( _faultFlags ) &&
            visitor.Visit( _warningFlags );
        return keepHosting;
    }

    HamJet::Types::HJTypes::OperationalStatus BatteryString::OperationalStatus() const
    {
        if ( const auto status = _status.DiscretionaryValue();
             status.HasValue() )
        {
            // Gen 1
            if ( _status.DiscretionaryValue().Value() == CorvusESSTypes::StringStatus::Active )
            {
                return HJTypes::OperationalStatus::Online;
            }
            return HJTypes::OperationalStatus::Offline;
        }
        else if ( !_detailedStatus.IsDysfunctional() )
        {
            const auto gen4Status = Gen4Status();
            if ( gen4Status.Contains( CorvusESSTypes::Gen4StringStatusFlagID::Connected ) )
            {
                return HJTypes::OperationalStatus::Online;
            }
            else if ( gen4Status.Contains( CorvusESSTypes::Gen4StringStatusFlagID::Connecting ) )
            {
                return HJTypes::OperationalStatus::PendingOnline;
            }
            else
            {
                return HJTypes::OperationalStatus::Offline;
            }
        }
        return HJTypes::OperationalStatus::Invalid;
    }

    bool BatteryString::HasStringFault() const
    {
        if ( _faultFlags.IsFitted() )
        {
            // Gen4 faults flag fitted - assume a Gen4 system
            return _faultFlags.Value( {} ).ContainsAnyExcept( CorvusESSTypes::Gen4StringFaultsFlagID::StringContactorMalfunctionFault );
        }
        else
        {
            // Assume a Gen1 system
            // If we're actually just missing binding, this will return false anyway,
            // which is what we want to do in that case
            // For Gen1 systems, we only have faults at the battery string group level (via the Battery System Controller),
            // but we expose them here because the EHDU UI shows faults at the string level.
            // This means a fault on any string will show the fault on all strings in the group, but that's the
            // best we can do with the information we have.
            return !_controller.Faults1().ValueOr( {} ).IsEmpty() ||
                   !_controller.Faults2().ValueOr( {} ).IsEmpty() ||
                   !_controller.Faults3().ValueOr( {} ).IsEmpty();
        }
    }

    bool BatteryString::HasDisconnectorFault() const
    {
        if ( const auto faultFlags = _faultFlags.DiscretionaryValue();
             faultFlags.HasValue() )
        {
            return _faultFlags.DiscretionaryValue().Value().Contains( CorvusESSTypes::Gen4StringFaultsFlagID::StringContactorMalfunctionFault );
        }
        // Don't know so return false
        return false;
    }

    BatteryString::BatteryStringStatusFlags BatteryString::Gen4Status() const
    {
        const auto value = _detailedStatus.DiscretionaryValue();
        if ( value.HasValue() )
        {
            const HamJet::Data::Utilities::ByteRepresentation bytes( value.Value() );
            HamJet::Data::Utilities::Unpacker unpacker( bytes.Bytes, bytes.Size );
            return BatteryStringStatusFlags{ UnpackFrom<CorvusESSTypes::Gen4BatteryStringDetailedStatus>( unpacker ).Status };
        }
        else
        {
            return BatteryStringStatusFlags{};
        }
    }

    BatteryString::StringPreChargeStatusFlags BatteryString::PrechargeStatus() const
    {
        const auto value = _detailedStatus.DiscretionaryValue();
        if ( value.HasValue() )
        {
            const HamJet::Data::Utilities::ByteRepresentation bytes( value.Value() );
            HamJet::Data::Utilities::Unpacker unpacker( bytes.Bytes, bytes.Size );
            return StringPreChargeStatusFlags{ UnpackFrom<CorvusESSTypes::Gen4BatteryStringDetailedStatus>( unpacker ).PreChargeStatus };
        }
        else
        {
            return StringPreChargeStatusFlags{};
        }
    }

    HJTypes::Discrete BatteryString::HasCellsOutOfBalance() const
    {
        return Gen4StatusContains( CorvusESSTypes::Gen4StringStatusFlagID::CellsOutOfBalance );
    }

    HJTypes::Discrete BatteryString::CellBalancingIsActive() const
    {
        // Gen1 doesn't directly report cell balancing active status
        // We could infer it from the balance values, but it's not clear that would be correct -
        // so instead this will return NotFitted
        return Gen4StatusContains( CorvusESSTypes::Gen4StringStatusFlagID::CellBalancingStatus );
    }

    HJTypes::PercentageShortish BatteryString::StateOfHealth() const
    {
        if ( auto gen1 = Gen1StateOfHealth();
             !gen1.IsNotFitted() )
        {
            return gen1.ValueAs<HJTypes::PercentageShortish>();
        }
        else if ( auto gen4 = Gen4StateOfHealth();
                  !gen4.IsNotFitted() )
        {
            return gen4.ValueAs<HJTypes::PercentageShortish>();
        }
        else
        {
            return HJTypes::PercentageShortish::NotFitted;
        }
    }

    HJTypes::Discrete BatteryString::Gen4StatusContains( CorvusESSTypes::Gen4StringStatusFlagID flag ) const
    {
        if ( !_detailedStatus.IsFitted() )
        {
            return HJTypes::Discrete::NotFitted;
        }
        else if ( _detailedStatus.IsDysfunctional() )
        {
            return HJTypes::Discrete::Error;
        }
        else if ( Gen4Status().Contains( flag ) )
        {
            return HJTypes::Discrete::On;
        }
        else
        {
            return HJTypes::Discrete::Off;
        }
    }

    void BatteryStringGroup::AddBatteryString( BatteryString& batteryString )
    {
        _strings.Add( batteryString );
    }

    void BatteryStringGroup::AddBatteryStack( BatteryStack& batteryStack )
    {
        _stacks.Add( batteryStack );
    }

    HJTypes::OperationalStatus BatteryStringGroup::OperationalStatus() const
    {
        auto status = HJTypes::OperationalStatus::Invalid;
        for ( const auto& batteryString : _strings )
        {
            HJTypes::Utilities::AggregateStatusAnyOnline( batteryString.Item().OperationalStatus(), status );
        }
        return status;
    }

    bool BatteryStringGroup::HasFault() const
    {
        // Check Strings
        if ( std::any_of( _strings.begin(), _strings.end(), []( const auto& iter )
            {
                return iter.Item().HasStringFault() ||
                        iter.Item().HasDisconnectorFault() ||
                        ( iter.Item().HasCellsOutOfBalance() == HJTypes::Discrete::On );
            } ) )
        {
            return true;
        }
        // Check battery system controller
        if ( _batterySystemController.HasFault() ||
             _batterySystemController.HasLossOfRedundancy() )
        {
            return true;
        }

        // No local registers to check
        return false;
    }

    bool BatteryStringGroup::IsInLocal() const
    {
        if ( _batterySystemController.Faults3().HasValue() )
        {
            return _batterySystemController.Faults3().Value().Contains( CorvusESSTypes::Faults3FlagID::LocalControlBatterySystemActivated );
        }

        // NO local control in Gen4!
        return false;
    }
}
