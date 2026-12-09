
#include "CorvusESSModel/BatteryStack.h"
#include "HJDataUtilities/BaseTypes.h"


using namespace HamJet::Models::System;
using namespace HamJet::RTE;
using namespace HamJet::Types;

namespace HamJet::Models::System::CorvusESS
{
    using StackLayoutFields = CorvusESSTypes::Gen4BatteryStackLayoutBinding::Fields;
    BatteryStack::BatteryStack( uint16_t globalIndex,
                                  const StackLayoutBinder& layoutBinder,
                                  HamJet::Comms::Modbus::ModbusTCPClient& client ) :
        IndexedSystemFunction{ globalIndex },
        _stackStatusAndMinimumCoolantFlow( layoutBinder.BindRegister( StackLayoutFields::StackStatusAndMinimumCoolantFlowOffset ), client ),
        _inletTemperature( layoutBinder.BindRegister( StackLayoutFields::StackInletTemperatureOffset ), client ),
        _outletTemperature( layoutBinder.BindRegister( StackLayoutFields::StackOutletTemperatureOffset ), client )
    {
    }

    void BatteryStack::SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client )
    {
        _stackStatusAndMinimumCoolantFlow.SetClient( client );
        _inletTemperature.SetClient( client );
        _outletTemperature.SetClient( client );
    }

    bool BatteryStack::Host( Patterns::IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting =
            visitor.Visit( _stackStatusAndMinimumCoolantFlow ) &&
            visitor.Visit( _inletTemperature ) &&
            visitor.Visit( _outletTemperature );
        return keepHosting;
    }

    BatteryStack::StatusAlarmFlags BatteryStack::StackAlarmStatus() const
    {
        const auto value = _stackStatusAndMinimumCoolantFlow.DiscretionaryValue();
        if ( value.HasValue() )
        {
            const HamJet::Data::Utilities::ByteRepresentation bytes( value.Value() );
            HamJet::Data::Utilities::Unpacker unpacker( bytes.Bytes, bytes.Size);
            return StatusAlarmFlags{UnpackFrom<CorvusESSTypes::StackStatusAndMinimumCoolantFlow>( unpacker ).StackAlarmStatus };
        }
        else
        {
            return StatusAlarmFlags{};
        }

    }

    BatteryStack::PercentageShort BatteryStack::MinimumRequiredCoolantFlow() const
    {
        const auto value = _stackStatusAndMinimumCoolantFlow.DiscretionaryValue();
        if ( value.IsError() )
        {
            return PercentageShort::Error;
        }
        else if ( value.IsNotFitted() )
        {
            return PercentageShort::NotFitted;
        }
        else
        {
            HamJet::Data::Utilities::ByteRepresentation bytes( value.Value() );
            HamJet::Data::Utilities::Unpacker unpacker( bytes.Bytes, bytes.Size );

            return UnpackFrom<CorvusESSTypes::StackStatusAndMinimumCoolantFlow>( unpacker ).MinimumCoolantFlow;
        }
    }

    bool BatteryStack::HasFault() const
    {
        return !StackAlarmStatus().IsEmpty();
    }
}
