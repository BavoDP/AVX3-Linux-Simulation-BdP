#pragma once

#include "CorvusESSTypes/Types.h"
#include "HJTypes/Types.h"
#include "CorvusESSModel/SystemConstraints.h"
#include "CorvusESSModel/BatterySystemController.h"
#include "CorvusESSModel/BackupBatterySystemController.h"
#include "CorvusESSModel/BatteryStack.h"

#include "HamRTime/Patterns/Visitor.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Collections/SinglyLinkedList.h"
#include "HamRTime/Collections/Flags.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/IndexedSystemFunction.h"
#include "SystemModelBase/ModbusSource.h"

namespace HamJet::Models::System::CorvusESS
{
    class BatterySystemController;

    class BatteryString : public IndexedSystemFunction
    {
    public:
        using BatteryStringStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Gen4StringStatusFlagID>;
        using StringPreChargeStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::StringPreChargeStatusFlagID>;
        using Gen4StringFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Gen4StringFaultsFlagID>;
        using Gen4StringWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::Gen4StringWarningsFlagID>;
        using BatteryStringRedundancyStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::CorvusESSTypes::StringRedundancyStatusFlagID>;

        using Gen1LayoutBinder = IBinder<HamJet::Types::CorvusESSTypes::Gen1BatteryStringLayoutBinding>;
        using Gen4LayoutBinder = IBinder<HamJet::Types::CorvusESSTypes::Gen4BatteryStringLayoutBinding>;
        using Gen4FaultsLayoutBinder = IBinder<HamJet::Types::CorvusESSTypes::Gen4BatteryStringFaultsLayoutBinding>;

        // Gen1 Constructor
        BatteryString( uint16_t globalIndex,
                       const Gen1LayoutBinder& layoutBinder,
                       HamJet::Comms::Modbus::ModbusTCPClient& client,
                       const BatterySystemController& controller );

        // Gen4 Constructor
        BatteryString( uint16_t globalIndex,
                       const Gen4LayoutBinder& layoutBinder,
                       const Gen4FaultsLayoutBinder& faultsLayoutBinder,
                       HamJet::Comms::Modbus::ModbusTCPClient& client,
                       const BatterySystemController& controller );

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

        auto Status() const { return _status.DiscretionaryValue(); }
        auto StateOfCharge() const { return _stateOfCharge.DiscretionaryValue(); }
        auto AverageStateOfCharge() const { return _averageStateOfCharge.DiscretionaryValue(); }
        auto Gen1StateOfHealth() const { return _gen1StateOfHealth.DiscretionaryValue(); }
        auto TotalVoltage() const { return _totalVoltage.DiscretionaryValue(); }
        auto Current() const { return _current.DiscretionaryValue(); }
        auto CellMinimumVoltage() const { return _cellMinimumVoltage.DiscretionaryValue(); }
        auto CellMaximumVoltage() const { return _cellMaximumVoltage.DiscretionaryValue(); }
        auto CellAverageVoltage() const { return _cellAverageVoltage.DiscretionaryValue(); }
        auto CellMinimumTemperature() const { return _cellMinimumTemperature.DiscretionaryValue(); }
        auto CellMaximumTemperature() const { return _cellMaximumTemperature.DiscretionaryValue(); }
        auto CellAverageTemperature() const { return _cellAverageTemperature.DiscretionaryValue(); }
        auto CellMinimumBalance() const { return _cellMinimumBalance.DiscretionaryValue(); }
        auto CellMaximumBalance() const { return _cellMaximumBalance.DiscretionaryValue(); }
        auto CellAverageBalance() const { return _cellAverageBalance.DiscretionaryValue(); }

        // Gen4-only Fields
        auto DetailedStatus() const { return _detailedStatus.DiscretionaryValue(); }
        auto Gen4StateOfHealth() const { return _gen4StateOfHealth.DiscretionaryValue(); }
        auto Faults() const { return _faultFlags.DiscretionaryValue(); }
        auto Warnings() const { return _warningFlags.DiscretionaryValue(); }
        auto Gen4CellMinimumVoltage() const { return _gen4CellMinimumVoltage.DiscretionaryValue(); }
        auto Gen4CellMaximumVoltage() const { return _gen4CellMaximumVoltage.DiscretionaryValue(); }
        auto Gen4CellAverageVoltage() const { return _gen4CellAverageVoltage.DiscretionaryValue(); }
        auto Gen4CellMinimumTemperature() const { return _gen4CellMinimumTemperature.DiscretionaryValue(); }
        auto Gen4CellMaximumTemperature() const { return _gen4CellMaximumTemperature.DiscretionaryValue(); }
        auto Gen4CellAverageTemperature() const { return _gen4CellAverageTemperature.DiscretionaryValue(); }
        auto Gen4RedundancyStatus() const { return _gen4RedundancyLostStatus.DiscretionaryValue(); }
        auto Gen4BusVoltage() const { return _busVoltage.DiscretionaryValue(); }
        // Model

        /// String Operational Status
        /// Online is the string is connected to the DC-Link
        /// Pending Online if the string is in the process of connecting
        /// Offline if the string is disconnected from the DC-Link
        /// Invalid if we don't know (e.g. due to a comms fault or registers Not Fitted)
        ///
        HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;

        /// Does the string have a fault (excluding disconnector faults). We assume that if this is true,
        /// then the string will not be connecable, so will not contribute to the available capacity.
        /// Will only return true if we have the necessary sources fitted and they are functional
        ///
        bool HasStringFault() const;

        /// Does the string have a disconnector fault. Like string faults, we assume that this means the string
        /// will not be connectable, so will not contribute to the available capacity.
        /// Will only return true if we have the necessary sources fitted and they are functional
        ///
        bool HasDisconnectorFault() const;

        /// See BatteryStringController::ControllerHasLossOfRedundancy()
        bool ControllerHasLossOfRedundancy() const { return _controller.HasLossOfRedundancy(); }

        BatteryStringStatusFlags Gen4Status() const;
        StringPreChargeStatusFlags PrechargeStatus() const;
        HamJet::Types::HJTypes::Discrete HasCellsOutOfBalance() const;
        HamJet::Types::HJTypes::Discrete CellBalancingIsActive() const;

        /// Find the first fitted SoH register among gen-specific variants and convert the result to a generic percentage type.
        ///
        HamJet::Types::HJTypes::PercentageShortish StateOfHealth() const;

    private:
        HamJet::Types::HJTypes::Discrete Gen4StatusContains( HamJet::Types::CorvusESSTypes::Gen4StringStatusFlagID flag ) const;

        EnumModbusSource<HamJet::Types::CorvusESSTypes::StringStatus> _status;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _stateOfCharge;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _averageStateOfCharge;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::PercentageFine> _gen1StateOfHealth;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Voltage> _totalVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Voltage> _busVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Current> _current;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::VoltageLow> _cellMinimumVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::VoltageLow> _cellMaximumVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::VoltageLow> _cellAverageVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Temperature> _cellMinimumTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Temperature> _cellMaximumTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Temperature> _cellAverageTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _cellMinimumBalance;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _cellMaximumBalance;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _cellAverageBalance;

        UInt16ModbusSource _detailedStatus;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::Percentage> _gen4StateOfHealth;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::VoltageFine> _gen4CellMinimumVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::VoltageFine> _gen4CellMaximumVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::VoltageFine> _gen4CellAverageVoltage;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TemperatureCoarse> _gen4CellMinimumTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TemperatureCoarse> _gen4CellMaximumTemperature;
        NumericModbusSource<HamJet::Types::CorvusESSTypes::TemperatureCoarse> _gen4CellAverageTemperature;
        FlagsModbusSource<BatteryStringRedundancyStatusFlags> _gen4RedundancyLostStatus;

        // PENDING: Need to check that endianness has been handled correctly for these flags. Modbus transmits 16-bit
        // registers in big-endian byte order. But we re-assemble them to a little-endian uint16_t.
        FlagsModbusSource<Gen4StringFaultFlags> _faultFlags;
        FlagsModbusSource<Gen4StringWarningFlags> _warningFlags;

        const BatterySystemController& _controller;
    };

    using BatteryStringVec = HamJet::RTE::Collections::ReferenceVector<BatteryString, SystemConstraints::MaximumBatteryStringsPerGroup>;
    // We use a FixedSizeVector for the const variant so that we can store pointers to const objects.
    using ConstBatteryStringVec = HamJet::RTE::Collections::FixedSizeVector<const CorvusESS::BatteryString*, SystemConstraints::MaximumBatteryStringsPerGroup>;

    class BatteryStringGroup
    {
    public:
        using BatteryStackVec = HamJet::RTE::Collections::ReferenceVector<BatteryStack, SystemConstraints::MaximumBatteryStacksPerGroup>;

        // Construct a Corvus BatteryStringGroup with an associated BatterySystemController, and an optional backup.
        explicit BatteryStringGroup( uint8_t stringGroupIndex, BatterySystemController& bsc, BackupBatterySystemController* pbackup ) :
            _stringGroupIndex( stringGroupIndex ),
            _strings(),
            _batterySystemController( bsc ),
            _pbackupBatterySystemController( pbackup )
        { }

        void AddBatteryString( BatteryString& batteryString );
        void AddBatteryStack( BatteryStack& batteryStack );

        uint8_t StringGroupIndex() const { return _stringGroupIndex; }

        const BatteryStringVec& BatteryStrings() const { return _strings; }
        BatteryStringVec& BatteryStrings() { return _strings; }

        const BatteryStackVec& BatteryStacks() const { return _stacks; }
        BatteryStackVec& BatteryStacks() { return _stacks; }

        const HamJet::Models::System::CorvusESS::BatterySystemController& BatterySystemController() const { return _batterySystemController; }
        HamJet::Models::System::CorvusESS::BatterySystemController& BatterySystemController() { return _batterySystemController; }

        const HamJet::Models::System::CorvusESS::BackupBatterySystemController* BackupBatterySystemController() const { return _pbackupBatterySystemController; }
        HamJet::Models::System::CorvusESS::BackupBatterySystemController* BackupBatterySystemController() { return _pbackupBatterySystemController; }

        /// Online if any string is online, else
        /// PendingOnline if any string is pending online, else
        /// Offline if all strings are offline, else
        /// Invalid if we don't know the state of ANY string (e.g. due to a comms fault or missing registers)
        ///
        HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;

        /// Returns true if any string or disconnector in this string-group has a fault
        /// or if the battery system controller has a fault.
        ///
        bool HasFault() const;

        /// Returns true if any string in this string-group is under local control
        ///
        bool IsInLocal() const;

    private:
        uint8_t _stringGroupIndex;
        BatteryStringVec _strings;
        BatteryStackVec _stacks;
        HamJet::Models::System::CorvusESS::BatterySystemController& _batterySystemController;
        HamJet::Models::System::CorvusESS::BackupBatterySystemController* _pbackupBatterySystemController;
    };
}
