#pragma once

#include  "ResetRequest.h"
#include  "ResetRequester.h"
#include  "HJTypes/Types.h"
#include  "NMEA2000Types/Types.h"
#include  "HJDataUtilities/Builder.h"
#include  "SystemModelBase/ModbusSource.h"
#include  "SystemModelBase/PropulsionLineMap.h"
#include  "DanfossECSModel/SystemConstraints.h"
#include  "DanfossECSModel/ControlModule.h"
#include  "CorvusESSModel/SystemConstraints.h"
#include  "AVX3SystemModel/Layout/ElectricalSystemController.h"

namespace AVX3
{
    class DanfossControlModuleManager
    {
    public:

        DanfossControlModuleManager();
        ~DanfossControlModuleManager() = default;

        /// Handle a reset request
        /// Returns true if the reset was handled, false otherwise
        ///
        bool HandleResetRequest( const ResetRequest& request );

        HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement HandleOverrideCommand( HamJet::Types::HJTypes::ElectricalSystemFunction function,
                                                                                       HamJet::Types::HJTypes::ElectricalSystemScope scope,
                                                                                       HamJet::Types::HJTypes::InstanceLonger instance,
                                                                                       uint16_t resetCommand, uint16_t manualCommand );

        void Tick( bool commandingIsAllowed );

    private:
        static constexpr bool _Trace = true;

        class DanfossModuleController
        {
        public:
            virtual void Tick( bool canWrite, bool commandingIsAllowed ) = 0;
            virtual bool HandleOverrideCommand( uint16_t resetCommand, uint16_t manualCommand ) { return false; }

            void RequestReset()
            {
                _requester.RequestReset();
            }

        protected:
            ResetRequester _requester;
            static constexpr uint32_t _resetCommand = BIT_ID_VALUE_UNSIGNED( static_cast<uint32_t>( HamJet::Types::DanfossECSTypes::ModuleResetCommandFlagID::Reset ) );
        };


        class V1DanfossModuleController : public DanfossModuleController
        {
        public:
            V1DanfossModuleController( HamJet::Models::System::GenericSink<uint16_t>& resetRequestSource );

            void Tick( bool canWrite, bool commandingIsAllowed ) override;

        private:

            HamJet::Models::System::GenericSink<uint16_t>& _resetRequestSink;
        };

        class V2DanfossModuleController : public DanfossModuleController
        {
        public:
            V2DanfossModuleController( HamJet::Models::System::DanfossECS::ControlModule& module );

            void Tick( bool canWrite, bool commandingIsAllowed ) override;
            bool HandleOverrideCommand( uint16_t resetCommand, uint16_t manualCommand ) override;

        private:
            static constexpr uint32_t _CommandExpiryTime = 30'000;

            HamJet::RTE::Timing::ExpiryTimer _commandExpiryTimer;
            HamJet::Models::System::DanfossECS::ControlModule& _module;
        };

        using ModuleControllerBuilder = HamJet::Data::Utilities::Builder<DanfossModuleController, V1DanfossModuleController, V2DanfossModuleController>;

        using PropulsionLineSpecificRequesterBuilder = HamJet::Models::System::PropulsionLineSpecific<ModuleControllerBuilder>;

        // Helper functions. These could be in the anonymous namespace, except that they need
        // access to the private Requester implementations
        static HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement HandleOverrideCommand( ModuleControllerBuilder& requester,
                                                                                              uint16_t resetCommand, uint16_t manualCommand,
                                                                                              bool requireMux );
        static void TickIfExists( ModuleControllerBuilder& requester, bool canWrite, bool commandingIsAllowed );
        static bool ResetIfExists( ModuleControllerBuilder& requester, bool canWrite );
        static bool ResetIfExistsWithWrite( ModuleControllerBuilder& requester );

        // For V1, there were no control modules, and we only had the ability to reset
        // the whole system. Since there will only ever be one of those, we handle this one manually
        ModuleControllerBuilder _systemReset;

        ModuleControllerBuilder _gensetReset;

        PropulsionLineSpecificRequesterBuilder _propulsionLineReset;
        static_assert( HamJet::Models::System::DanfossECS::SystemConstraints::MaximumEnergyStorageSystems == 1,
                       "Invalid assumption about number of ESSes per ESIU when sizing and indexing _batteryStringGroupReset" );
        static constexpr uint32_t _MaxBatteryStringGroups = HamJet::Models::System::DanfossECS::SystemConstraints::MaximumBatteryStringGroupsPerEnergyStorageSystem;
        ModuleControllerBuilder _batteryStringGroupReset[_MaxBatteryStringGroups];

        static constexpr uint32_t _MaxHouseLoads = HamJet::Models::System::DanfossECS::SystemConstraints::MaximumHouseLoads;
        ModuleControllerBuilder _houseLoadReset[_MaxHouseLoads];

        HamJet::Types::HJTypes::ElectricalSystemScope _electricalSystemScope;
    };
}
