/// Reconfigurable local and remote Analog IO.
///
/// Routes each Local AnalogOutputFunction to a HAL::SetDAC() *OR* HAL::SetPWMDutyCycle() (or several, or not)
/// Routes each Local AnalogInputFunction to a HAL::ReadADC() *OR* HAL::ReadPWMDutyCycle() (or not)
///
/// Routes each Remote AnalogOutputFunction to a RemoteSetAOUTFunction (or several, or not)
/// Routes each Remote AnalogInputFunction to a RemoteReadAINFunction (or not)
///
/// PENDING: Local AIO IS NOT FULLY IMPLEMENTED YET!!! I've done some spit-balling, but you want it, you make it work...
///------------------------------------------------------------------------------------------------------------------------------------------
///
/// Operations on Outputs (including Configuration) are guarded by a mutex. Similarly, operations on Inputs are guarded by an independent
/// mutex. This prevents both calls to Configure from invalidating the internal lookups while in progress. For local Inputs and Outputs, it also
/// ensures that regardless of the configuration, there will not be two threads writing to the same HAL Driver at the same time (assuming no other
/// code is using HAL directly). Reads and Writes will happen immediately, on the same thread as the caller.
///
/// Name is a logical extension of the existing "DIO".
///

#pragma once

#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Collections/Span.h"
#include "HamRTime/Collections/FlatMultiMap.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "HamRTime/Threading/Mutex.h"


namespace AVX3
{
    class AIO
    {
    public:
        // PENDING: Local AIO IS NOT FULLY IMPLEMENTED YET!!! I've done some spit-balling, but you want it, you make it work...
        static constexpr uint32_t MaximumLocalInputCount = 1;
        static constexpr uint32_t MaximumLocalOutputCount = 1;
        // PENDING: Currently sized for the worst case (PCU<->PCXU).
        // If increasing this Count, consider making it a template parameter (which will involve the associated overhead of making a
        // base class and a static pointer-to-implementation, or some other technique).
        static constexpr uint32_t MaximumRemoteInputCount = 4;
        static constexpr uint32_t MaximumRemoteOutputCount = 2;

        // This interface uses a generic 'Signal' - the actual physical implementation may have a lower resolution.
        using RemoteReadAINFunction = HamJet::RTE::Patterns::Function<bool, uint_fast8_t, HamJet::Types::HJTypes::Signal&>;
        // This interface uses a generic 'PercentageUnipolar' - the actual physical implementation may have a lower resolution.
        using RemoteSetAOUTFunction = HamJet::RTE::Patterns::Function<bool, uint_fast8_t, HamJet::Types::HJTypes::PercentageUnipolar>;
        static void SetRemotePinFunctions( const RemoteReadAINFunction& read,
                                           const RemoteSetAOUTFunction& set );


        /// Configure a Pin (of ANY type) to have a certain Function
        template <typename PinT, typename FunctionT>
        struct Configuration
        {
            // The most ergonomic way to create a Span is a FixedSizeArray, which currently requires a default constructible type:
            Configuration() :
                Pin( (PinT)HamJet::Drivers::HWMap::ChannelNone ),
                Function( FunctionT::NotFitted )
            { }

            // Partial aggregate initialisation is not supported, all fields must be specified.
            Configuration( PinT pin, FunctionT function ) :
                Pin( pin ),
                Function( function )
            { }

            PinT Pin;
            FunctionT Function;
        };


        /// Configure a Local Pin (which may be of Analog or PWM type) to have a certain Function
        template <typename AnalogPinT, typename FunctionT>
        struct LocalConfiguration : public Configuration<AnalogPinT, FunctionT>
        {
            // The most ergonomic way to create a Span is a FixedSizeArray, which currently requires a default constructible type:
            LocalConfiguration() :
                RequiresMux( false ),
                PWMPin( HamJet::Drivers::HWMap::PWMChannel{ HamJet::Drivers::HWMap::ChannelNone } )
            { }

            // Partial aggregate initialisation is not supported, all fields must be specified.
            // Note that "requiresMux" is intended to be strictly for the cases where HAL (not the HW) will fail to read/write
            // the pin without the Mux, causing Faults or wasting time timing out I2C commands to a device that is not connected.
            // There are many instances where not having the Mux will not "work", but will also cause no harm, such as if a pin
            // is simply not connected to the output. In these cases the Mux should not be considered "required" for the purpose here.
            LocalConfiguration( AnalogPinT analogPin, FunctionT function, HamJet::Drivers::HWMap::PWMChannel pwmPin, bool requiresMux ) :
                Configuration<AnalogPinT, FunctionT>( analogPin, function ),
                RequiresMux( requiresMux ),
                PWMPin( pwmPin )
            { }

            bool RequiresMux;
            HamJet::Drivers::HWMap::PWMChannel PWMPin;
        };

        using LocalInputConfiguration = LocalConfiguration<HamJet::Drivers::HWMap::ADCChannel, HamJet::Types::HJTypes::AnalogInputFunction>;
        using LocalOutputConfiguration = LocalConfiguration<HamJet::Drivers::HWMap::DACChannel, HamJet::Types::HJTypes::AnalogOutputFunction>;

        using RemoteInputConfiguration = Configuration<uint8_t, HamJet::Types::HJTypes::AnalogInputFunction>;
        using RemoteOutputConfiguration = Configuration<uint8_t, HamJet::Types::HJTypes::AnalogOutputFunction>;


        /// Before Configure is called, all calls to SetOutputXxx() will have no effect.
        /// It is otherwise perfectly safe.
        ///
        /// PENDING: CAP: This is a reasonably expensive operation (no matter which map you use) to be doing unnecessarily.
        /// It would be preferable to only trigger it when the Parameters it depends on actually change.
        /// This might mean breaking it out to ConfigureInputs/ConfigureOutputs, or even more granular.
        ///
        static void ConfigureRemote( const HamJet::RTE::Collections::Span<const RemoteInputConfiguration*>& remoteInputs,
                                     const HamJet::RTE::Collections::Span<const RemoteOutputConfiguration*>& remoteOutputs );
        // PENDING: Local AIO IS NOT FULLY IMPLEMENTED YET!!! I've done some spit-balling, but you want it, you make it work...
        static void ConfigureLocal( const HamJet::RTE::Collections::Span<const LocalInputConfiguration*>& localInputs,
                                    const HamJet::RTE::Collections::Span<const LocalOutputConfiguration*>& localOutputs );

        /// Flush all Outputs.
        ///
        /// Note that this is on the CommandTick. Any Immediate Writes need to be aware that if they are on a different Task, they may block.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Flush();

        /// Read an Input with the given Function, immediately (this is not cached from an earlier read).
        ///
        /// Returns NotFitted if the pin is not configured.
        /// Returns Error if the driver could not read the pin (despite it being configured). This can happen if the pin requires the Mux
        /// to be read, or because of a driver/device failure.
        /// Otherwise, returns the value of the AnalogInputFunction.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Input mutex.
        ///
        [[nodiscard]]
        static HamJet::Types::HJTypes::Signal ReadInput( HamJet::Types::HJTypes::AnalogInputFunction function );

        /// Set the Output(s) with the given Function to the given value, immediately.
        /// NOTE: This is for local output pins ONLY! Remote pin bound this to function will be skipped/ignored.
        /// Should be used when ordering of Writes or being sure of success is required at the call site.
        /// Deferred Writes (on the next Flush) should be preferred otherwise.
        ///
        /// Returns Discrete::NotFitted if this function does not have a pin configured.
        /// Returns Discrete::Error if any of the underlying HAL functions indicate failure.
        /// Returns Discrete::On if all calls to HAL functions indicate success.
        /// If the Pin requires the Mux, and this Node doesn't have it, it will act as-if the write succeeded, but will not attempt the write.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        /// Note that as Flush is on the CommandTick, any Immediate Writes need to be aware that if they are on a different Task, they may block.
        ///
        [[nodiscard]]
        static HamJet::Types::HJTypes::Discrete SetOutputImmediately( HamJet::Types::HJTypes::AnalogOutputFunction function,
                                                                      HamJet::Types::HJTypes::PercentageUnipolar value );

        /// Set the Output(s) with the given Function to the given value, on the next call to Flush.
        /// Returns false if this function does not have a pin configured OR the value is invalid.
        /// Otherwise returns true (setting is deferred).
        ///
        /// Multiple Sets to the same Function between calls to Flush will result in only the last value being set.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        [[nodiscard]]
        static bool SetOutputDeferred( HamJet::Types::HJTypes::AnalogOutputFunction function,
                                       HamJet::Types::HJTypes::PercentageUnipolar value );

        /// Returns whether any pin is configured for this function.
        /// It is still perfectly safe to attempt to Set an Output Function even if this returns false,
        /// this is to allow higher-level decision making.
        ///
        /// Simultaneous access from multiple threads will be blocked on the Output mutex.
        ///
        [[nodiscard]]
        static bool OutputIsFitted( HamJet::Types::HJTypes::AnalogOutputFunction function );

    private:
        // Private, deleted constructor/destructor as this is a static class
        AIO() = delete;
        ~AIO() = delete;


        template<typename AnalogT, typename ValueT>
        struct LocalIO
        {
        public:
            ValueT Value = ValueT::NotFitted;
            bool RequiresMux;
            AnalogT AnalogPin;
            HamJet::Drivers::HWMap::PWMChannel PWMPin;

            LocalIO() :
                RequiresMux( false ),
                AnalogPin{ HamJet::Drivers::HWMap::ChannelNone },
                PWMPin{ HamJet::Drivers::HWMap::ChannelNone }
            { }

            LocalIO( AnalogT analogPin, HamJet::Drivers::HWMap::PWMChannel pwmPin, bool requiresMux) :
                RequiresMux( false ),
                AnalogPin( analogPin ),
                PWMPin( pwmPin )
            { }
        };
        using LocalInput = LocalIO<HamJet::Drivers::HWMap::ADCChannel, HamJet::Types::HJTypes::Signal>;
        using LocalOutput = LocalIO<HamJet::Drivers::HWMap::DACChannel, HamJet::Types::HJTypes::PercentageUnipolar>;

        // PENDING: Local AIO IS NOT FULLY IMPLEMENTED YET!!! I've done some spit-balling, but you want it, you make it work...
        static inline HamJet::RTE::Threading::Mutex _localInputMutex;
        static inline HamJet::RTE::Threading::Mutex _localOutputMutex;
        static inline HamJet::RTE::Collections::UnorderedFlatMap<HamJet::Types::HJTypes::AnalogInputFunction, LocalInput, MaximumLocalInputCount> _localInputs;
        static inline HamJet::RTE::Collections::FlatMultiMap<HamJet::Types::HJTypes::AnalogOutputFunction, LocalOutput, MaximumLocalOutputCount> _localOutputs;

        template<typename ValueT>
        struct RemoteIO
        {
        public:
            ValueT Value = ValueT::NotFitted;
            uint8_t ID;

            RemoteIO() :
                ID( 0xFF )
            { }

            RemoteIO( uint_fast8_t id ) :
                ID( id )
            { }
        };
        using RemoteInput = RemoteIO<HamJet::Types::HJTypes::Signal>;
        using RemoteOutput = RemoteIO<HamJet::Types::HJTypes::PercentageUnipolar>;

        static inline HamJet::RTE::Threading::Mutex _remoteInputMutex;
        static inline HamJet::RTE::Threading::Mutex _remoteOutputMutex;
        static inline HamJet::RTE::Collections::UnorderedFlatMap<HamJet::Types::HJTypes::AnalogInputFunction, RemoteInput, MaximumRemoteInputCount> _remoteInputs;
        static inline HamJet::RTE::Collections::FlatMultiMap<HamJet::Types::HJTypes::AnalogOutputFunction, RemoteOutput, MaximumRemoteOutputCount> _remoteOutputs;

        /// Pointers to remote pin functions
        ///
        static RemoteReadAINFunction _remoteRead;
        static RemoteSetAOUTFunction _remoteSet;

        /// Internal helper function to wrap-up writing to a Local AOUT
        static bool SetLocalAnalogOut( const LocalOutput& output );

        /// Triggers:
        /// AIO::Configure functions are called after the HandleParametersUpdated trigger will be fired.
        /// Therefore, any one-off updates that need to happen can be triggered off this instead.
        ///
        /// @attribute Trigger(AIOConfigurationUpdated, Function)
        ///
        static void AIOConfigurationUpdated();

    };

}
// namespace AVX3
