/// Provides a generic interface into STM32F3xx DMA.
///
#pragma once

// Includes
#include "HamRTime/Patterns/Functor.h"
#include <stdint.h>

// Defines

// Types
namespace HamJet::Drivers
{
    // Forward Declaration of DMA Register structure.
    // We do this in this manner as the user of the Driver doesn't need to know
    // about the register structure - that's the whole point of having a Driver.
    struct DMARegisters;
    struct DMAChannelRegisters;

    // Corresponds to IRQn_Type in stm32f303xc.h
    // Defined this way because we can't forward declare or inherit an enum
    typedef int16_t IRQNumber;

    /// Provides a generic interface into STM32F3xx DMA.
    class STM32F3xxDMADriver
    {
    public:
        /// Specifies uP-specific DMA Priority level.
        enum Priority : uint8_t
        {
            PriorityLow = 0,
            PriorityMedium = 1,
            PriorityHigh = 2,
            PriorityVeryHigh = 3
        };

        /// Specifies uP-specific DMA Source & Destination Transfer Size.
        enum TransferSize : uint8_t
        {
            TransferSize8bit = 0,
            TransferSize16bit = 1,
            TransferSize32bit = 2,
        };

        /// Create a new DMA stream.
        ///
        /// @param  channel                   uP-specific channel number for the stream. I.e 1 - 12.
        /// @param  transferSize              Size of each transfer (in bits).
        /// @param  isCircular                True to enable Circular mode.
        /// @param  readFromMem               Sets transfer direction. True for
        ///                                   memory->peripheral. False for peripheral->memory.
        /// @param  pperipheral               Address of peripheral register to transfer from/to.
        /// @param  ptransferCompleteIsrFunc  Pointer to function to call on Transfer Complete
        ///                                   interrupt (from IRQ handler). nullptr to not use
        ///                                   interrupts (they will be left disabled).
        ///
        STM32F3xxDMADriver(uint_fast8_t channel, TransferSize transferSize, bool isCircular, bool readFromMem,
            volatile void* pperipheral, HamJet::RTE::Patterns::IFunctor1<void, uint_fast8_t>* ptransferCompleteIsrFunc = nullptr);

        /// Reset the DMA stream.
        /// Disables the DMA Channel interrupt; then Clears the Channel Configuration
        /// Register (CCR), the Channel Number of Data Register (CNDTR), and any
        /// pending interrupts on that channel.
        ///
        void Reset();

        /// Start a new transfer on the DMA stream.
        ///
        /// @param  priority        Transfer priority.
        /// @param  incrementMem    Whether or not to increment through memory.
        /// @param  pmemory         Address of start of memory to transfer from/to.
        /// @param  count           Number of data to be transferred.
        ///
        void Start(Priority priority, bool incrementMem, void* pmemory, uint16_t count);

        /// Wait for a DMA stream to complete a transfer.
        /// Simple 'Busy Loop' polling of the ISR TCIFx flag. Returns true if
        /// wait does not count-out (i.e. - transfer completed properly).
        ///
        bool WaitForTransferComplete(uint_fast16_t countOut = 10000);

        /// Change the DMA Channels IRQ priority. See the Cortex-M3 reference manual
        /// for more information.
        /// Default priority is defined below.
        ///
        void SetIRQPriority(uint8_t preemptionPriority, uint8_t subPriority);

        /// Enables the DMA IRQ (if used) in the NVIC. Note that the constructor
        /// will automagically enable the IRQ if it is used as well. This function is
        /// therefore more useful for disabling it.
        ///
        void EnableIRQ(bool enable);

        static const uint8_t DefaultIRQPreemptionPriority = 2;
        static const uint8_t DefaultIRQSubPriority = 3;

    private:
        /// STM32F3xx has 7 channels on DMA1 and 5 on DMA2
        static const uint_fast8_t NumChannels = 12;

        DMARegisters* _base;
        DMAChannelRegisters* _pchannel;
        uint32_t _baseConfig;
        bool _useISR;
        uint_fast8_t _channelIdx;

        /// Keeps track of the DMA channels that have been used so we don't get two
        /// things trying to use that same DMA
        static uint16_t _channels;

        IRQNumber GetIRQChannel();

    public:
        // These members are public only for access from ISRs.
        static HamJet::RTE::Patterns::IFunctor1<void, uint_fast8_t>* _ptransferCompleteIsrFuncs[NumChannels];
    };

}