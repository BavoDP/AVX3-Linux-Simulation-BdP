#pragma once

#include <optional>

#include "AVX3Types/Types.h"
#include "HamRTime/Collections/Span.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Utilities.h"
#include "HJDataUtilities/BooleanLookup.h"
#include "HJTypes/Types.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"

#include "ESIUControlInterfaceParameters.h"
#include "StartStopRequest.h"

namespace AVX3
{

    using GensetStopAllowedLookup = HamJet::Data::Utilities::BooleanLookup<HamJet::Types::HJTypes::PowerUltraHigh,
        ESIUControlInterfaceParameters::GensetPowerCurvePointCapacity>;

    class DanfossSeriesHybridOutput
    {
    public:
        struct Outputs
        {
            Outputs( HamJet::Types::DanfossECSTypes::SeriesMode mode,
                     HamJet::Types::DanfossECSTypes::Power gensetPower,
                     HamJet::Types::AVX3Types::GensetContributionStrategy strategy ) :
                _mode( mode ),
                _gensetPower( gensetPower ),
                _strategy( strategy )
            { }

            HamJet::Types::DanfossECSTypes::SeriesMode Mode() const { return _mode; }
            HamJet::Types::DanfossECSTypes::Power GensetPower() const { return _gensetPower; }
            HamJet::Types::AVX3Types::GensetContributionStrategy Strategy() const { return _strategy; }

        private:
            HamJet::Types::DanfossECSTypes::SeriesMode _mode;
            HamJet::Types::DanfossECSTypes::Power _gensetPower;
            HamJet::Types::AVX3Types::GensetContributionStrategy _strategy;
        };

        std::optional<Outputs> Output() const { return _outputs; }

        /// It is expected that the caller will clear a genset warm-up request if a call is made to
        /// Update with gensetWarmUpIsRequested=true, that doesn't result in Genset Warm-Up being active.
        /// This case means that Genset Warm-Up wasn't available and it needs to be denied or cancelled.
        ///
        bool GensetWarmUpIsActive() const
        {
            return _gensetWarmUpIsIndefinitelyActive ||
                   _gensetWarmUpTimer.IsActive();
        }

        void Update( bool ecsIsOnline,
                     HamJet::Types::HJTypes::OperationalStatus dcLinkStatus,
                     HamJet::Models::System::DanfossECS::ModeStatusFlags availableModes,
                     std::optional<StartStopType> startStop,
                     HamJet::Types::HJTypes::Discrete batteryDischargeIsAllowed,
                     HamJet::Types::AVX3Types::GensetContributionStrategy gensetContributionStrategy,
                     HamJet::Types::HJTypes::PowerUltraHigh propulsionConsumption,
                     bool gensetWarmUpIsRequested,
                     bool forceDieselElectric );

        // We prevent the Genset from stopping when the Genset Power demand is zero but the
        // Propulsion Power Demand isn't yet far enough away from an area where it is non-zero.
        // We achieve this by generating a Genset Stop Is Allowed Lookup, applying the given hysteresis
        // to areas on the genset curve where the Genset Power demand is 0.
        // Could be in the anonymous namespace in the cpp file, but exposed for Unit Testing
        static GensetStopAllowedLookup BuildGensetStopAllowedLookup( HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::PropulsionPowerGensetContributionPair*> gensetCurve,
                                                                     HamJet::Types::HJTypes::PowerUltraHigh hysteresis );

        /// Get the maximum power that can be demanded from the Genset.
        /// Guaranteed to always be Valid: If a value cannot be calculated, returns Zero<Power> instead.
        ///
        static HamJet::Types::DanfossECSTypes::Power GensetMaximumPower();

    private:
        static constexpr bool _Trace = true;

        void SetOff();
        void SetElectric();

        /// Set Hybrid output with a given Genset Power
        /// Will *always* set Hybrid output mode, even if the power is zero
        ///
        void SetHybrid( HamJet::Types::DanfossECSTypes::Power gensetPower );

        /// Set output with a given Genset Contribution Strategy
        /// Note this may result in setting the actual mode output to either Electric or Hybrid
        /// depending on whether the Genset Curve returns zero and the hysteresis applied
        ///
        void SetHybridOrElectric( HamJet::Types::AVX3Types::GensetContributionStrategy gensetContributionStrategy,
                                  HamJet::Types::HJTypes::PowerUltraHigh propulsionConsumption );

        void SetDieselElectric( HamJet::Types::DanfossECSTypes::Power gensetPower );
        void SetDieselElectric( HamJet::Types::AVX3Types::GensetContributionStrategy gensetContributionStrategy,
                                HamJet::Types::HJTypes::PowerUltraHigh propulsionConsumption );
        void SetShoreCharging();

        HamJet::Types::DanfossECSTypes::Power DetermineGensetPower( HamJet::Types::AVX3Types::GensetContributionStrategy gensetContributionStrategy,
                                                                    HamJet::Types::HJTypes::PowerUltraHigh propulsionConsumption,
                                                                    bool gensetStrategyChanged, bool wereDemandingGenset );

        std::optional<Outputs> _outputs;

        HamJet::RTE::Timing::ExpiryTimer _gensetStartDelayTimer;
        HamJet::RTE::Timing::ExpiryTimer _gensetStopDelayTimer;
        HamJet::RTE::Timing::ExpiryTimer _gensetWarmUpTimer;
        bool _gensetWarmUpIsIndefinitelyActive;
    };
}
