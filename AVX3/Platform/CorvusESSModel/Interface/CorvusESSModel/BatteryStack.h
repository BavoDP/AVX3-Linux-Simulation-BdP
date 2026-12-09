#pragma once

#include "CorvusESSTypes/Types.h"

#include "HamRTime/Patterns/Visitor.h"
#include "HamRTime/Collections/Flags.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/IndexedSystemFunction.h"
#include "SystemModelBase/ModbusSource.h"

namespace HamJet::Models::System::CorvusESS
{
    class BatteryStack : public IndexedSystemFunction
    {
    public:
        using StackLayoutBinder = IBinder<HamJet::Types::CorvusESSTypes::Gen4BatteryStackLayoutBinding>;
        using StatusAlarmFlags = HamJet::RTE::Collections::Flags8<HamJet::Types::CorvusESSTypes::StackAlarmStatusFlagID>;
        using PercentageShort = HamJet::Data::Utilities::Discretionary<HamJet::Types::CorvusESSTypes::PercentageShort>;

        BatteryStack( uint16_t globalIndex,
                      const StackLayoutBinder& layoutBinder,
                      HamJet::Comms::Modbus::ModbusTCPClient& client );

        void SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client );

        /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
        /// and other Source Owners they own.
        /// @see HamJet::RTE::Patterns::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override
        {
            return visitor.Visit( *this );
        }

        auto InletTemperature() const { return _inletTemperature.DiscretionaryValue(); }
        auto OutletTemperature() const { return _outletTemperature.DiscretionaryValue(); }
        StatusAlarmFlags StackAlarmStatus() const;
        PercentageShort MinimumRequiredCoolantFlow() const;

        // Model
        bool HasFault() const;

    private:
        UInt16ModbusSource  _stackStatusAndMinimumCoolantFlow;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TemperatureCoarse> _inletTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TemperatureCoarse> _outletTemperature;
    };
}
