/// Provides a generic interface into STM32F3xx DMA.
///
/// @file   STM32F3xxDMADriver.cpp
/// @date   14/12/2016
///

// Includes

#include "HJHAL/Extensions/STM32F3xxDMADriver.h"

// NOTE: - Have to include uPDriver BEFORE HJ_STM32F3xx to
// avoid macros clashing with the Port enum
#include "HJHAL/Extensions/STM32F3xxuPDriver.h"

#include "HJ_STM32F3xx.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/BitArithmetic.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE;

using HamJet::Drivers::STM32F3xxDMADriver;

// Defines

// Types

// External data

// Local data
uint16_t STM32F3xxDMADriver::_channels;
HamJet::RTE::Patterns::IFunctor1<void, uint_fast8_t>* STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[NumChannels];

// Constant data

// Global data

// Macros

// External Functions

extern "C"
{
// 'C' ISR Vectors

void DMA1Channel1_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA1->IFCR = DMA_IFCR_CGIF1;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[0])(1);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Channel1_IRQHandler, DMA1Channel1_ISR)

void DMA1Channel2_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA1->IFCR = DMA_IFCR_CGIF2;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[1])(2);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Channel2_IRQHandler, DMA1Channel2_ISR)

void DMA1Channel3_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA1->IFCR = DMA_IFCR_CGIF3;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[2])(3);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Channel3_IRQHandler, DMA1Channel3_ISR)

void DMA1Channel4_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA1->IFCR = DMA_IFCR_CGIF4;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[3])(4);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Channel4_IRQHandler, DMA1Channel4_ISR)

void DMA1Channel5_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA1->IFCR = DMA_IFCR_CGIF5;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[4])(5);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Channel5_IRQHandler, DMA1Channel5_ISR)

void DMA1Channel6_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA1->IFCR = DMA_IFCR_CGIF6;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[5])(6);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Channel6_IRQHandler, DMA1Channel6_ISR)

void DMA1Channel7_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA1->IFCR = DMA_IFCR_CGIF7;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[6])(7);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Channel7_IRQHandler, DMA1Channel7_ISR)


void DMA2Channel1_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA2->IFCR = DMA_IFCR_CGIF1;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[7])(8);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Channel1_IRQHandler, DMA2Channel1_ISR)

void DMA2Channel2_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA2->IFCR = DMA_IFCR_CGIF2;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[8])(9);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Channel2_IRQHandler, DMA2Channel2_ISR)

void DMA2Channel3_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA2->IFCR = DMA_IFCR_CGIF3;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[9])(10);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Channel3_IRQHandler, DMA2Channel3_ISR)

void DMA2Channel4_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA2->IFCR = DMA_IFCR_CGIF4;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[10])(11);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Channel4_IRQHandler, DMA2Channel4_ISR)

void DMA2Channel5_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Channel
    DMA2->IFCR = DMA_IFCR_CGIF5;
    // Call the Function
    (*STM32F3xxDMADriver::_ptransferCompleteIsrFuncs[11])(12);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Channel5_IRQHandler, DMA2Channel5_ISR)

}   // extern "C"

// Local Functions

// Class Implementation

/// Create a new DMA stream.
///
STM32F3xxDMADriver::STM32F3xxDMADriver(uint_fast8_t channel, TransferSize transferSize, bool isCircular, bool readFromMem,
    volatile void* pperipheral, IFunctor1<void, uint_fast8_t>* ptransferCompleteIsrFunc /*=nullptr*/)
{
    // Check it's a valid channel number and that the channel isn't already being used
    // PENDING: These are done as one Assert as two TRACE_ASSERTS in a row are optimised
    // poorly and result in invalid assembly. See http://hamctl/trac/ticket/5597
    _TRACE_ASSERT_( ( channel > 0 ) && ( channel <= NumChannels ) && ( ( _channels & ( 1 << channel ) ) == 0 ) );
    // Mark the channel as in-use
    _channels |= (1 << channel);

    // Enable DMA clock
    if (channel > 7)
    {
        // Channels 8-12 are DMA2
        // The STM32F3xx Reference Manual makes no mention of bit-banding even though the F1, F2, and F4 do.
        // Bit-banding is a Cortex M4 feature and this has been tested to work.
        PERIPHERAL_BIT_BAND(&(RCC->AHBENR), BIT_POSN(RCC_AHBENR_DMA2EN)) = 1;
        _base = (DMARegisters*)DMA2;
        _channelIdx = channel - 8;
        _pchannel = &(DMA2_Channelx[_channelIdx].Channel);
    }
    else
    {
        // Channels 1-7 are DMA1
        // The STM32F3xx Reference Manual makes no mention of bit-banding even though the F1, F2, and F4 do.
        // Bit-banding is a Cortex M4 feature and this has been tested to work.
        PERIPHERAL_BIT_BAND(&(RCC->AHBENR), BIT_POSN(RCC_AHBENR_DMA1EN)) = 1;
        _base = (DMARegisters*)DMA1;
        _channelIdx = channel - 1;
        _pchannel = &(DMA1_Channelx[_channelIdx].Channel);
    }

    // Store the ISR Function pointer
    _ptransferCompleteIsrFuncs[channel - 1] = ptransferCompleteIsrFunc;
    if (ptransferCompleteIsrFunc != nullptr)
    {
        _useISR = true;
        // Actual IRQ gets enabled by Start()
    }
    else
    {
        _useISR = false;
    }

    // DMA Channel Configuration
    // Mem 2 Mem Mode = Disabled
    // Priority = [set at Start()]
    // Memory Size = Peripheral Size = <xferSize>
    // Memory Increment = [set at Start()]
    // Peripheral Increment = Disabled
    // Circular Mode = <isCircular>
    // Direction = <readFromMem>
    _baseConfig = (transferSize << BIT_POSN(DMA_CCR_MSIZE)) |
                  (transferSize << BIT_POSN(DMA_CCR_PSIZE));
    if (isCircular)
    {
        _baseConfig |= DMA_CCR_CIRC;
    }
    if (readFromMem)
    {
        _baseConfig |= DMA_CCR_DIR;
    }

    Reset();

    _pchannel->CPAR = (uint32_t)pperipheral;
}

/// Reset the DMA stream.
///
void STM32F3xxDMADriver::Reset()
{
    // Disable the IRQ (if used) - it is re-enabled automagically by Start()
    EnableIRQ(false);
    // Reset Channel Control Register
    _pchannel->CCR = 0;
    // Reset Channel remaining bytes register
    _pchannel->CNDTR = 0;
    // Reset ALL interrupt pending bits for Channel.
    // Apparently just using the CGIFx flag will do the job, but I trust the
    // manual about as far as I can spit thru my teeth into the wind.
    _base->IFCR = (DMA_IFCR_CGIF1 | DMA_IFCR_CTCIF1 | DMA_IFCR_CHTIF1 | DMA_IFCR_CTEIF1) << (_channelIdx * 4);

} // Reset

/// Start a new transfer on the DMA channel.
///
void STM32F3xxDMADriver::Start(Priority priority, bool incrementMem, void* pmemory, uint16_t count)
{
    // Re-Enable the IRQ (if used)
    EnableIRQ(true);
    // Initialise Channel Control Register with ENABLE OFF
    _pchannel->CCR = _baseConfig | (priority << BIT_POSN(DMA_CCR_PL));
    if (incrementMem)
    {
        _pchannel->CCR |= DMA_CCR_MINC;
    }
    // Memory base Address
    _pchannel->CMAR = (uint32_t)pmemory;
    // Transfer Count
    _pchannel->CNDTR = count;
    if (_useISR)
    {
        // DMA Transfer Complete Interrupt Enable
        _pchannel->CCR |= DMA_CCR_TCIE;
    }
    // Enable DMA Channel
    _pchannel->CCR |= DMA_CCR_EN;

} // Start

/// Wait for a DMA channel to complete a transfer.
///
bool STM32F3xxDMADriver::WaitForTransferComplete(uint32_t countOut /*=10000*/)
{
    uint32_t count = 0;
    while ((_base->ISR & (DMA_ISR_TCIF1 << (_channelIdx * 4))) == 0 && count++ < countOut)
        ;
    return count < countOut;

} // WaitForTransferComplete

void STM32F3xxDMADriver::SetIRQPriority(uint8_t preemptionPriority, uint8_t subPriority)
{
    if (!_useISR)
    {
        return;
    }
    NVIC_SetPriority((IRQn_Type)GetIRQChannel(), NVIC_EncodePriority(STM32F3xxuPDriver::NVICPriorityGrouping, preemptionPriority, subPriority));

} // SetIRQPriority

void STM32F3xxDMADriver::EnableIRQ(bool enable)
{
    if (!_useISR)
    {
        return;
    }

    if (enable)
    {
        NVIC_EnableIRQ((IRQn_Type)GetIRQChannel());
    }
    else
    {
        NVIC_DisableIRQ((IRQn_Type)GetIRQChannel());
    }

} // EnableIRQ

IRQNumber STM32F3xxDMADriver::GetIRQChannel()
{
    if (_base == DMA1)
    {
        // DMA1 IRQ channels are consecutive!
        return (IRQn_Type)(DMA1_Channel1_IRQn + _channelIdx);
    }

    return (IRQn_Type)(DMA2_Channel1_IRQn + _channelIdx);

} // GetIRQChannel
