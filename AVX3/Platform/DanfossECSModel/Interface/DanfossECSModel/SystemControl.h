/// SystemControl in the Danfoss ECS model
///
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"
#include "HJDataUtilities/Discretionary.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ModbusSource.h"

#include "SystemModelBase/IndexedSystemFunction.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSTypes/Types.h"

namespace HamJet::Models::System::DanfossECS
{
    class DanfossECSModel;

    class SystemControl : public IndexedSystemFunction
    {
    public:
        using BindingFields = HamJet::Types::DanfossECSTypes::SystemControllerBinding2::Fields;
        using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::SystemControllerBinding2>;

        SystemControl( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                       const Binder& binder,
                       HamJet::Comms::Modbus::ModbusTCPClient& client,
                       HamJet::Comms::Modbus::ModbusTCPClient& highRateClient ) :
            IndexedSystemFunction{ globalIndex },
            // Sources:
            _fuseStatus{ binder.BindRegister( BindingFields::FuseStatus ), client },
            _acIsolatorStatus{ binder.BindRegister( BindingFields::ACIsolatorStatus ), client },
            _vesselWarnings{ binder.BindRegister( BindingFields::VesselWarnings ), client },
            _manualEnableStatus{ binder.BindRegister( BindingFields::ManualEnableStatus ), client },
            _manualDisableStatus{ binder.BindRegister( BindingFields::ManualDisableStatus ), client },
            _fuseWarnings{ binder.BindRegister( BindingFields::FuseWarnings ), client },
            _alarmStatusWord{ binder.BindRegister( BindingFields::AlarmStatusWord ), client },
            _socHighLimit{ binder.BindRegister( BindingFields::SOCHighLimit ), client},
            _socLowLimit{ binder.BindRegister( BindingFields::SOCLowLimit ), client},
            _socLowLowLimit{ binder.BindRegister( BindingFields::SOCLowLowLimit ), client},
            _batteryConnectionMode{ binder.BindRegister( BindingFields::BatteryConnectionMode ), client },
            _currentVesselMode{ binder.BindRegister( BindingFields::CurrentVesselMode ), client },
            _vesselModeFeedback{ binder.BindRegister( BindingFields::VesselModeFeedback ), client },
            _vesselModeChangeNotCompleted{ binder.BindRegister( BindingFields::VesselModeChangeNotCompleted ), client },
            _allowedVesselModes{ binder.BindRegister( BindingFields::AllowedVesselModes ), client },
            _fallbackMode{ binder.BindRegister( BindingFields::FallbackMode ), client },
            _vesselStatusWord1{ binder.BindRegister( BindingFields::VesselStatusWord1 ), client },
            _shoreModeStatus{ binder.BindRegister( BindingFields::ShoreModeStatus ), client },
            _storeDCCurrentLimitBuck{ binder.BindRegister( BindingFields::StoreDCCurrentLimitBuck ), highRateClient },
            _modeResetFeedback{ binder.BindRegister( BindingFields::ModeResetFeedback ), client },
            // Sinks:
            _iasStatusWord{ binder.BindRegister( BindingFields::IASStatusWord ), client },
            _vesselResetFaultsRequest{ binder.BindRegister( BindingFields::VesselResetFaultsRequest ), client },
            _moduleManualEnableRequest{ binder.BindRegister( BindingFields::ModuleManualEnableRequest ), client },
            _moduleManualDisableRequest{ binder.BindRegister( BindingFields::ModuleManualDisableRequest ), client },
            _iasLiveCounter{ binder.BindRegister( BindingFields::IASLiveCounter ), client },
            _socHighLimitCommand{ binder.BindRegister( BindingFields::SOCHighLimitCommand ), client },
            _socLowLimitCommand{ binder.BindRegister( BindingFields::SOCLowLimitCommand ), client },
            _socLowLowLimitCommand{ binder.BindRegister( BindingFields::SOCLowLowLimitCommand ), client },
            _batteryConnectionModeCommand{ binder.BindRegister( BindingFields::BatteryConnectionModeCommand ), client },
            _seriesModeCommand{ binder.BindRegister( BindingFields::SeriesModeCommand ), client },
            _gensetPowerLimitForConstantLoadMode{ binder.BindRegister( BindingFields::GensetPowerLimitForConstantLoadMode ), client },
            _shoreModeRequest{ binder.BindRegister( BindingFields::ShoreModeRequest ), client },
            _modeResetCommand{ binder.BindRegister( BindingFields::ModeReset ), client },
            _minimumNumberOfGensetsCommand{ binder.BindRegister( BindingFields::MinimumNumberOfGensetsCommand ), client },
            _totalESSChargePowerLimit{ binder.BindRegister( BindingFields::TotalESSChargePowerLimit), client },
            _pparentSystem{ nullptr }
        {
        }

        /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
        /// and other Source Owners they own.
        /// @see HamJet::RTE::Patterns::IHost::Host()
        ///
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override
        {
            return visitor.Visit( *this );
        }

        // Properties

        // Sources
        auto SOCHighLimit() const { return _socHighLimit.DiscretionaryValue(); }
        auto SOCLowLimit() const { return _socLowLimit.DiscretionaryValue(); }
        auto SOCLowLowLimit() const { return _socLowLowLimit.DiscretionaryValue(); }

        /// The current vessel mode - we would call this Mode Feedback.
        /// May not represent any emergency actions taken to keep the DC-Link energised
        ///
        auto CurrentVesselMode() const { return _currentVesselMode.DiscretionaryValue(); }

        /// The last mode command that the ECS received. It may not have acted on it,
        /// depending on mode availability. NOT necessarily the mode that the vessel is
        /// currently in - use CurrentVesselMode for that.
        ///
        auto VesselModeFeedback() const { return _vesselModeFeedback.DiscretionaryValue(); }

        /// Non-zero when a transition is in progress
        /// Set to zero when the transition has completed - successfully or not
        ///
        auto VesselModeChangeNotCompleted() const { return _vesselModeChangeNotCompleted.DiscretionaryValue(); }

        ManualEnableStatusFlags ManualEnableStatus() const { return _manualEnableStatus.Value({}); }
        ManualDisableStatusFlags ManualDisableStatus() const { return _manualDisableStatus.Value({}); }
        ModeStatusFlags AllowedVesselModes() const { return _allowedVesselModes.Value( {} ); }
        auto FallbackMode() const { return _fallbackMode.DiscretionaryValue(); }
        VesselStatus1Flags VesselStatusWord1() const { return _vesselStatusWord1.Value( {} ); }
        auto BatteryConnectionMode() const { return _batteryConnectionMode.DiscretionaryValue(); }
        auto FuseStatus() const { return _fuseStatus.DiscretionaryValue(); }
        bool ACIsolatorStatusIsFitted() const { return _acIsolatorStatus.IsFitted(); }
        ACIsolatorStatusFlags ACIsolatorStatus() const { return _acIsolatorStatus.Value( {} ); }
        VesselWarningsFlags VesselWarnings() const { return _vesselWarnings.Value( {} ); }
        auto FuseWarnings() const { return _fuseWarnings.DiscretionaryValue(); }
        AlarmStatusFlags AlarmStatusWord() const { return _alarmStatusWord.Value( {} ); }
        auto ShoreModeStatus() const { return _shoreModeStatus.DiscretionaryValue(); }
        auto StoreDCCurrentLimitBuck() const { return _storeDCCurrentLimitBuck.DiscretionaryValue(); }

        /// This mirrors the last Mode Reset Command that the ECS received
        ///
        auto ModeResetFeedback() const { return _modeResetFeedback.DiscretionaryValue(); }

        // Sinks
        GenericSink<uint16_t>& IASStatusWord() { return _iasStatusWord; }
        GenericSink<uint16_t>& VesselResetFaultsRequest() { return _vesselResetFaultsRequest; }
        GenericSink<HamJet::Types::DanfossECSTypes::Percentage>& SOCHighLimitCommand() { return _socHighLimitCommand; }
        GenericSink<HamJet::Types::DanfossECSTypes::Percentage>& SOCLowLimitCommand() { return _socLowLimitCommand; }
        GenericSink<HamJet::Types::DanfossECSTypes::Percentage>& SOCLowLowLimitCommand() { return _socLowLowLimitCommand; }
        GenericSink<HamJet::Types::DanfossECSTypes::BatteryConnectionMode>& BatteryConnectionModeCommand() { return _batteryConnectionModeCommand; }
        GenericSink<uint16_t>& ModuleManualEnableRequest() { return _moduleManualEnableRequest; }
        GenericSink<uint16_t>& ModuleManualDisableRequest() { return _moduleManualDisableRequest; }
        GenericSink<uint16_t>& IASLiveCounter() { return _iasLiveCounter; }
        GenericSink<HamJet::Types::DanfossECSTypes::SeriesMode>& SeriesModeCommand() { return _seriesModeCommand; }
        const GenericSink<HamJet::Types::DanfossECSTypes::SeriesMode>& SeriesModeCommand() const { return _seriesModeCommand; }
        GenericSink<HamJet::Types::DanfossECSTypes::Power>& GensetPowerLimitForConstantLoadMode() { return _gensetPowerLimitForConstantLoadMode; }
        GenericSink<uint16_t>& ShoreModeRequest() { return _shoreModeRequest; }
        GenericSink<HamJet::Types::DanfossECSTypes::ModeResetCommand>& ModeResetCommand() { return _modeResetCommand; }
        GenericSink<uint16_t>& MinimumNumberOfGensetsCommand() { return _minimumNumberOfGensetsCommand; }
        GenericSink<HamJet::Types::DanfossECSTypes::Power>& TotalESSChargePowerLimit() { return _totalESSChargePowerLimit; }

        // Model
        void SetParentSystem( DanfossECSModel& parentSystem );
        DanfossECSModel* ParentSystem() const { return _pparentSystem; }

    private:
        // Properties

        // Sources
        FlagsModbusSource<FuseStatusFlags> _fuseStatus;
        FlagsModbusSource<ACIsolatorStatusFlags> _acIsolatorStatus;
        FlagsModbusSource<VesselWarningsFlags> _vesselWarnings;
        FlagsModbusSource<ManualEnableStatusFlags> _manualEnableStatus;
        FlagsModbusSource<ManualDisableStatusFlags> _manualDisableStatus;
        FlagsModbusSource<FuseWarningsFlags> _fuseWarnings;
        FlagsModbusSource<AlarmStatusFlags> _alarmStatusWord;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _socHighLimit;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _socLowLimit;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _socLowLowLimit;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::BatteryConnectionMode> _batteryConnectionMode;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::SeriesMode> _currentVesselMode;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::SeriesMode> _vesselModeFeedback;
        UInt16ModbusSource _vesselModeChangeNotCompleted;
        FlagsModbusSource<ModeStatusFlags> _allowedVesselModes;
        UInt16ModbusSource _fallbackMode;
        FlagsModbusSource<VesselStatus1Flags> _vesselStatusWord1;
        UInt16ModbusSource _shoreModeStatus;
        NumericModbusSource<HamJet::Types::DanfossECSTypes::Current> _storeDCCurrentLimitBuck;
        EnumModbusSource<HamJet::Types::DanfossECSTypes::ModeResetCommand> _modeResetFeedback;

        // Sinks
        WriteableUInt16ModbusSource _iasStatusWord;
        WriteableUInt16ModbusSource _vesselResetFaultsRequest;
        WriteableUInt16ModbusSource _moduleManualEnableRequest;
        WriteableUInt16ModbusSource _moduleManualDisableRequest;
        WriteableUInt16ModbusSource _iasLiveCounter;
        WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _socHighLimitCommand;
        WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _socLowLimitCommand;
        WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _socLowLowLimitCommand;
        WriteableEnumModbusSource<HamJet::Types::DanfossECSTypes::BatteryConnectionMode> _batteryConnectionModeCommand;
        WriteableEnumModbusSource<HamJet::Types::DanfossECSTypes::SeriesMode> _seriesModeCommand;
        WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::Power> _gensetPowerLimitForConstantLoadMode;
        WriteableUInt16ModbusSource _shoreModeRequest;
        WriteableEnumModbusSource<HamJet::Types::DanfossECSTypes::ModeResetCommand> _modeResetCommand;
        WriteableUInt16ModbusSource _minimumNumberOfGensetsCommand;
        WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::Power> _totalESSChargePowerLimit;

        // Model
        DanfossECSModel* _pparentSystem;
    };
}

