/// Reconfigurable local and remote Digital IO
///------------------------------------------------------------------------------------------------------------------------------------------
/// For Local IOs:
///
/// Routes each OutputFunction to a HAL::OutputPin (or several, or not)
/// Routes each InputFunction to a HAL::InputPin (or not)
///
///------------------------------------------------------------------------------------------------------------------------------------------
/// For Remote IOs:
///
/// Routes each OutputFunction to a RemotePinWriteMultipleFunction (or several, or not)
/// Routes each InputFunction to a RemotePinReadFunction (or not)
///
///------------------------------------------------------------------------------------------------------------------------------------------
///
/// Operations on Outputs (including Configuration) are guarded by a mutex. Similarly, operations on Inputs are guarded by an independent
/// mutex. This prevents both calls to Configure from invalidating the internal lookups while in progress. For local Inputs and Outputs, it also
/// ensures that regardless of the configuration, there will not be two threads writing to the same HAL Driver at the same time (assuming no other
/// code is using HAL directly). Reads and Writes will happen immediately, on the same thread as the caller.
///
/// PENDING: If there can be conflicting Reads and Writes (e.g., on the same I2C device) should we have a single mutex for all IO?
/// Or a third mutex for interacting with HAL? Or should HAL Drivers just be made thread-safe?
///
/// This means that any call may block waiting for the mutex, so if you do not want to block one task waiting for another, you should use
/// DIO exclusively on a single task only. This is just an extension of the existing constraint that comes from using non-thread-safe HAL
/// drivers, the added complexity being that you can no longer reliably determine which driver or device a Function is coming from to
/// work around thread-safety issues by hand.
///
/// In the worst case, this may mean calculating and storing the desired output from the Main task and coming back on a Command task Tick.
/// Or in the Read case, reading on a Command task Tick and storing the result for later.
/// The decision to do so, and the implementation is left up to the users.
///
/// Name is not final, I just wanted something short (as it is replacing function calls to HAL::).
/// DIO is also the name of an immortal vampire who, when his head was cut off, reattached it to the body of his nemesis to continue his reign of terror.
/// Which is not too dissimilar from changing the function of a pin!
///
/// Said vampire was also named after the band. Holy Driver, Heaven and HAL, take your pick.
///

#pragma once

#include <optional>
#include "PulsedOutput.h"
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Collections/Span.h"
#include "HamRTime/Collections/Pair.h"
#include "HamRTime/Collections/FlatMultiMap.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "HamRTime/Threading/Mutex.h"
#include "HamRTime/Utilities/EdgeDetector.h"

namespace AVX3
{
    class DIO
    {
    public:
        // PENDING: Currently sized for the worst case (PCU), which is not much worse than the CCU (and the CCU can afford it).
        // If increasing this Count, consider making it a template parameter (which will involve the associated overhead of making a
        // base class and a static pointer-to-implementation, or some other technique).
        static constexpr uint32_t MaximumLocalInputCount = 5;
        static constexpr uint32_t MaximumLocalOutputCount = 11;
        // PENDING: We can tune the batch size for less memory usage with the trade-off of potentially missing batches.
        // This does not need to be larger than the MaximumLocalOutputCount, and cannot be larger than the HAL MaximumWriteMultiplePinCapacity.
        // Note that HAL::WriteMultiplePins also scales its own stack with BatchSize, it's not just the Vector.
        static constexpr uint32_t WriteMultipleLocalOutputsBatchSize = MaximumLocalOutputCount;
        static_assert( WriteMultipleLocalOutputsBatchSize <= HamJet::Drivers::HAL::MaximumWriteMultiplePinCapacity,
                       "HAL does not support batched writes this large" );
        static_assert( WriteMultipleLocalOutputsBatchSize <= MaximumLocalOutputCount,
                       "Can reduce stack usage here for free" );

        static constexpr uint32_t MaximumRemoteInputOutputCount = 10;

        using RemotePinSetAsInputFunction = HamJet::RTE::Patterns::Function<void, uint_fast8_t>;
        using RemotePinReadFunction = HamJet::RTE::Patterns::Function<bool, uint_fast8_t, bool&>;
        using RemotePinWriteMultipleFunction = HamJet::RTE::Patterns::Function<bool, const HamJet::RTE::Collections::Pair<uint_fast8_t, bool>*, uint_fast8_t>;
        static void SetRemotePinFunctions( const RemotePinSetAsInputFunction& setAsInput,
                                           const RemotePinReadFunction& read,
                                           const RemotePinWriteMultipleFunction& multipleWrite );

        /// Configure a Pin to have a certain Function and Active State (likely from Parameters)
        template <typename PinT, typename FunctionT>
        struct Configuration
        {
            // The most ergonomic way to create a Span is a FixedSizeArray, which currently requires a default constructible type:
            Configuration() :
                Pin( PinT{ HamJet::Drivers::HWMap::ChannelNone } ),
                RequiresMux( false ),
                Function( FunctionT::NotFitted ),
                ActiveState( HamJet::Types::HJTypes::SwitchState::NotFitted )
            {}

            // Partial aggregate initialisation is not supported, all fields must be specified.
            // Note that "requiresMux" is intended to be strictly for the cases where HAL (not the HW) will fail to read/write
            // the pin without the Mux, causing Faults or wasting time timing out I2C commands to a device that is not connected.
            // There are many instances where not having the Mux will not "work", but will also cause no harm, such as if a pin
            // is simply not connected to the output. In these cases the Mux should not be considered "required" for the purpose here.
            Configuration( PinT pin, bool requiresMux, FunctionT function, HamJet::Types::HJTypes::SwitchState activeState ) :
                Pin( pin ),
                RequiresMux( requiresMux ),
                Function( function ),
                ActiveState( activeState )
            {}

            PinT Pin;
            bool RequiresMux;
            FunctionT Function;
            HamJet::Types::HJTypes::SwitchState ActiveState;
        };

        using InputConfiguration = Configuration<HamJet::Drivers::HWMap::InputPin, HamJet::Types::HJTypes::InputFunction>;

        // Outputs also add support for Pulsed Outputs:
        using PulseTimeInterval = HamJet::Types::HJTypes::TimeIntervalVeryHigh;
        struct OutputConfiguration : public Configuration<HamJet::Drivers::HWMap::OutputPin, HamJet::Types::HJTypes::OutputFunction>
        {
            // We need a default constructor for FixedSizeArray support:
            OutputConfiguration() :
                Configuration(),
                PulseTime( PulseTimeInterval::NotFitted )
            {}

            // While Outputs that support Pulsing (whether it is configured or not) may use this one:
            OutputConfiguration( HamJet::Drivers::HWMap::OutputPin pin,
                                 bool requiresMux,
                                 HamJet::Types::HJTypes::OutputFunction function,
                                 HamJet::Types::HJTypes::SwitchState activeState,
                                 PulseTimeInterval pulseTime ) :
                Configuration( pin, requiresMux, function, activeState ),
                PulseTime( pulseTime )
            {}

            PulseTimeInterval PulseTime;
        };

        struct RemoteIOConfiguration
        {
            // The most ergonomic way to create a Span is a FixedSizeArray, which currently requires a default constructible type:
            RemoteIOConfiguration() :
                Pin( 0 ),
                OutputFunction( HamJet::Types::HJTypes::OutputFunction::NotFitted ),
                InputFunction( HamJet::Types::HJTypes::InputFunction::NotFitted ),
                ActiveState( HamJet::Types::HJTypes::SwitchState::NotFitted ),
                PulseTime( PulseTimeInterval::NotFitted )
            {}

            RemoteIOConfiguration( uint8_t pin, const HamJet::Types::HJTypes::DIOConfiguration& configuration ) :
                Pin( pin ),
                OutputFunction( configuration.Output ),
                InputFunction( configuration.Input ),
                ActiveState( configuration.ActiveState ),
                PulseTime( configuration.PulseTime )
            {}

            uint8_t Pin;
            HamJet::Types::HJTypes::OutputFunction OutputFunction;
            HamJet::Types::HJTypes::InputFunction InputFunction;
            HamJet::Types::HJTypes::SwitchState ActiveState;
            PulseTimeInterval PulseTime;
        };

        /// Before Configure is called, all calls to WritePin or WriteMultiplePins will have no effect.
        /// It is otherwise perfectly safe.
        ///
        /// If a local output Pin is given OutputFunction::NotFitted, it will be immediately set inactive (according to HAL), ignoring the ActiveState.
        /// This means that only local Pins with an initial state of inactive should be passed in to Configure, unless the consequences are understood.
        ///
        /// Any other pins will be left in their current state, awaiting the next call to WritePin/WriteMultiplePins with their assigned Function.
        /// This, in combination with the mutex, means that there shouldn't be any glitches on pins due to calling Configure, especially when the
        /// configuration hasn't changed.
        ///
        /// Simultaneous access from multiple threads will be blocked on both the Input and the Output mutex, but not for longer than necessary.
        /// This is both to avoid a pin being read or written to while it is undergoing reconfiguration, and to protect any invariants and avoid
        /// invalidating any iterators while modifying the internal data structures.
        ///
        /// PENDING: CAP: This is a reasonably expensive operation (no matter which map you use) to be doing unnecessarily.
        /// It would be preferable to only trigger it when the Parameters it depends on actually change.
        /// This might mean breaking it out to ConfigureInputs/ConfigureOutputs, or even more granular.
        ///
        /// IMPORTANT: This assumes that the Output Pins given will not change over repeated calls.
        /// No attempt is made to reset pins that have been "taken away" from DIO.
        ///
        /// DEBUG ASSERTS: It is up to YOU to prevent these, this should be possible to verify by inspection of the call site...
        /// A pin with an ID ChannelNone will assert and be ignored.
        /// A span with a size greater than Maximum[Input/Output]Count will assert and drop the overflow.
        /// A pin should not be given more than once.
        ///
        static void Configure( HamJet::RTE::Collections::Span<const InputConfiguration*> inputConfiguration,
                               HamJet::RTE::Collections::Span<const OutputConfiguration*> outputConfiguration,
                               HamJet::RTE::Collections::Span<const RemoteIOConfiguration*> remoteIOConfiguration );

        /// Flush all Outputs.
        ///
        /// If an Output requires the Mux, and this Node doesn't have it, it will act as-if the write succeeded, but will not attempt the write.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        /// Note that this is on the CommandTick. Any Immediate Writes need to be aware that if they are on a different Task, they may block.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Flush();
        static constexpr uint32_t TicksPerSecond = 10;

        /// Read an Input with the given Function, immediately (this is not cached from an earlier read).
        ///
        /// Returns Discrete::NotFitted if the pin is not configured.
        /// Returns Discrete::Error if the driver could not read the pin (despite it being configured).
        /// This can happen if the pin requires the mux to be read, or because of a driver/device failure.
        /// This default is not modified by the Active State.
        /// Otherwise, returns the active state of the InputFunction (Discrete::On / Discrete::Off)
        ///
        /// Simultaneous access from multiple threads will be blocked on the Input mutex.
        ///
        /// Takes into account the Active State of the Output, as well as the underlying HW sense (it is always senseAware).
        ///
        [[nodiscard]]
        static HamJet::Types::HJTypes::Discrete ReadInput( HamJet::Types::HJTypes::InputFunction function );

        /// Returns whether any pin is configured for this function.
        /// It is still perfectly safe to attempt to Write an Output Function even if this returns false,
        /// this is to allow higher-level decision making.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        [[nodiscard]]
        static bool OutputIsFitted( HamJet::Types::HJTypes::OutputFunction function );

        /// Returns true if any pin configured with this output function is configured as a Pulsed Output.
        /// If no pin is configured for this function, will return false.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        [[nodiscard]]
        static bool OutputIsPulsed( HamJet::Types::HJTypes::OutputFunction function );

        /// Write the Output(s) with the given Function to the given Active state, immediately.
        /// NOTE: This is for local output pins ONLY! Remote pin bound this to function will be skipped/ignored.
        /// Should be used when ordering of Writes or being sure of success is required at the call site.
        /// Deferred Writes (on the next Flush) should be preferred otherwise.
        ///
        /// Returns Discrete::NotFitted if this function does not have a pin configured.
        /// Returns Discrete::Error if any of the underlying HAL::WritePins return false.
        /// Returns Discrete::On if all calls to HAL::WritePins return true.
        /// If the Pin requires the Mux, and this Node doesn't have it, it will act as-if the write succeeded, but will not attempt the write.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        /// Note that as Flush is on the CommandTick, any Immediate Writes need to be aware that if they are on a different Task, they may block.
        ///
        /// Takes into account the Active State of the Output, as well as the underlying HW sense (it is always senseAware).
        ///
        /// The "forceIndefinite" flag can be used to override the configured pulse time for this pin and force the output
        /// to be set indefinitely (still following the Active State of course).
        ///
        [[nodiscard]]
        static HamJet::Types::HJTypes::Discrete WriteOutputImmediately( HamJet::Types::HJTypes::OutputFunction function,
                                                                        bool active, bool forceIndefinite = false  );

        /// Write the Output(s) with the given Function to the given Active state, on the next call to Flush.
        /// Returns false if this function does not have a pin configured. Otherwise returns true (writing is deferred).
        ///
        /// Multiple Writes to the same Function between calls to Flush will result in only the last Write being actioned.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        /// Takes into account the Active State of the Output, as well as the underlying HW sense (it is always senseAware).
        ///
        /// The "forceIndefinite" flag can be used to override the configured pulse time for this pin and force the output
        /// to be set indefinitely (still following the Active State of course).
        ///
        [[nodiscard]]
        static bool WriteOutputDeferred( HamJet::Types::HJTypes::OutputFunction function,
                                         bool active, bool forceIndefinite = false );

        /// Write the Output(s) with the given Function(s) to the given Active state(s), on the next call to Flush.
        ///
        /// Returns false if none of these functions have a pin configured. Otherwise returns true (writing is deferred).
        /// If you want to guarantee a specific output is configured, but still want optimised writes, you can check OutputIsFitted first.
        ///
        /// Multiple Writes to the same Function between calls to Flush will result in only the last Write being actioned.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        /// Takes into account the Active State of each Output, as well as the underlying HW sense (it is always senseAware).
        ///
        /// The "ForceIndefinite" flag can be used to override the configured pulse time for this pin and force the output
        /// to be set indefinitely (still following the Active State of course).
        ///
        struct OutputState
        {
            HamJet::Types::HJTypes::OutputFunction Function;
            bool Active;
            bool ForceIndefinite = false;
        };

        template<uint32_t N>
        [[nodiscard]]
        static bool WriteMultipleOutputsDeferred( const OutputState( &outputs )[N] )
        {
            return WriteMultipleOutputsDeferred( HamJet::RTE::Collections::Span{ std::begin( outputs ), std::end( outputs ) } );
        }

        /// For Diagnostics on local pins:
        /// Not Fitted means that this Pin is managed by DIO, but has never been written to (likely no Function) OR
        /// that this Pin is not managed by DIO (via Configure) (in which case the Diagnostic implementation should be looking somewhere else).
        /// On/Off means that this pin has been written to, and the value is relative to the Function being Active,
        /// and not necessarily the state of the pin itself.
        ///
        /// Failed writes will still be reported as the last write.
        /// The write may not have actually made it to Hardware yet, depending on the timing of the Write relative to the last call to Flush.
        /// This cannot be depended on to ensure write ordering.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        [[nodiscard]]
        static HamJet::Types::HJTypes::Discrete LastWrite( HamJet::Drivers::HWMap::OutputPin pin );

        /// For Diagnostics on local pins:
        /// Error means that the last Read failed, or was not possible because the node doesn't have the Mux.
        /// Not Fitted means that this Pin is managed by DIO, but has never been read, OR that this Pin is not managed by DIO (via Configure).
        /// On/Off means that this pin has been read, and the value is relative to the Function being Active,
        /// and not necessarily the state of the pin itself.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Input mutex.
        ///
        [[nodiscard]]
        static HamJet::Types::HJTypes::Discrete LastRead( HamJet::Drivers::HWMap::InputPin pin );

    private:

        struct InputData
        {
            InputData():
                ActiveState( HamJet::Types::HJTypes::SwitchState::NotFitted ),
                IsActive( HamJet::Types::HJTypes::Discrete::NotFitted )
            {}

            InputData( HamJet::Types::HJTypes::SwitchState activeState ) :
                ActiveState( activeState ),
                IsActive( HamJet::Types::HJTypes::Discrete::NotFitted )
            {}

            HamJet::Types::HJTypes::SwitchState ActiveState;
            HamJet::Types::HJTypes::Discrete IsActive;
        };

        struct RemoteInput: InputData
        {
            RemoteInput() :
                InputData(),
                Pin( 0 )
            {}

            RemoteInput( uint8_t pin, HamJet::Types::HJTypes::SwitchState activeState ) :
                InputData( activeState ),
                Pin( pin )
            {}

            uint8_t Pin;
        };

        struct LocalInput: InputData
        {
            LocalInput() :
                InputData(),
                Pin( HamJet::Drivers::HWMap::InputPin{ HamJet::Drivers::HWMap::ChannelNone } ),
                RequiresMux( false )
            {}

            LocalInput( HamJet::Drivers::HWMap::InputPin pin, bool requiresMux, HamJet::Types::HJTypes::SwitchState activeState ) :
                InputData( activeState ),
                Pin( pin ),
                RequiresMux( requiresMux )
            {}

            HamJet::Drivers::HWMap::InputPin Pin;
            bool RequiresMux;
        };

        // We need to store some extra state for Outputs for Diagnostics and Pulsed Outputs, above just the Configuration.
        struct OutputData
        {
            OutputData() :
                _activeState( HamJet::Types::HJTypes::SwitchState::Invalid ),
                _pulseTime( PulseTimeInterval::NotFitted )
            {}

            OutputData(
                HamJet::Types::HJTypes::SwitchState activeState,
                PulseTimeInterval pulseTime ) :
                _activeState( activeState ),
                _pulseTime( pulseTime )
            {}

            /// Get the Pin State that should be written based on whether the Function is Active (and the ActiveState of the Output).
            /// Note that it may be inverted further by HAL's sense aware layer.
            /// Will return a null optional in the case that the Output has not been set.
            ///
            std::optional<bool> PinState() const;

            /// Set whether the function is Active (which is not necessarily the Pin State).
            /// Returns the actual Pin State that should be written based on whether the Function is Active, and the ActiveState of the Output.
            /// Note that it may be inverted further by HAL's sense aware layer.
            /// The returned pin state can be used for immediate Writes, it will also be cached for deferred writes (accessible via PinState()).
            /// This state will be repeatedly written on each Flush, as well as to report the LastWrite Diagnostic.
            /// The "forceIndefinite" flag can be used to override the configured pulse time for this pin and force the output
            /// to be set indefinitely (still following "active" of course).
            ///
            bool SetActive( bool active, bool forceIndefinite = false );

            /// Pulsed Outputs will set the Function to Active only for a set number of Ticks.
            /// On Tick a Function may set itself Inactive, even if the last call to SetActive is true.
            /// This will have no effect on non-Pulsed Outputs.
            ///
            void Tick();

        protected:
            // Validate that the choice of Pulsed Output Tick Count type is enough:
            using PulseTickCount = uint16_t;
            static_assert( PulseTimeInterval::Offset == 0, "Calculation must now take into account offset" );
            static constexpr auto MaximumPulseTicks = ( PulseTimeInterval::Maximum * TicksPerSecond ) / PulseTimeInterval::Scale;
            static_assert( MaximumPulseTicks <= std::numeric_limits<PulseTickCount>::max() );

            HamJet::Types::HJTypes::SwitchState _activeState;
            PulsedOutput<PulseTickCount> _functionIsActive;
            PulseTimeInterval _pulseTime;
        };

        struct LocalOutput: OutputData
        {
        public:
            LocalOutput() :
                OutputData(),
                Pin{ HamJet::Drivers::HWMap::ChannelNone },
                _requiresMux( false )
            {}

            LocalOutput( HamJet::Drivers::HWMap::OutputPin pin,
                         bool requiresMux,
                         HamJet::Types::HJTypes::SwitchState activeState,
                         PulseTimeInterval pulseTime ) :
                OutputData( activeState, pulseTime ),
                Pin( pin ),
                _requiresMux( requiresMux )
            {}

            bool IsPulsed() const { return HamJet::Types::IsInRange( _pulseTime ); }

            /// Skip any Write to an Output that requires a Mux but doesn't have it.
            ///
            bool SkipWrite() const;

            /// The most recently set value (via SetActive). Will return NotFitted if the Output has not been set.
            /// This is intended for Diagnostics, and represents whether the Function (not the Output pin state) is Active.
            /// It may or may not have actually been written to the Hardware, depending on whether the write was deferred or immediate,
            /// and when the last Flush was.
            ///
            HamJet::Types::HJTypes::Discrete FunctionIsActive() const { return _functionIsActive.Value(); }

            HamJet::Drivers::HWMap::OutputPin Pin;

        private:
            bool _requiresMux;
        };

        struct RemoteOutput: OutputData
        {
        public:
            RemoteOutput() :
                OutputData(),
                Pin( 0 )
            {}

            RemoteOutput( uint8_t pin,
                          HamJet::Types::HJTypes::SwitchState activeState,
                          PulseTimeInterval pulseTime ) :
                OutputData( activeState, pulseTime ),
                Pin( pin )
            {}

            uint8_t Pin;
        };

        static bool WriteMultipleOutputsDeferred( HamJet::RTE::Collections::Span<const OutputState*> outputs );

        static inline HamJet::RTE::Threading::Mutex _localInputMutex;
        static inline HamJet::RTE::Threading::Mutex _localOutputMutex;

        static inline HamJet::RTE::Collections::UnorderedFlatMap<HamJet::Types::HJTypes::InputFunction, LocalInput, MaximumLocalInputCount> _localInputs;
        static inline HamJet::RTE::Collections::FlatMultiMap<HamJet::Types::HJTypes::OutputFunction, LocalOutput, MaximumLocalOutputCount> _localOutputs;

        /// Pointers to remote pin functions
        ///
        static RemotePinSetAsInputFunction _setAsInput;
        static RemotePinReadFunction _remoteRead;
        static RemotePinWriteMultipleFunction _remoteWriteMultiple;

        static inline HamJet::RTE::Threading::Mutex _remoteInputMutex;
        static inline HamJet::RTE::Threading::Mutex _remoteOutputMutex;

        static inline HamJet::RTE::Collections::UnorderedFlatMap<HamJet::Types::HJTypes::InputFunction, RemoteInput, MaximumRemoteInputOutputCount> _remoteInputs;
        static inline HamJet::RTE::Collections::FlatMultiMap<HamJet::Types::HJTypes::OutputFunction, RemoteOutput, MaximumRemoteInputOutputCount> _remoteOutputs;
        // PENDING: FiFi: this consumes CCUControl memory while Remote DIO is not (yet) supported in AVXexpress
        static_assert( sizeof( _remoteInputs ) + sizeof( _remoteOutputs ) == 168,
                       "PENDING: FiFi: this consumes CCUControl memory while Remote DIO is not (yet) supported in AVXexpress. Monitor closely..." );

        /// Triggers:
        /// DIO::Configure is called after the HandleParametersUpdated trigger will be fired.
        /// Therefore, any one-off updates that need to happen can be triggered off this instead.
        ///
        /// @attribute Trigger(DIOConfigurationUpdated, Function)
        ///
        static void DIOConfigurationUpdated();

        // Just for convenience in the implementation:
        using LocalOutputMapItemType = decltype( _localOutputs )::value_type;
        using LocalInputMapItemType = decltype( _localInputs )::value_type;
    };
}
