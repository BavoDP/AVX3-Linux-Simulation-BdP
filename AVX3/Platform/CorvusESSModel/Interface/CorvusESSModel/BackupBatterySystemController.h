/// A Backup Battery System Controller in the Corvus ESS Model
///
/// A Battery System Controller (BSC) manages the whole Energy Storage System,
/// but the Backup version of the Model only contains the Heartbeat registers.
///
/// Only implemented for Gen4 registers. Gen1 does have a Heartbeat register, but we
/// don't use it for switching to a backup Server.
///

#pragma once

#include "CorvusESSTypes/Types.h"

#include "HamRTime/Patterns/Visitor.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"


namespace HamJet::Models::System::CorvusESS
{
    class BackupBatterySystemController : public IndexedSystemFunction
    {
    public:
        using Gen4BindingFields = HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerLayoutBinding::Fields;
        using Gen4LayoutBinder = HamJet::Models::System::IBinder<HamJet::Types::CorvusESSTypes::Gen4BatterySystemControllerLayoutBinding>;

        // Constructor for Gen4 Corvus BSC: No Gen1 support
        BackupBatterySystemController( uint16_t globalIndex,
                                       const Gen4LayoutBinder& binder,
                                       HamJet::Comms::Modbus::ModbusTCPClient& client )
            :
            IndexedSystemFunction{ globalIndex },
            _gen4Heartbeat{ binder.BindRegister( Gen4BindingFields::HeartbeatOffset ), client }
        {}

        void SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client )
        {
            _gen4Heartbeat.SetClient( client );
        }

        /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
        /// and other Source Owners they own.
        /// @see HamJet::RTE::Patterns::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override
        {
            return visitor.Visit( _gen4Heartbeat );
        }

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override
        {
            return visitor.Visit( *this );
        }

        auto Gen4Heartbeat() const { return _gen4Heartbeat.DiscretionaryValue(); }

    private:
        // Sources

        // PENDING: DiagnosticValue() will truncate to 16 bits (65535 seconds, or roughly 18 hours, 12 minutes).
        // It will still be useful as a heartbeat, just not as a total uptime diagnostic.
        // If we do want a total uptime diagnostic, we could either implement the enhancement ticket,
        // or create some specific ValueDiagnostics (e.g. Longest BSC Uptime, Shortest BSC Uptime).
        // http://hamctl/trac/ticket/9749
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TimeLong> _gen4Heartbeat;
    };

}
