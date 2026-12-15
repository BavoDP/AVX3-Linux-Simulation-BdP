/// Provides a generic interface into STM32F4xx DMA.
///
/// @file   STM32F4xxDMADriver.cpp
/// @author NE
/// @date   01/06/2016
///

// Includes

#include "HJHAL/Extensions/STM32F4xxDMADriver.h"

// NOTE: - Have to include uPDriver BEFORE HJ_STM32F4xx to
// avoid macros clashing with the Port enum
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"

#include "HJ_STM32F4xx.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/BitArithmetic.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE;

using HamJet::Drivers::STM32F4xxDMADriver;

// Defines

// Types

// External data

// Local data
uint16_t STM32F4xxDMADriver::_streams;
IFunctor1<void, uint_fast8_t>* STM32F4xxDMADriver::_pXferCompleteIsrFuncs[NumStreams];


// Constant data

// Global data

// Macros

// External Functions

extern "C"
{
// 'C' ISR Vectors

void DMA1Stream0_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->LIFCR = DMA_LIFCR_CTCIF0 | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CFEIF0;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[0])(0);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream0_IRQHandler, DMA1Stream0_ISR)

void DMA1Stream1_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->LIFCR = DMA_LIFCR_CTCIF1 | DMA_LIFCR_CHTIF1 | DMA_LIFCR_CTEIF1 | DMA_LIFCR_CDMEIF1 | DMA_LIFCR_CFEIF1;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[1])(1);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream1_IRQHandler, DMA1Stream1_ISR)

void DMA1Stream2_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->LIFCR = DMA_LIFCR_CTCIF2 | DMA_LIFCR_CHTIF2 | DMA_LIFCR_CTEIF2 | DMA_LIFCR_CDMEIF2 | DMA_LIFCR_CFEIF2;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[2])(2);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream2_IRQHandler, DMA1Stream2_ISR)

void DMA1Stream3_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->LIFCR = DMA_LIFCR_CTCIF3 | DMA_LIFCR_CHTIF3 | DMA_LIFCR_CTEIF3 | DMA_LIFCR_CDMEIF3 | DMA_LIFCR_CFEIF3;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[3])(3);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream3_IRQHandler, DMA1Stream3_ISR)

void DMA1Stream4_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->HIFCR = DMA_HIFCR_CTCIF4 | DMA_HIFCR_CHTIF4 | DMA_HIFCR_CTEIF4 | DMA_HIFCR_CDMEIF4 | DMA_HIFCR_CFEIF4;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[4])(4);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream4_IRQHandler, DMA1Stream4_ISR)

void DMA1Stream5_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->HIFCR = DMA_HIFCR_CTCIF5 | DMA_HIFCR_CHTIF5 | DMA_HIFCR_CTEIF5 | DMA_HIFCR_CDMEIF5 | DMA_HIFCR_CFEIF5;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[5])(5);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream5_IRQHandler, DMA1Stream5_ISR)

void DMA1Stream6_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->HIFCR = DMA_HIFCR_CTCIF6 | DMA_HIFCR_CHTIF6 | DMA_HIFCR_CTEIF6 | DMA_HIFCR_CDMEIF6 | DMA_HIFCR_CFEIF6;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[6])(6);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream6_IRQHandler, DMA1Stream6_ISR)

void DMA1Stream7_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA1->HIFCR = DMA_HIFCR_CTCIF7 | DMA_HIFCR_CHTIF7 | DMA_HIFCR_CTEIF7 | DMA_HIFCR_CDMEIF7 | DMA_HIFCR_CFEIF7;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[7])(7);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA1_Stream7_IRQHandler, DMA1Stream7_ISR)

void DMA2Stream0_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->LIFCR = DMA_LIFCR_CTCIF0 | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CFEIF0;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[8])(8);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream0_IRQHandler, DMA2Stream0_ISR)

void DMA2Stream1_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->LIFCR = DMA_LIFCR_CTCIF1 | DMA_LIFCR_CHTIF1 | DMA_LIFCR_CTEIF1 | DMA_LIFCR_CDMEIF1 | DMA_LIFCR_CFEIF1;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[9])(9);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream1_IRQHandler, DMA2Stream1_ISR)

void DMA2Stream2_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->LIFCR = DMA_LIFCR_CTCIF2 | DMA_LIFCR_CHTIF2 | DMA_LIFCR_CTEIF2 | DMA_LIFCR_CDMEIF2 | DMA_LIFCR_CFEIF2;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[10])(10);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream2_IRQHandler, DMA2Stream2_ISR)

void DMA2Stream3_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->LIFCR = DMA_LIFCR_CTCIF3 | DMA_LIFCR_CHTIF3 | DMA_LIFCR_CTEIF3 | DMA_LIFCR_CDMEIF3 | DMA_LIFCR_CFEIF3;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[11])(11);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream3_IRQHandler, DMA2Stream3_ISR)

void DMA2Stream4_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->HIFCR = DMA_HIFCR_CTCIF4 | DMA_HIFCR_CHTIF4 | DMA_HIFCR_CTEIF4 | DMA_HIFCR_CDMEIF4 | DMA_HIFCR_CFEIF4;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[12])(12);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream4_IRQHandler, DMA2Stream4_ISR)

void DMA2Stream5_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->HIFCR = DMA_HIFCR_CTCIF5 | DMA_HIFCR_CHTIF5 | DMA_HIFCR_CTEIF5 | DMA_HIFCR_CDMEIF5 | DMA_HIFCR_CFEIF5;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[13])(13);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream5_IRQHandler, DMA2Stream5_ISR)

void DMA2Stream6_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->HIFCR = DMA_HIFCR_CTCIF6 | DMA_HIFCR_CHTIF6 | DMA_HIFCR_CTEIF6 | DMA_HIFCR_CDMEIF6 | DMA_HIFCR_CFEIF6;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[14])(14);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream6_IRQHandler, DMA2Stream6_ISR)

void DMA2Stream7_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // Clear ALL DMA pending interrupt bits for Stream
    DMA2->HIFCR = DMA_HIFCR_CTCIF7 | DMA_HIFCR_CHTIF7 | DMA_HIFCR_CTEIF7 | DMA_HIFCR_CDMEIF7 | DMA_HIFCR_CFEIF7;
    // Call the Function
    (*STM32F4xxDMADriver::_pXferCompleteIsrFuncs[15])(15);
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(DMA2_Stream7_IRQHandler, DMA2Stream7_ISR)

}   // extern "C"


// Local Functions

// Class Implementation

/// Create a new DMA stream.
///
STM32F4xxDMADriver::STM32F4xxDMADriver(uint_fast8_t stream, uint_fast8_t channel, XferSize xferSize, bool isCircular, bool readFromMem,
                                        volatile void* pperipheral, IFunctor1<void, uint_fast8_t>* pXferCompleteIsrFunc /*=nullptr*/)
{
    // Check it's a valid stream number
    _TRACE_ASSERT_(stream < NumStreams);
    // Check the stream isn't already being used
    _TRACE_ASSERT_((_streams & (1 << stream)) == 0);
    // Mark the stream as in-use
    _streams |= (1 << stream);
    // Check it's a valid channel number
    _TRACE_ASSERT_(channel < NumChansPerStream);

    // Enable DMA clock
    if (stream > 7)
    {
        // Streams 8-15 are DMA2
        PERIPHERAL_BIT_BAND(&(RCC->AHB1ENR), BIT_POSN(RCC_AHB1ENR_DMA2EN)) = 1;
        _base = (DMARegisters*) DMA2;
        _streamIdx = stream - 8;
        _pstream = (DMAStreamRegisters*) &(DMA2_Streamx[_streamIdx]);
    }
    else
    {
        // Streams 0-7 are DMA1
        PERIPHERAL_BIT_BAND(&(RCC->AHB1ENR), BIT_POSN(RCC_AHB1ENR_DMA1EN)) = 1;
        _base = (DMARegisters*) DMA1;
        _streamIdx = stream;
        _pstream = (DMAStreamRegisters*) &(DMA1_Streamx[_streamIdx]);
    }

    // Store the ISR Function pointer
    _pXferCompleteIsrFuncs[stream] = pXferCompleteIsrFunc;
    if (pXferCompleteIsrFunc != nullptr)
    {
        _useISR = true;
        NVIC_EnableIRQ((IRQn_Type) GetIRQStream());
    }
    else
    {
        _useISR = false;
    }

    // DMA Stream Configuration
    // Channel = <channel>
    // Mem 2 Mem Mode = Disabled
    // Priority = [set at Start()]
    // Memory Size = Peripheral Size = <xferSize>
    // Memory Increment = [set at Start()]
    // Peripheral Increment = Disabled
    // Circular Mode = <isCircular>
    // Direction = <readFromMem>
    _baseConfig = (channel << BIT_POSN(DMA_SxCR_CHSEL)) |
                  (xferSize << BIT_POSN(DMA_SxCR_MSIZE)) |
                  (xferSize << BIT_POSN(DMA_SxCR_PSIZE)) |
                  (isCircular << BIT_POSN(DMA_SxCR_CIRC)) |
                  (readFromMem << BIT_POSN(DMA_SxCR_DIR));

    Reset();

    _pstream->PAR = (uint32_t)pperipheral;
}

/// Reset the DMA stream.
///
void STM32F4xxDMADriver::Reset()
{
    // Disable the IRQ (it is re-enabled automagically by Start())
    EnableIRQ(false);
    // Reset Stream Control Register
    _pstream->CR = 0;
    // Reset Stream remaining bytes register
    _pstream->NDTR = 0;
    // Reset ALL interrupt pending bits for Stream.
    // Determine the Flag bits. It's always the Flags for Stream '0' shifted according to the Stream ID:
    //  Stream 0 & 4 : Shift  0 bits
    //  Stream 1 & 5 : Shift  6 bits
    //  Stream 2 & 6 : Shift 16 bits
    //  Stream 3 & 7 : Shift 22 bits
    // Feel free to check my maths!
    // See the STM32F4xx Reference Manual : Section 10.5 - DMA Registers.
    // Para 10.5.3 (DMA_LIFCR) and 10.5.4 (DMA_HIFCR)
    uint32_t bitMask = (DMA_LIFCR_CTCIF0 | DMA_LIFCR_CHTIF0 | DMA_LIFCR_CTEIF0 | DMA_LIFCR_CDMEIF0 | DMA_LIFCR_CFEIF0) <<
                        ( ((_streamIdx % 4) * 6) + (((_streamIdx % 4) / 2) * 4) );
    if (_streamIdx > 3)
    {
        _base->HIFCR = bitMask;
    }
    else
    {
        _base->LIFCR = bitMask;
    }
}

/// Start a new transfer on the DMA stream.
///
void STM32F4xxDMADriver::Start(Priority priority, bool incrementMem, void* pmemory, uint16_t count)
{
    // Don't do anything if memory is a nullptr
    _DEBUG_ASSERT_(pmemory != nullptr);
    if (pmemory == nullptr)
    {
        return;
    }

    // Initialise Stream Control Register with ENABLE OFF
    _pstream->CR = _baseConfig |
                   (priority << BIT_POSN(DMA_SxCR_PL)) |
                   (incrementMem << BIT_POSN(DMA_SxCR_MINC));
    // Memory base Address
    _pstream->M0AR = (uint32_t)pmemory;
    // Transfer Count
    _pstream->NDTR = count;
    if (_useISR)
    {
        // DMA Transfer Complete Interrupt Enable
        _pstream->CR |= DMA_SxCR_TCIE;
    }

    // Re-Enable the IRQ (if used)
    EnableIRQ(true);

    // Enable DMA Stream
    _pstream->CR |= DMA_SxCR_EN;
}

/// Wait for a DMA stream to complete a transfer.
///
bool STM32F4xxDMADriver::WaitForTransferComplete(uint32_t countOut /*=10000*/)
{
    uint32_t count = 0;
    // Pending: NCF: this needs tidying, just put this way for a quick fix
    if (_streamIdx > 3)
    {
        if (_streamIdx > 5)
        {
            while ((_base->HISR & (DMA_HISR_TCIF6 << ((_streamIdx - 6) * 6))) == 0
                && count++ < countOut)
                ;
        }
        else
        {
            while ((_base->HISR & (DMA_HISR_TCIF4 << ((_streamIdx - 4) * 6))) == 0
                && count++ < countOut)
                ;
        }
    }
    else
    {
        if (_streamIdx > 1)
        {
            while ((_base->LISR & (DMA_LISR_TCIF2 << ((_streamIdx - 2) * 6))) == 0
                && count++ < countOut)
                ;
        }
        else
        {
            while ((_base->LISR & (DMA_LISR_TCIF0 << (_streamIdx * 6))) == 0
                && count++ < countOut)
                ;
        }
    }
    return count < countOut;
}

void STM32F4xxDMADriver::SetIRQPriority(uint8_t preemptionPriority, uint8_t subPriority)
{
    if (!_useISR)
    {
        return;
    }
    NVIC_SetPriority((IRQn_Type) GetIRQStream(), NVIC_EncodePriority(STM32F4xxuPDriver::NVICPriorityGrouping, preemptionPriority, subPriority));
}

void STM32F4xxDMADriver::EnableIRQ(bool enable)
{
    if (!_useISR)
    {
        return;
    }

    if (enable)
    {
        NVIC_EnableIRQ((IRQn_Type) GetIRQStream());
    }
    else
    {
        NVIC_DisableIRQ((IRQn_Type) GetIRQStream());
    }
}


IRQNumber STM32F4xxDMADriver::GetIRQStream()
{
    if (_base == DMA1)
    {
        if (_streamIdx == 7)
        {
            return (IRQn_Type)DMA1_Stream7_IRQn;
        }
        else
        {
            return (IRQn_Type)(DMA1_Stream0_IRQn + _streamIdx);
        }
    }
    // MUST be DMA2
    if (_streamIdx > 4)
    {
        return (IRQn_Type)(DMA2_Stream5_IRQn + (_streamIdx - 5));
    }
    else
    {
        return (IRQn_Type)(DMA2_Stream0_IRQn + _streamIdx);
    }
}
