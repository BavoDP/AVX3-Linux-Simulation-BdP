/// Provides a generic interface into STM32F4xx DMA.
///
/// NOTE that this treats all DMA streams as a contiguous block.
/// I.e. - DMA1:0-7 and DMA2:0-7 are combined into DMAx:1-16
///
/// @file   STM32F4xxDMADriver.h
/// @author NE
/// @date   01/06/2016
///

#ifndef __STM32F4XXDMADRIVER_H__
#define __STM32F4XXDMADRIVER_H__

// Includes
#include "HamRTime/Patterns/Functor.h"
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Drivers
{
    // Forward Declaration of GPIO Register structure.
    // We do this in this manner as the user of the Driver doesn't need to know
    // about the register structure - that's the whole point of having a Driver.
    struct DMARegisters;
    struct DMAStreamRegisters;

    // Corresponds to IRQn_Type in stm32f407xx.h
    // Defined this way because we can't forward declare or inherit an enum
    typedef int16_t IRQNumber;

    /// Provides a generic interface into STM32F4xx DMA.
    class STM32F4xxDMADriver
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
        enum XferSize : uint8_t
        {
            XferSize8bit = 0,
            XferSize16bit = 1,
            XferSize32bit = 2,
        };

        /// Create a new DMA stream.
        ///
        /// @param  stream                  uP-specific stream number. I.e 0 - 15.
        /// @param  channel                 uP-specific channel number for the stream. I.e 0 - 7.
        /// @param  xferSize                Size of each transfer (in bits).
        /// @param  isCircular              True to enable Circular mode.
        /// @param  readFromMem             Sets transfer direction. True for
        ///                                 memory->peripheral. False for peripheral->memory.
        /// @param  pperipheral             Address of peripheral register to transfer from/to.
        /// @param  pXferCompleteIsrFunc    Pointer to function to call on Transfer Complete
        ///                                 interrupt (from IRQ handler). nullptr to not use
        ///                                 interrupts (they will be left disabled).
        ///
        STM32F4xxDMADriver(uint_fast8_t stream, uint_fast8_t channel, XferSize xferSize, bool isCircular, bool readFromMem,
                            volatile void* pperipheral, HamJet::RTE::Patterns::IFunctor1<void, uint_fast8_t>* pXferCompleteIsrFunc = nullptr);

        /// Reset the DMA stream.
        /// Disables the DMA Stream interrupt; then Clears the Stream Configuration
        /// Register (CCR), the Stream Number of Data Register (CDTR), and any
        /// pending interrupts on that stream.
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
        bool WaitForTransferComplete(uint_fast16_t countOut =10000);

        /// Change the DMA Streams IRQ priority. See the Cortex-M3 reference manual
        /// for more information.
        /// Default priority is defined below.
        void SetIRQPriority(uint8_t preemptionPriority, uint8_t subPriority);

        /// Enables the DMA IRQ (if used) in the NVIC. Note that the constructor
        /// will automagically enable the IRQ if it is used as well. This function is
        /// therefore more useful for disabling it.
        void EnableIRQ(bool enable);

        static uint16_t clashes;

    private:
        /// STM32F4xx has 8 streams on DMA1 and 8 on DMA2
        static const uint_fast8_t NumStreams = 16;
        /// STM32F4xx has 8 channels per stream
        static const uint_fast8_t NumChansPerStream = 8;

        static const uint8_t DefaultIRQPreemptionPriority = 2;
        static const uint8_t DefaultIRQSubPriority = 3;

        DMARegisters* _base;
        DMAStreamRegisters* _pstream;
        uint32_t _baseConfig;
        bool _useISR;
        uint_fast8_t _streamIdx;

        /// Keeps track of the DMA streams that have been used so we don't get two
        /// things trying to use that same DMA
        static uint16_t _streams;

        IRQNumber GetIRQStream();

    public:
        // These members are public only for access from ISRs.
        static HamJet::RTE::Patterns::IFunctor1<void, uint_fast8_t>* _pXferCompleteIsrFuncs[NumStreams];
    };
} // namespace Drivers
} // namespace HamJet


// Global data

// Macros

// Functions

#endif // __STM32F4XXDMADRIVER_H__
