/// A singleton class with a static interface to manage the power supplies of a unit.
/// Not all units will initialise this. But it's common so it can be handled in a common way.
/// This interface is designed for use by the CommonCommandHandler, so needs to be able to be used
/// to shut down entire subsystems with a "shotgun" style HWV Command block.
///

#pragma once

#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Collections/Array.h"
#include "HJHAL/HAL.h"

namespace AVX3
{
    /// Each Power Supply has a role. Note that some Roles are fulfilled by multiple (A/B redundant) Power Supplies.
    /// These are the "Magic Numbers" used with the "cycle=" HWV Command.
    enum class PowerSupplyRole : uint8_t
    {
        // Sending cycle=0 will power cycle ALL configured power supplies for all units that have a Power Supply Manager.
        All = 0,
        // VCUs can shut down power to the:
        RingCrossBus = 1,
        ExtensionBus = 2,
        // PCUs can shut down power to the:
        RemoteSystem = 3,
        PropulsionLine = 4,
        Local = 5,
        // The PCU can also shut down the A/B Battery power supplies, but that's handled by the BatteryInputManager so don't mess with those.
        // PENDING: The PCU can also shut down power to the GB circuitry but there's no use case for power cycling that (yet...)
        // PENDING: Other Power Supplies can be switched off (eg NTU, HRIU) but add them when you need them
    };

    enum class ActiveSense : uint8_t
    {
        Shutdown,
        Enable
    };

    struct PowerSupply
    {
        const PowerSupplyRole Role;
        const HamJet::Drivers::HWMap::OutputPin ShutdownPin;
        const ActiveSense Sense;
    };

    template<uint32_t Capacity>
    using PowerSupplies = HamJet::RTE::Collections::FixedSizeArray<PowerSupply, Capacity>;

    /// This is privately a Highlander. There can be only one, but other classes don't need to access the instance directly.
    class PowerSupplyManager : private HamJet::RTE::Patterns::Highlander<PowerSupplyManager>
    {
    public:
        /// Instantiate and initialise a singleton with everything it needs to know about the Power Supplies controlled by this application.
        /// It is assumed that setting these pins "active" will shut down power, and leaving them "inactive" will keep power flowing.
        ///
        /// Creates PowerSwitches for the PowerSupplies given, the lifetime doesn't need to be extended after this call.
        ///
        /// If this is never instantiated in an application, the static functions will safely do nothing.
        ///
        PowerSupplyManager( const HamJet::RTE::Collections::Array<PowerSupply>& powerSupplies );

        /// Tick to allow the shutdown to last long enough to make sure everything powers down.
        /// We don't need a super fast response, as long as it's reliable.
        ///
        /// @attribute Handler(CommandTick, 2000)
        ///
        static void Tick();

        /// Start a power cycle for the given Power Supply Role. Automatically turns it back on after 1 tick.
        ///
        /// This does result in a more complicated implementation than a more flexible Power On/Power Off interface,
        /// however I think the benefits outweigh that cost, namely:
        /// Allows a simple HWV interface to do exactly what we need, discourages over-dependence on this feature;
        /// power cycling is THE motivating use case, being able to arbitrarily fiddle with power supplies is not,
        /// it saves you from yourself permanently turning off the power supply for the unit you're connected to,
        /// and most importantly avoids questions like "is this a bug or did you forget to turn the power supply back on?"
        ///
        static void StartPowerCycle( PowerSupplyRole role );

    private:
        /// The actual work horse of this class.
        /// Created to control a single Power Supply.
        struct PowerSupplyController
        {
            // Normally OutputPWR_ pins are Shutdown, hence set this default constructor activesense to Shutdown.
            PowerSupplyController() :
                Role( PowerSupplyRole::All ),
                _pin( static_cast<HamJet::Drivers::HWMap::OutputPin>( HamJet::Drivers::HWMap::ChannelNone ) ),
                _activeSense( ActiveSense::Shutdown ),
                _pendingAction( Action::None )
            {}

            explicit PowerSupplyController( PowerSupply supply ) :
                Role( supply.Role),
                _pin( supply.ShutdownPin ),
                _activeSense( supply.Sense ),
                _pendingAction( Action::None ) {}

            /// Start the power cycle routine
            ///
            void StartPowerCycle();

            /// Do the pending action
            ///
            void Tick();

            PowerSupplyRole Role;

        private:
            enum class Action : uint8_t
            {
                None,
                PowerDown,
                PowerUp
            };

            HamJet::Drivers::HWMap::OutputPin _pin;
            ActiveSense _activeSense;
            Action _pendingAction;
        };

        static constexpr bool _Trace = true;
        /// The most controllers supported by this class.
        /// Will TRACE_ASSERT if constructed with more than this, as failing silently could go unnoticed for a long time...
        static constexpr uint32_t _MaximumControllerCount = 4;
        uint_fast8_t _controllerCount;
        PowerSupplyController _controllers[_MaximumControllerCount];
    };
}