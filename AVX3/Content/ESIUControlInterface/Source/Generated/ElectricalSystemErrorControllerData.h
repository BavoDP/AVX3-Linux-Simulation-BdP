///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/ErrorControllerData.h.tmpl -o Source/Generated/ElectricalSystemErrorControllerData.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Collections/FlatMultiMap.h"

#include "Cyclers.h"
#include "ErrorControllerData.h"
#include "ElectricalSystemFaultCache.h"
#include "ErrorController.h"
#include "MaskedErrors.h"

namespace AVX3
{
    class ElectricalSystemErrorControllerData : public IErrorControllerData
    {
    public:
        using ErrorIDT = HamJet::Types::AVX3Types::ElectricalSystemErrorID;
        using ErrorPageT = HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage;
        using SubCodeKeyT = typename std::remove_all_extents<decltype( ErrorPageT().ErrorSubCodes )>::type;
        using ErrorDataSubCodeT = decltype( ErrorData::SubCode );
        using ErrorListItem = Error<ErrorIDT, SubCodeKeyT>;

        ElectricalSystemErrorControllerData() = default;

        // Interface implementation:
        bool UpdatePrevailingErrors() override;
        uint32_t PrevailingErrorCount() const override { return _prevailingErrors.Count(); };
        void ResetPrevailingErrors() { _prevailingErrors.Clear(); };
        uint32_t ErrorsPerPage() const override { return ErrorPageT::ErrorIDsCapacity; };
        bool ShouldSend() const override { return true; };
        HamJet::Protocols::BaseProtocol::IParameterGroup& ErrorPage( uint_fast8_t pageIndex ) override;
        virtual void RemoveHealedErrors() override;

        static constexpr uint32_t _MaxErrorCount = ErrorPageT::ErrorIDsCapacity * ( ErrorPageT::MaxErrorPage + 1 );

        /// Configure which sets of error checkers to use
        ///
        void Configure( bool useCorvusErrorCheckers, bool useDanfossErrorCheckers, bool useHJECSErrorCheckers, bool useInTechErrorCheckers, bool useXCPErrorCheckers );

    private:
        // For Errors that can contain masks, the Checker will call RecordPotentiallyMaskedErrorIsActive (regardless of whether the Checker has any masks of its own),
        // and if it does detect one of its masking conditions is met, it will call RecordErrorIsMasked.
        // We need to maintain the set of subcodes for each Error that is masked by this mechanism here.
        // This is always critically sized based on actual need:
        static constexpr uint32_t _MaximumMaskedErrors =
        {
            // BatteryCellTemperatureCriticallyHigh
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryCellTemperatureHigh
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryCellVoltageHigh
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryCellVoltageHighWarning
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryCellVoltageLow
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryCellVoltageLowWarning
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryContactorFault
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryControlModuleTripped
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryControllerRedundancyLost
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryConverterTripped
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryCurrentHighWarning
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryEmergencyStopActivated
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryGroundFault
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryHVILStringConnector
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryInternalCommsLost
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryLowTemperatureChargeCurrentHigh
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatterySafetyShutdown
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // BatteryTripped
            BatteryStringGroupCycler::MaximumCountPerInterface +
            // DCLinkInsulationMonitorDisabledUnexpectedly
            ElectricalSystemCycler::MaximumCountPerInterface +
            // DCLinkVoltageHighWarning
            ElectricalSystemCycler::MaximumCountPerInterface +
            // DCLinkVoltageLowWarning
            ElectricalSystemCycler::MaximumCountPerInterface +
            // ElectricMachineRPMChangedUnexpectedly
            ElectricPropulsionLineCycler::MaximumCountPerInterface +
            // ElectricMachineRPMNotFollowingUp
            ElectricPropulsionLineCycler::MaximumCountPerInterface +
            // GeneratorControlModuleTripped
            GensetCycler::MaximumCountPerInterface +
            // GeneratorEngineNoLongerReadyWarning
            GensetCycler::MaximumCountPerInterface +
            // GeneratorInverterTripped
            GensetInverterCycler::MaximumCountPerInterface +
            // HouseLoadControlModuleTripped
            HouseLoadCycler::MaximumCountPerInterface +
            // HouseLoadInverterTripped
            HouseLoadInverterCycler::MaximumCountPerInterface +
            // PropulsionControlModuleTripped
            ElectricPropulsionLineCycler::MaximumCountPerInterface +
            // PropulsionInverterHardware
            PropulsionInverterCycler::MaximumCountPerInterface +
            // PropulsionInverterTripped
            PropulsionInverterCycler::MaximumCountPerInterface
        };

        // Checker functions:
        void CheckAVX3Errors();
        void CheckCorvusErrors();
        void CheckDanfossErrors();
        void CheckHJECSErrors();
        void CheckInTechErrors();
        void CheckXCPErrors();
        void RecordErrorIsActive( ErrorIDT error, SubCodeKeyT subCode );

        /// Errors that can be masked must call this function, rather than RecordErrorIsActive.
        /// This ensures that the mask is checked, and a delay is applied to resolve possible races between Errors and their masking conditions.
        /// Errors that cannot be masked must call RecordErrorIsActive directly.
        ///
        void RecordPotentiallyMaskedErrorIsActive( ErrorIDT error, SubCodeKeyT subCode );

        void RecordErrorIsMasked( ErrorIDT error, SubCodeKeyT subCode );

        /// Errors that may be masked are delayed for a short time, for two reasons:
        /// 1) On a condition for an Error becoming present, we want to give any Masks a chance to be detected first.
        /// 2) On a condition for a Mask healing, we want to give the Error condition a chance to heal as well.
        /// See http://hamctl/trac/ticket/10474
        /// PENDING: This could be made configurable:
        static constexpr uint32_t _MaskedErrorDelayTime = 5'000;
        static constexpr uint32_t _TicksForMaskedErrorDelay = _MaskedErrorDelayTime / ErrorController::ErrorControllerPollIntervalInMs;
        static_assert( _TicksForMaskedErrorDelay <= UINT8_MAX );

        MaskedErrors<ErrorIDT, SubCodeKeyT, _TicksForMaskedErrorDelay, _MaximumMaskedErrors> _maskedErrors;
        HamJet::RTE::Collections::FixedSizeList<ErrorListItem, _MaxErrorCount> _prevailingErrors;
        ErrorPageT _errorPage;
        bool _changed = false;

        bool _useCorvusErrorCheckers = false;
        bool _useDanfossErrorCheckers = false;
        bool _useHJECSErrorCheckers = false;
        bool _useInTechErrorCheckers = false;
        bool _useXCPErrorCheckers = false;
    };

}