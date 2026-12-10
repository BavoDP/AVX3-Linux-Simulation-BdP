/// Interface to a Danfoss electric machine via the Danfoss ECS Model
///

#pragma once

#include <stdint.h>

#include "DanfossECSModel/ElectricPropulsionLine.h"
#include "DanfossECSTypes/Types.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"

#include "OperatingConditionSTM.h"
#include "PulsedOutput.h"

#include "ElectricMachineInterface.h"

namespace AVX3
{
class DanfossElectricMachineInterface : public ElectricMachineInterface
{
public:
    explicit DanfossElectricMachineInterface( HamJet::Types::HJTypes::PropulsionLineLocation location );
    ~DanfossElectricMachineInterface() override = default;

    void Tick() override;

    bool PropulsionPowerLimitIsActive() const override;


    bool SetElectricMachineOutput( HamJet::Types::HJTypes::ElectricMachineMode& mode,
                                   HamJet::Types::HJTypes::RPMBipolar rpm,
                                   HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                                   HamJet::Types::HJTypes::TorqueBipolar torque ) override;

    void PopulateElectricMachineFeedback( HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) override;


private:
    static constexpr uint32_t _RCSRequestControlToggleTime = 1000;
    static constexpr uint32_t _ForceReferencesZeroAfterChangeMs = 500;

    // According to AM@Danfoss, the ECS triggers on rising edges of the Remote Control request registers,
    // so if remote control is lost for some reason (e.g. Pline in local, ECS reset) we need to re-assert control by
    // changing the registers from 0 to 1 - and this needs to be done on a per-pline basis.
    // We achieve this by toggling the registers on and off each second while the Remote Control Status is not where we want it.
    using PulseTimeTickCountU8 = uint8_t;
    static_assert( ( _RCSRequestControlToggleTime / ExpectedTickRate ) <= std::numeric_limits<PulseTimeTickCountU8>::max() );
    static constexpr PulseTimeTickCountU8 _PulseTimeInTicks = ( _RCSRequestControlToggleTime / ExpectedTickRate );

    // From Danfoss 1s is sufficient to allow ECS to see a toggle.
    static constexpr uint32_t _PulseInactiveTimeMs = 1000;

    static constexpr uint32_t _MillisecondsPerLiveCounterIncrement = 500;
    static constexpr uint32_t _TicksPerLiveCounterIncrement = ( _MillisecondsPerLiveCounterIncrement / ExpectedTickRate );

    bool ShouldForceReferencesZero( const HamJet::Types::HJTypes::ElectricMachineMode modeFeedback );
    void SetRCSStart( HamJet::Models::System::DanfossECS::ElectricPropulsionLine& pline, bool wantStart );

    // Note: Access to the Propulsion-Line is const as the actual writing of registers is deferred to Tick()
    void UpdateRemoteControlRequest( const HamJet::Models::System::DanfossECS::ElectricPropulsionLine& electricPropulsionLine,
                                     bool requestControl );

    // A simple "glitch filter" that latches to the last valid value,
    // allowing a small number of invalid values before accepting a new invalid value.
    // This is designed to prevent transient "Electric Machine Feedback" alarms.
    // Analysis of ElectricMachineFeedback logs from F2569 show that occasionally ONE
    // of Power, Torque or RPM will report an invalid value for a single message.
    // It is impossible for this to be due to source expiry because all three
    // are read in the same read operation from the ECS (and updated together on this thread),
    // so if the first is expired then all three will be expired.
    // There could be a subtle bug in our code, but attempts to find this have proven unsuccessful.
    // The most likely explanation is that occasionally Danfoss respond with Invalid data for a single register for a single read.
    // To prevent this causing spurious alarms, we latch the last valid value, and allow up to 2 consecutive invalid values.
    // See http://hamctl/trac/ticket/10468
    // PENDING - Move this somewhere common
    template<typename ValueT>
    class GlitchFilter
    {
    public:
        GlitchFilter() = default;

        void Update( ValueT newValue )
        {
            if ( !HamJet::Types::IsValid( newValue ) )
            {
                if ( _invalidCount >= _AllowedInvalidCount )
                {
                    _value = newValue;
                }
                else
                {
                    // Invalid, but less than the invalid count, so leave _value at the latched value
                    _invalidCount++;
                }
            }
            else
            {
                _value = newValue;
                _invalidCount = 0;
            }
        }

        ValueT Value() const { return _value; }

    private:
        static constexpr uint32_t _AllowedInvalidCount = 2;

        ValueT _value = HamJet::Types::Default<ValueT>();
        uint8_t _invalidCount = 0;
    };

    GlitchFilter<HamJet::Types::HJTypes::RPMBipolar> _rpmFeedback;
    GlitchFilter<HamJet::Types::HJTypes::PowerUltraHighBipolar> _powerFeedback;
    GlitchFilter<HamJet::Types::HJTypes::TorqueBipolar> _torqueFeedback;

    HamJet::RTE::Timing::ExpiryTimer _forceReferencesZeroTimer;
    HamJet::Types::HJTypes::ElectricMachineMode _lastKnownMode;

    RepeatingPulsedOutput<PulseTimeTickCountU8> _remoteControlRequest;

    uint32_t _tickCounter;
    uint16_t _liveCounter;
};

}
