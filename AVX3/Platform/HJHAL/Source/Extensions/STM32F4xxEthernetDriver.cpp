#include "HamRTime/OSAL.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJHAL/Extensions/STM32F4xxEthernetDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/ByteRepresentation.h"
#include "HJ_STM32F4xx.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Data::Utilities;

// External Functions
extern "C"
{
    // 'C' ISR Vectors
    void ETH_ISR(void)
    {
        // This is needed to support Nested Interrupts
        HamJet::RTE::OSAL::EnterISR();
        STM32F4xxEthernetDriver::EthInterrupt();
        HamJet::RTE::OSAL::ExitISR();
    }
    // Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
    CREATE_ALIAS(ETH_IRQHandler, ETH_ISR)
}


STM32F4xxEthernetDriver::STM32F4xxEthernetDriver( EthernetDriver::HardwareConfig config, uint16_t phyAddress,
                                                  ExternalInterruptDriver& phyInterrupt, uint32_t phyInterruptChannel,
                                                  ISettable* prxEvent, ISettable* ptxEvent ) :
    EthernetDriver(),
    _Config(config), _PHYAddress(phyAddress),
    _PHYInterruptCallback( this, &STM32F4xxEthernetDriver::HandlePhyInterrupt),
    _PHYInterruptChannel( phyInterruptChannel ),
    _prxEvent(prxEvent), _ptxEvent(ptxEvent),
    _interfaceConfig(InvalidInterfaceConfig),
    _macAddressHigh(0), _macAddressLow(0),
    _pnextTxDescriptor(nullptr), _pcurrentRxDescriptor(nullptr),
    _currentFrameLength(0), _currentFrameSegmentCount(0),
    _state(DriverState::NotInitialised),
    _linkIsUp(false), _autoNegotiationComplete(false), _anar(0), _anlpar(0),
    _deviceFault( _ErrorIncrement, _ErrorDecrement ),
    _deviceErrorCount( 0 ),
    _commsFault( _ErrorIncrement, _ErrorDecrement ),
    _commsErrorCount( 0, 0, 0, 0 ),
    _dmaomrLastWrite(0), _dmabmrLastWrite(0), _maccrLastWrite(0)
{

    // Select Media Interface: MII or RMII
    // This needs to be done while "the Ethernet control is under reset of before enabling clocks"
    // PENDING - The controller isn't being held in Reset (not sure how to do that) but we do
    //           reset it below - is that sufficient?
    bool isRMII = ((_Config & HardwareConfig::MediaInterface) == HardwareConfig::MediaInterfaceRMII);
    if (isRMII)
    {
        SYSCFG->PMC |= SYSCFG_PMC_MII_RMII_SEL;
    }
    else
    {
        SYSCFG->PMC &= ~SYSCFG_PMC_MII_RMII_SEL;
    }

    // Enable the MAC & Ethernet clocks
    RCC->AHB1ENR |= RCC_AHB1ENR_ETHMACEN | RCC_AHB1ENR_ETHMACRXEN | RCC_AHB1ENR_ETHMACTXEN;

    phyInterrupt.Arm( phyInterruptChannel, _PHYInterruptCallback );

    NVIC_SetPriority(ETH_IRQn, NVIC_EncodePriority(STM32F4xxuPDriver::NVICPriorityGrouping, _InterruptPrePriority, _InterruptSubPriority));
    NVIC_EnableIRQ(ETH_IRQn);

    // Get initial autonegotiation register states
    ReadPHYRegister( _PHY_ANAR, _anar );
    ReadPHYRegister( _PHY_ANLPAR, _anlpar );

    // Defer the actual initialisation until later
    // as the interface configuration may be set at runtime
}

ErrorNo STM32F4xxEthernetDriver::Init( EthernetInterfaceConfig interfaceConfig, uint16_t macAddressHigh, uint32_t macAddressLow )
{
    // Don't need to check _state here - we can re-initialise the device at any
    // time. This driver is only intended to be single threaded (apart from
    // ISRs, and they don't check _state), so we'll update _state at the end of
    // this method as appropriate.
    _interfaceConfig = interfaceConfig;
    _macAddressHigh = macAddressHigh;
    _macAddressLow = macAddressLow;

    // --- Reset ---

    // MAC Software reset
    // Set the SR bit: resets all MAC subsystem internal registers and logic
    // (not just DMA). After reset all the registers holds their respective
    // reset values
    EnforceWriteDelay(_dmabmrLastWrite);
    ETH->DMABMR |= ETH_DMABMR_SR;
    _dmabmrLastWrite = uPDriver::Instance().GetTickCount();

    // Need to wait for the ETH_DMABMR_SR bit to be cleared before writing any other
    // MAC registers, but in the meantime we can reset the PHY

    // PHY Software Reset
    if ( !WritePHYRegister( _PHY_BMCR, _PHY_BMCR_RESET ) )
    {
        // Can't even talk to the PHY - give up now
        _state = DriverState::Error;
        return ErrorDevice;
    }

    // Wait for the PHY to reset: just 5 us
    STM32F4xxuPDriver::Instance().Delay((uint16_t) (_PHYResetDelay));

    // PENDING - The order here is a little different to the STM32Cube driver
    // which does autonegotiation first (after resetting and setting up the SMI clock)
    // Here we do as much initialisation as possible before doing autonegotiation
    // because that takes a glacial amount of time to complete (2-3 s) so we have to handle completion
    // in an interrupt, so want to avoid having to do much further processing so that initialisation can
    // complete in the ISR rather than having to poll to complete Initialisation, which we've always
    // tried to avoid.

    bool somethingBadHasHappened = false;

    // ---- If not doing auto-negotiation, turn it off and set the speed and duplex in the PHY
    if ( ( interfaceConfig & EthernetInterfaceConfig::AutoNegotiation ) == EthernetInterfaceConfig::AutoNegotiationOff )
    {
        // No autonegotiation
        // Write PHY Basic Mode Control Register
        // Set:
        //  - RESET = 0 (don't reset)
        //  - LOOPBACK  = 0 (no loopback)
        //  - SPEED = <configured speed>
        //  - AUTO-NEGOTIATION = 0 (no auto-negotiation)
        //  - POWER DOWN = 0 (don't power down)
        //  - ISOLATE = 0 (don't isolate... lucky PHY the rest of us are isolated :-( )
        //  - RESTART AUTO-NEGOTIATION = 0 (irrelevant as auto-negotiation off)
        //  - DUPLEX MODE = <configured mode>
        //  - COLLISION TEST = 0 (no collision test)
        uint32_t bmcr = ( ( interfaceConfig & EthernetInterfaceConfig::Speed == EthernetInterfaceConfig::Speed10M ) ?
                          _PHY_BMCR_SPEED_SELECT_10M : _PHY_BMCR_SPEED_SELECT_100M ) |
                        ( ( interfaceConfig & EthernetInterfaceConfig::Mode == EthernetInterfaceConfig::ModeHalfDuplex ) ?
                          _PHY_BMCR_DUPLEX_MODE_HALF : _PHY_BMCR_DUPLEX_MODE_FULL );
        somethingBadHasHappened = somethingBadHasHappened || !WritePHYRegister(_PHY_BMCR, bmcr );
    }
    else
    {
        // Doing auto-negotiation
        // No need to write the register as the reset values are perfect
        // PENDING - this is the case on the EIU due to the strap configuration (i.e. pull ups on "strap" pins)
        //           but may not necessarily be the case on other units
        //_state = DriverState::AwaitingAutoNegotiation;

        // Clear any speed and mode setting
        // - they will need to be set by auto-negotiation
        if ( (_interfaceConfig & EthernetInterfaceConfig::AutoNegotiation) == EthernetInterfaceConfig::AutoNegotiationOn )
        {
            _interfaceConfig = (EthernetInterfaceConfig) (_interfaceConfig & ~( EthernetInterfaceConfig::Speed | EthernetInterfaceConfig::Mode ));
        }
    }

    // Wait for the MAC Software Reset to complete (will likely be done by now anyway)
    somethingBadHasHappened = somethingBadHasHappened || !WaitForStatus( ETH->DMABMR, 0, ETH_DMABMR_SR  );

    // ---- MAC & DMA basic initialisation ----
    somethingBadHasHappened = somethingBadHasHappened || !InitMACDMA(macAddressHigh, macAddressLow);

    // ---- Init TX and RX descriptors ----
    if (! somethingBadHasHappened )
    {
        InitRxDescriptors();
        InitTxDescriptors();
    }

    // --- Init interrupts
    somethingBadHasHappened = somethingBadHasHappened || !InitInterrupts();

    // --- Init PHY LED
    somethingBadHasHappened = somethingBadHasHappened || !InitPHYLED();

    if ( ( interfaceConfig & EthernetInterfaceConfig::AutoNegotiation ) == EthernetInterfaceConfig::AutoNegotiationOff )
    {
        // No autonegotiation - start the MAC and DMA!
        // _state will be set by StartEthernet
        somethingBadHasHappened = somethingBadHasHappened || !StartEthernet();
    }
    else
    {
        // Doing auto-negotiation
        // else auto-negotiation enabled. Will start ethernet once the
        // auto-negotiation interrupt is fired
        _state = DriverState::AwaitingAutoNegotiation;
    }

    // Update autonegotiation register statuses
    ReadPHYRegister( _PHY_ANAR, _anar );
    ReadPHYRegister( _PHY_ANLPAR, _anlpar );

    _updateErrorCountersTimer.Start( _UpdateErrorCountersPeriod );
    return (somethingBadHasHappened) ? ErrorDevice : ErrorOK;
}

void STM32F4xxEthernetDriver::Tick()
{
    // The Tick is needed because we although we get interrupts for events that
    // we need to respond to, the actions required take too long to complete in
    // interrupts. We could use timers to achieve the same behaviour, but the Timer
    // is not thread-safe so starting/stopping it in interrupts and the main thread is not
    // possible, and so it becomes simpler to just have a Tick method.

    // Updating the error counters is fairly slow, and is just for diagnostic
    // purposes, so do it infrequently
    if ( _updateErrorCountersTimer.IsExpired() )
    {
        UpdateErrorCounters();
        _updateErrorCountersTimer.Start( _UpdateErrorCountersPeriod );
    }

    // Increment the RxOverrun counter
    // Reading DMAMFBOCR clears it, so no double counting here
    RxOverruns += ETH->DMAMFBOCR & ETH_DMAMFBOCR_MFC;

    if ( (ETH->DMASR & ETH_DMASR_FBES) == ETH_DMASR_FBES )
    {
        // Fatal bus error!
        BusErrors++;
        if (_state != DriverState::NotInitialised)
        {
            // Only recovery from a fatal bus error is to reset the peripheral
            // PENDING - It isn't actually necessary to Reset the PHY which Init will do.
            Init( _interfaceConfig, _macAddressHigh, _macAddressLow );
        }
    }

    switch (_state)
    {
    case DriverState::Running:
        if (!_linkIsUp)
        {
            // Handle link down
            // _state will be set by StopEthernet
            StopEthernet();
        }
        break;
    case DriverState::Stopped:
        if (_linkIsUp)
        {
            // Handle link up
            if ( (_interfaceConfig & EthernetInterfaceConfig::AutoNegotiation) == EthernetInterfaceConfig::AutoNegotiationOff )
            {
                // _state will be set by StartEthernet
                StartEthernet();
            }
            else
            {
                // Even if AutoNegoation has already completed at this point, we'll handle
                // that on the next Tick. This could add some delay (unlikely) but it makes
                // the codepath much cleaner
                _state = DriverState::AwaitingAutoNegotiation;
            }

        }
        break;
    case DriverState::AwaitingAutoNegotiation:
        if (_autoNegotiationComplete)
        {
            _autoNegotiationComplete = false;
            // _state will be set by AutoNegotiatiationComplete
            HandleAutoNegotiationComplete();
        }
        break;
    case DriverState::Error:
    case DriverState::NotInitialised:
    default:
        // No action required
        break;
    }
}

/// Get the next available Tx buffer
/// @param  bufferLength   Will be set to the length of the returned buffer
///
/// @returns               Pointer to the buffer, or nullptr if not available
///
uint8_t* STM32F4xxEthernetDriver::NextTxBuffer( uint32_t& bufferLength )
{
    if ( ( _pnextTxDescriptor == nullptr ) ||
         ( ( _pnextTxDescriptor->StatusAndControl & _DMADESC_TDES0_OWN  ) == _DMADESC_TDES0_OWN ) )
    {
        // Buffer owned by DMA - no available buffers
        bufferLength = 0;
        return nullptr;
    }
    bufferLength = _BufferSize;
    return (uint8_t*) _pnextTxDescriptor->pBuffer1;
}

/// Send the frame contained in the tx buffer
/// @returns   An error number representing the success or failure
///
ErrorNo STM32F4xxEthernetDriver::StartTransmit( uint32_t frameLength )
{
    if ( _state != DriverState::Running )
    {
        // Only try and send if we're up and running!
        // Try again later
        return ErrorAgain;
    }
    if ( frameLength > _BufferSize )
    {
        // Not possible with the current implementation!
        // It is possible for frames to span multiple buffers / descriptors -
        // if this is required feel free to implement it!
        return ErrorInvalid;
    }

    // Set the generic control bits
    // Have to do this every time as the DMA clears them
    SetTxDescriptorControlBits(*_pnextTxDescriptor);

    // Set bits to indicate this is the first and last segment of the frame,
    // and to enable the interrupt on completion
    _pnextTxDescriptor->StatusAndControl |= _DMADESC_TDES0_FS | _DMADESC_TDES0_LS | _DMADESC_TDES0_IC;

    // Set the frame length
    _pnextTxDescriptor->ControlAndBufferSize = SHIFT_AND_MASK( frameLength, _DMADESC_TDES1_TBS1 );

    // Set OWN to release this buffer to the DMA
    _pnextTxDescriptor->StatusAndControl |= _DMADESC_TDES0_OWN;

    // Clear the Tx Buffer unavailable flag - this is set by the DMA when it runs
    // out of data to send
    if ( (ETH->DMASR & ETH_DMASR_TBUS) != 0)
    {
        // For this register, writing zero has no effect and writing 1 clears a bit (WTF?)
        ETH->DMASR = ETH_DMASR_TBUS;
        // Writing *anything* to the DMATPDR will cause the DMA to start polling again
        ETH->DMATPDR = 0;
    }

    _pnextTxDescriptor = _pnextTxDescriptor->pNextDescriptor;

    return ErrorOK;
}

/// Get the total length of the next received frame
///
uint32_t STM32F4xxEthernetDriver::RxFrameLength()
{
    if ( ( _state != DriverState::Running ) || (  _pcurrentRxDescriptor == nullptr ) )
    {
        // Not running, or the Rx descripor pointer is null for some other
        // reason - no frames available
        return 0;
    }
    if ( ( _pcurrentRxDescriptor->StatusAndControl & _DMADESC_RDES0_OWN ) != _DMADESC_RDES0_OWN )
    {
        // There is a frame! Spin through descriptors until we find the last segment
        _currentFrameSegmentCount = 1;
        DMADescriptor* pdescriptor = _pcurrentRxDescriptor;
        bool loopAround = false;
        bool reachedDMAOwned = false;
        while ( ( (pdescriptor->StatusAndControl & _DMADESC_RDES0_LS) != _DMADESC_RDES0_LS ) &&
                !loopAround && !reachedDMAOwned )
        {
            _currentFrameSegmentCount++;
            pdescriptor = (DMADescriptor*) pdescriptor->pNextDescriptor;

            if ( ( pdescriptor->StatusAndControl & _DMADESC_RDES0_OWN ) != _DMADESC_RDES0_OWN )
            {
                // Reached a descriptor owned by the DMA without finding the end
                // of the frame. This can happen if the transfer is still in progress
                reachedDMAOwned = true;
            }
            if ( pdescriptor == _pcurrentRxDescriptor )
            {
                // Back at the start without finding a descriptor owned by DMA
                // or an end of frame descriptor
                // This is very very bad!
                loopAround = true;
            }
        }
        if (loopAround)
        {
            _currentFrameLength = 0;
            // PENDING - What to do? Seems unlikely this would happen
        }
        else if (reachedDMAOwned)
        {
            // Frame not ready yet. When it is the interrupt will fire
            // and we'll set the rx event
            _currentFrameLength = 0;
        }
        else
        {
            if ( pdescriptor->StatusAndControl & _DMADESC_RDES0_ES )
            {
                // Some sort of error with this frame
                // We could check individual error bits to determine the nature
                // of the error, but for now just drop it and count the error
                FramesWithErrors++;
                _currentFrameLength = 0;
                // We're not going to pass this frame up to the application, so
                // RxFrameFetched to release the descriptors back to DMA
                RxFrameFetched();
            }
            else
            {
                // PENDING - the STM32Cube driver subtracts four for the CRC here
                _currentFrameLength = ( pdescriptor->StatusAndControl & _DMADESC_RDES0_FL ) >> BIT_POSN( _DMADESC_RDES0_FL );
            }
        }
    }
    else
    {
        // No frames for us - set frameLength = 0
        _currentFrameLength = 0;
        _currentFrameSegmentCount = 0;
    }

    return _currentFrameLength;
}

/// Get a pointer to the rx frame with a given offset
/// Frames may be spread over multiple buffers. bufferLength
/// specified how many bytes may be read from the returned pointer
/// Call this function multiple times until all bytes have been read
///
/// @param   offset        Desired offset into the frame of the returned pointer
/// @param   bufferLength  Will be set to how many bytes can be read using the
///                        returned pointer.
/// @returns   Pointer to frame data with the specified offset
///
uint8_t* STM32F4xxEthernetDriver::RxFrame( uint32_t offset, uint32_t& bufferLength )
{
    if ( (_state != DriverState::Running) || (_currentFrameLength == 0) || (offset >= _currentFrameLength))
    {
        return nullptr;
    }

    // Figure out the number in the chain
    uint32_t frameNumber = offset / _BufferSize;
    uint32_t frameOffset = offset % _BufferSize;

    // Walk to find the descriptor (can't just use pointer artithmetic cos it's a ring)
    volatile DMADescriptor* pdescriptor = _pcurrentRxDescriptor;
    for ( uint_fast8_t i = 0; i < frameNumber; i++)
    {
        pdescriptor = pdescriptor->pNextDescriptor;
    }
    if ( (_currentFrameLength - offset ) < _BufferSize )
    {
        bufferLength = _currentFrameLength - offset;
    }
    else
    {
        bufferLength = _BufferSize;
    }
    return pdescriptor->pBuffer1 + frameOffset;
}

/// Signal to the driver that the current Rx frame has been read by the application
/// and that the buffer(s) may be re-used.
///
void STM32F4xxEthernetDriver::RxFrameFetched()
{
    if (_state != DriverState::Running)
    {
        // Not running - don't do anything
        return;
    }

    for (uint_fast8_t i = 0; i < _currentFrameSegmentCount; i++)
    {
        // Set the OWN bit to release the buffer to the descriptor
        _pcurrentRxDescriptor->StatusAndControl |= _DMADESC_RDES0_OWN;

        // Here we increment the _pcurrentRxDescriptor so that after the loop it
        // will point to the one that will (eventually) contain the next
        // received frame copied by the DMA
        _pcurrentRxDescriptor = (DMADescriptor*) _pcurrentRxDescriptor->pNextDescriptor;
    }
    _currentFrameLength = 0;
    _currentFrameSegmentCount = 0;

    // If the Rx Buffer unavailable flag is set, clear it and resume receiption
    if (ETH->DMASR & ETH_DMASR_RBUS != 0)
    {
        // For this register, writing zero has no effect and writing 1 clears a bit (WTF?)
        ETH->DMASR = ETH_DMASR_RBUS;
        // Writing *anything* to the DMATPDR will cause the DMA to start polling again
        ETH->DMARPDR = 0;
    }
}

void STM32F4xxEthernetDriver::DumpCounters()
{
    Trace::WriteLine( "STM32F4xxEthernetDriver:" );
    Trace::WriteLine( "  Received & Queued             %d", ReceivedAndQueued );
    Trace::WriteLine( "  Received Frames with Errors   %d", FramesWithErrors );
    Trace::WriteLine( "  Transmitted                   %d", Transmitted );
    Trace::WriteLine( "  Transmit Errors               %d", TransmitErrors );
    Trace::WriteLine( "  Bus Errors                    %d", BusErrors );
    Trace::WriteLine( "  Rx Overruns                   %d", RxOverruns );
    Trace::WriteLine( "  Link-Ups                      %d", LinkUps );
    Trace::WriteLine( "  Remote Faults                 %d", RemoteFaults );
    Trace::WriteLine( "  PHY Comms Errors              %d", PHYCommsErrors );
    Trace::WriteLine( "  MMC Txed Good Frames          %d", MMCTransmittedGoodFrames() );
    Trace::WriteLine( "  MMC Rxed Good Frames          %d", MMCReceivedGoodFrames() );
    Trace::WriteLine( "  MMC Rxed Frames w/ CRC Error  %d", MMCReceivedCRCErrorFrames() );
    Trace::WriteLine( "  MMC Rxed Frames w/ Algn Error %d", MMCReceivedAlignmentErrorFrames() );
    Trace::WriteLine( "" );
}


/// ---- EthernetDriverDiagnostics implementation ----

uint16_t STM32F4xxEthernetDriver::AutoNegotiationAdvertismentRegister() const
{
    return _anar;
}

uint16_t STM32F4xxEthernetDriver::AutoNegotiationLinkPartnerAbilityRegister() const
{
    return _anlpar;
}

uint32_t STM32F4xxEthernetDriver::MMCTransmittedGoodFrames() const
{
    return ETH->MMCTGFCR;
}

uint32_t STM32F4xxEthernetDriver::MMCReceivedGoodFrames() const
{
    return ETH->MMCRGUFCR;
}

uint32_t STM32F4xxEthernetDriver::MMCReceivedCRCErrorFrames() const
{
    return ETH->MMCRFCECR;
}

uint32_t STM32F4xxEthernetDriver::MMCReceivedAlignmentErrorFrames() const
{
    return ETH->MMCRFAECR;
}

ErrorNo STM32F4xxEthernetDriver::Status() const
{
    ErrorNo status = ErrorInvalid;

    switch (_state)
    {
        case DriverState::NotInitialised:
           status = ErrorNotInitialised;
           break;
        case DriverState::AwaitingAutoNegotiation:
        case DriverState::Running:
        case DriverState::Stopped:
           status = ErrorOK;
           break;
        case DriverState::Error:
           status = ErrorDevice;
           break;
        default:
            // Should never happen!
            // Leave status as ErrorInvalid
            break;
    }
    return status;
}

bool STM32F4xxEthernetDriver::HasDeviceFault() const
{
    return ( Status() != ErrorOK ) || _deviceFault.IsFaulty();
}

bool STM32F4xxEthernetDriver::HasCommunicationsFault() const
{
    if (_linkIsUp)
    {
        return false;
    }
    return ( _commsFault.IsFaulty() );
}

void STM32F4xxEthernetDriver::EthInterrupt()
{
    if (STM32F4xxEthernetDriver::Exists())
    {
        STM32F4xxEthernetDriver::Instance().HandleEthInterrupt();
    }
}


/// ---- Private methods ----

bool STM32F4xxEthernetDriver::InitMACDMA(uint16_t macAddressHigh, uint32_t macAddressLow)
{
    bool somethingBadHasHappened = false;

    // Configure SMI Clock
    // See STM32F469xx & STM32F479xx Reference Manual (RM0386 Rev 5) Table 266 (Page 1488)
    uint32_t hclk = STM32F4xxuPClockDriver::Instance().GetClock(STM32F4xxuPClockDriver::ClockId::HCLK);
    if (hclk < 20000000)
    {
        // Not supported
        somethingBadHasHappened = true;
    }
    else if (hclk <= 35000000)
    {
        ETH->MACMIIAR = WRITE_BITS(ETH->MACMIIAR, ETH_MACMIIAR_CR, ETH_MACMIIAR_CR_Div16);
    }
    else if (hclk <= 60000000)
    {
        ETH->MACMIIAR = WRITE_BITS(ETH->MACMIIAR, ETH_MACMIIAR_CR, ETH_MACMIIAR_CR_Div26);
    }
    else if (hclk <= 100000000)
    {
        ETH->MACMIIAR = WRITE_BITS(ETH->MACMIIAR, ETH_MACMIIAR_CR, ETH_MACMIIAR_CR_Div42);
    }
    else if (hclk <= 150000000)
    {
        ETH->MACMIIAR = WRITE_BITS(ETH->MACMIIAR, ETH_MACMIIAR_CR, ETH_MACMIIAR_CR_Div62);
    }
    else if (hclk <= 216000000)
    {
        ETH->MACMIIAR = WRITE_BITS(ETH->MACMIIAR, ETH_MACMIIAR_CR, ETH_MACMIIAR_CR_Div102);
    }
    else
    {
        // Also not supported
        somethingBadHasHappened = true;
    }

    if (!somethingBadHasHappened)
    {
        // According to the STM32F468 Errata sheet (ES0321 Rev 8), it is necessary to
        // "Ensure a delay of four TX_CLK/RX_CLK clock cycles between the successive write
        // operations to the same register for certain ethernet registers". Affected registers include
        // MACFFR, MACFCR, MACVLANTR, DMAOMR and DMABMR (and other MAC registers we don't touch here)
        // If this is not followed then the second write may be ignored by the hardware, even though
        // reading the register would report the last written value.
        // Four TX_CLK cycles is 0.4 ms. The STM32 cube drivers delay for 1 ms after every register write,
        // but I think that is total overkill as we generally only write each register ONCE at a time.
        // Instead we enforce delays between successive writes using timestamps and delays.

        // ----- Configure MAC regsiters that don't depend on autonegotiation ----

        // MAC Frame Filter config
        // Set:
        //  - RA = 0 (apply address filter to frames)
        //  - HPF = 0 (not relevant as HU & HM set to 0)
        //  - SAF = 0 (no source address filtering)
        //  - SAIF = 0 (not relevant as SA = 0)
        //  - PCF = 0 (do not pass any control frames to the application)
        //  - BFD = 0 (do not filter out broadcast frames)
        //  - PAM = 0, HM = 0 (pass multicast frames that match our destination address - no hash filtering)
        //  - DAIF = 0 (not destination address filtering inversion)
        //  - HU = 0 (pass unicast frames that match our destination address - no has filtering)
        //  - PM = 0 (not promiscuous - enabling would pass ALL frames irregardless of the filter settings)
        ETH->MACFFR = 0;

        // Leave the filter hash table (MACHTHR & MACHTLR) at its reset value of zero
        // as we have not enabled hash filterings
        // PENDING: May wish to allow filtering to be configured

        // MAC Flow control config
        //  - NO hardware flow control
        // PENDING - The STM32F4Cube drivers disable hardware flow control
        //           can't find any references on the pros/cons for enabling it.
        ETH->MACFCR = 0;

        // MAC VLAN Tag Register
        // VLAN inserts an extra tag into the frame header to allow the creation of different
        // virtual LANs within a single physical network
        // Not currently supported
        ETH->MACVLANTR = 0;

        // DMA Operation mode register
        // PENDING - RM says this should be the LAST CSR to be written as part of DMA initialisation
        //           however I think that is referring to the start receive / transmission bits
        //           STM32F4Cube drivers set these bits at this point
        // Set:
        //  - DTCEFD = 0 (drop TCP/IP frames with an invalid CRC)
        //  - RSF = 1 (operate the Rx FIFO in "store and forward" mode. Necessary for offloading CRC checking)
        //  - DFRF = 0 (DO flush frames due to the unavailability of rx buffers)
        //  - TSF = 1 (operate the Tx FIFO in "store and forward" mode)
        //  - TTC = 0 (irrelevant as TSF = 1)
        //  - FEF = 0 (drop error frames)
        //  - FUGF = 0 (drop undersized good frames)
        //  - RTC = 0 (irrelevant as RDF = 0)
        //  - OSF = 0 (process a second tx frame even before the status of the first is obtained)
        // Keep all other bits at their original value

        // Set up a mask for the bits we want to write
        constexpr uint32_t dmaomrMask = ETH_DMAOMR_DTCEFD | ETH_DMAOMR_RSF | ETH_DMAOMR_DFRF | ETH_DMAOMR_TSF |
                                ETH_DMAOMR_TTC | ETH_DMAOMR_FEF | ETH_DMAOMR_FUGF | ETH_DMAOMR_RTC | ETH_DMAOMR_OSF;
        // Clear the bits we want to write and reset
        uint32_t dmaomr = (ETH->DMAOMR & ~dmaomrMask) |
                          ETH_DMAOMR_RSF | ETH_DMAOMR_TSF;
        // WARNING - could block for up to 0.4 ms!
        EnforceWriteDelay(_dmaomrLastWrite);
        ETH->DMAOMR = dmaomr;
        _dmaomrLastWrite = uPDriver::Instance().GetTickCount();

        // DMA bus mode register
        //  - MB = 0 (irrelevant as FB = 1)
        //  - AAB = 1 (address aligned beats)
        //  - FPM = 0 (no programmable burst length (PBL) multiplier)
        //  - USP = 0 (use same PBL for Rx and Tx)
        //  - RDP = 0 (not relevant as USP = 0)
        //  - FB = 1 (use fixed burst length)
        //  - PM = 0 (1:1 Rx to Tx DMA priority)
        //  - PBL = 32 (32 bit burst length)
        //  - EDFE = 1 (Use enhanced descriptor format - required for timestamping & checksum offload) (EDE below)
        //  - DSL = 0 (Descriptor skip length = 0 )
        //  - DA = 0 (round-robin DMA arbitration between Rx and Tx)
        //  Have to leave bits 31:27 at their reset value
        constexpr uint32_t dmabmrMask = ETH_DMABMR_AAB | ETH_DMABMR_FPM | ETH_DMABMR_USP | ETH_DMABMR_RDP |
                                        ETH_DMABMR_FB | ETH_DMABMR_RTPR | ETH_DMABMR_PBL | ETH_DMABMR_EDE |
                                        ETH_DMABMR_DSL | ETH_DMABMR_DA | ETH_DMABMR_SR;
        uint32_t dmabmr = (ETH->DMABMR & ~dmabmrMask ) |
                        ETH_DMABMR_AAB | ETH_DMABMR_FB | SHIFT_AND_MASK( 32, ETH_DMABMR_PBL ) |
                        ETH_DMABMR_EDE;
        EnforceWriteDelay(_dmabmrLastWrite);
        ETH->DMABMR = dmabmr;
        _dmabmrLastWrite = uPDriver::Instance().GetTickCount();

        // HamiltonJet's 36-bit MA-S assignment is 70-B3-D5-82-A.
        // In the Hardware Tables, High (the top 16 bits) is always 0x70B3,
        // and Low (the bottom 32 bits) is always some number in the range 0xD582Annn.
        // Combining these values gives us the MAC in the CPU native little-endian, 8 byte form,
        // represented by the bytes [nn, An, 82, D5, B3, 70, 00, 00].
        // To re-order this into the canonical big-endian order (0x70 first, 0xnn last),
        // take the first 6 bytes (to exclude the empty 2 bytes at the end), then reverse the order.
        const auto mac = ByteRepresentation{ ( (uint64_t)macAddressHigh << 32 ) | macAddressLow }
            .Slice<6>( 0 )
            .Reverse();

        // Once it's been ordered correctly, Low is made up of the first 4 bytes, and High is from the other 2.
        ETH->MACA0LR = mac.Slice<4>( 0 ).Cast<uint32_t>();
        ETH->MACA0HR = mac.Slice<2>( 4 ).Cast<uint16_t>();
    }

    return !somethingBadHasHappened;
}

bool STM32F4xxEthernetDriver::InitInterrupts()
{
    bool success = true;

    //  ---- DMA Interrupts ----
    // Enable the Rx & Tx interrupts
    ETH->DMAIER = ETH_DMAIER_NISE | ETH_DMAIER_RIE | ETH_DMAIER_TIE;

    // ---- MMC Interrupts ----
    // Mask the MMC counter interrupts
    ETH->MMCRIMR = ETH_MMCRIMR_RGUFM | ETH_MMCRIMR_RFAEM | ETH_MMCRIMR_RFCEM;
    ETH->MMCTIMR = ETH_MMCTIMR_TGFM | ETH_MMCTIMR_TGFMSCM | ETH_MMCTIMR_TGFSCM;
    // Mask the PMT (wake-up) and timestamp trigger interrupts
    ETH->MACIMR = ETH_MACIMR_PMTIM | ETH_MACIMR_TSTIM;

    // ---- PHY Interrupts ----
    // Enable interrupts and interrupt output
    success = success && WritePHYRegister( _PHY_MICR, _PHY_MICR_INTEN | _PHY_MICR_INT_OE );

    // Enable specific interrupt events:
    //  - Change of link status
    //  - Change of speed status
    //  - Change of duplex status
    //  - Auto-negotiation complete
    uint32_t misr = _PHY_MISR_LINK_INT_EN | _PHY_MISR_SPD_INT_EN |
                    _PHY_MISR_DUP_INT_EN | _PHY_MISR_ANC_INT_EN;
    success = success && WritePHYRegister( _PHY_MISR, misr );

    return success;
}

bool STM32F4xxEthernetDriver::InitPHYLED()
{
    uint16_t phycr = 0;
    bool success = ReadPHYRegister( _PHY_PHYCR, phycr );

    // ---- PHY LED config ----
    // Set the LED Config to Mode 2:
    //   - OFF = No Link
    //   - ON = Link Up
    //   - BLINK = Tx/Rx Activity
    // Leave other PHYCR fields at present values
    phycr = (phycr & ~_PHY_PHYCR_LEDCNFG) | _PHY_PHYCR_LEDCNFG_MODE2;
    success = success && WritePHYRegister( _PHY_PHYCR, phycr );

    return success;
}


void STM32F4xxEthernetDriver::InitTxDescriptors()
{
    for (uint_fast8_t i = 0; i < _TxDescriptorCount; i++ )
    {
        SetTxDescriptorControlBits(_txDescriptors[i]);

        // Set buffer addresses
        _txDescriptors[i].pBuffer1 = &_txBuffers[i][0];
        // Set next descriptor addresses
        _txDescriptors[i].pNextDescriptor = (i < _TxDescriptorCount-1) ? &_txDescriptors[i+1] : &_txDescriptors[0];
    }
    // Set the Transmit Descriptor List Address Register
    ETH->DMATDLAR = (uint32_t) &_txDescriptors[0];
    _pnextTxDescriptor = &_txDescriptors[0];
}

void STM32F4xxEthernetDriver::InitRxDescriptors()
{
    for (uint_fast8_t i = 0; i < _RxDescriptorCount; i++ )
    {
        // Set Status & Control register:
        //  - OWN = 1 (Owned by DMA not CPU - this is set to 0 by DMA once there's a frame for the DMA to shift)
        _rxDescriptors[i].StatusAndControl = _DMADESC_RDES0_OWN;

        // Set Control & Buffer size register:
        //   - DIC = 0 (don't disable the interru[t])
        //   - RCH = 1 (chain mode)
        //   - RBS = <buffer size>
        _rxDescriptors[i].ControlAndBufferSize = _DMADESC_RDES1_RCH | SHIFT_AND_MASK(_BufferSize, _DMADESC_RDES1_RBS);

        // Set buffer addresses
        _rxDescriptors[i].pBuffer1 = &_rxBuffers[i][0];
        // Set next descriptor addresses
        _rxDescriptors[i].pNextDescriptor = (i < _RxDescriptorCount-1) ? &_rxDescriptors[i+1] : &_rxDescriptors[0];
    }
    // Set the Receive Descriptor List Address Register
    ETH->DMARDLAR = (uint32_t) &_rxDescriptors[0];
    _pcurrentRxDescriptor = &_rxDescriptors[0];
}


void STM32F4xxEthernetDriver::SetTxDescriptorControlBits( DMADescriptor& descriptor )
{

    // Set Status & Control register:
    //  - OWN = 0 (Owned by CPU not DMA - this is set to 1 by us once there's a frame for the DMA to shift)
    //  - CIC = 3 (IP Header checksum & payload checksum calculation and insertion are enabled, including pseudo-header)
    //  - TER = 0 (not end of ring - irrelevant as in chained mode)
    //  - TCH = 1 (chain mode - second address points to next descriptor)
    // ALL of the Control bits in StatusAndControl are reset by DMA when it updates the descriptor,
    // so we have to reset them every time we want to use the descriptor
    descriptor.StatusAndControl = _DMADESC_TDES0_CIC_FULL | _DMADESC_TDES0_TCH;
}

void STM32F4xxEthernetDriver::HandleAutoNegotiationComplete()
{
    // Read the PHY STS register to determine the negotiated
    // speed and duplex and update the interface config
    uint16_t physts;
    if (!ReadPHYRegister(_PHY_STS, physts))
    {
        _state = DriverState::Error;
    }
    bool isSpeed10M = ((physts & _PHY_STS_SPEED_STATUS) == _PHY_STS_SPEED_STATUS_10M);
    bool isFullDuplex = ((physts & _PHY_STS_DUPLEX_STATUS) == _PHY_STS_DUPLEX_STATUS_FULL);

    _interfaceConfig = (EthernetInterfaceConfig) ( ( _interfaceConfig & ~(EthernetInterfaceConfig::Speed | EthernetInterfaceConfig::Mode ) ) |
                           ( isSpeed10M ? EthernetInterfaceConfig::Speed10M : EthernetInterfaceConfig::Speed100M ) |
                           ( isFullDuplex ? EthernetInterfaceConfig::ModeFullDuplex : EthernetInterfaceConfig::ModeHalfDuplex ) );

    // Now start the ethernet!
    if (_state != DriverState::Error)
    {
        StartEthernet();
    }

    // Update link-partner autonegotiation status register
    ReadPHYRegister( _PHY_ANLPAR, _anlpar );

}

bool STM32F4xxEthernetDriver::StartEthernet()
{
    bool success = true;

    // Flush transmit FIFO
    EnforceWriteDelay( _dmaomrLastWrite );
    ETH->DMAOMR |= ETH_DMAOMR_FTF;
    _dmaomrLastWrite = uPDriver::Instance().GetTickCount();

    // Enable MAC transmission and reception
    //  - CSTF = 0 (Don't strip the CRC from Ether type frames)
    //  - WD = 0 (Enable watchdog - limits frame size to 2048 bytes)
    //  - JD = 0 (Enable jabber timer - limits frame size to 2048 bytes)
    //  - IFG = 0 (96 bit times)
    //  - CSD = 0 (Enable carrier sense)
    //  - FES = 0/1 (Set to speed specified in config, 0 = 10M, 1 = 100M)
    //  - ROD = 0 (Enable receive own - handle all packets from the PHY)
    //  - LM = 0 (Disable loopback mode)
    //  - DM = 0/1 (Set to duplex specified in config, 0 = half, 1 = full)
    //  - IPCO = 1 (Offload IPv4 checksum calculation to hardware)
    //  - RD = 1 (Only one attempt per transmission - no retries)
    //  - APCS = 0 (No automatic pad/CRC stripping)
    //  - BL = 0 (Keep on increasing the backoff limit up to 10 retransmission attempts - irrelevant because RD = 0)
    //  - DC = 0 (No deferral check)
    //  - TE = 1, RE =1 (Enable transmission and reception)
    //
    uint32_t maccrMask = ETH_MACCR_CSTF | ETH_MACCR_WD | ETH_MACCR_JD | ETH_MACCR_IFG |
                         ETH_MACCR_CSD | ETH_MACCR_FES | ETH_MACCR_ROD | ETH_MACCR_LM |
                         ETH_MACCR_DM |ETH_MACCR_IPCO | ETH_MACCR_RD | ETH_MACCR_APCS |
                         ETH_MACCR_BL | ETH_MACCR_DC | ETH_MACCR_TE | ETH_MACCR_RE;
    EnforceWriteDelay( _maccrLastWrite );
    ETH->MACCR = ( ETH->MACCR & ~maccrMask  ) |
                 ETH_MACCR_IPCO | ETH_MACCR_RD | ETH_MACCR_BL_10 |
                 ETH_MACCR_TE | ETH_MACCR_RE |
                 ((( _interfaceConfig & EthernetInterfaceConfig::Speed ) == EthernetInterfaceConfig::Speed100M ) ? ETH_MACCR_FES : 0 ) |
                 ((( _interfaceConfig & EthernetInterfaceConfig::Mode ) == EthernetInterfaceConfig::ModeFullDuplex ) ? ETH_MACCR_DM : 0 );
    _maccrLastWrite = uPDriver::Instance().GetTickCount();

    // Wait for transmit FIFO flush to complete
    success = WaitForStatus( ETH->DMAOMR, 0, ETH_DMAOMR_FTF);
    if ( success )
    {
        // Start the DMA for transmission and reception
        EnforceWriteDelay( _dmaomrLastWrite );
        ETH->DMAOMR |= ETH_DMAOMR_ST | ETH_DMAOMR_SR;
        _dmaomrLastWrite = uPDriver::Instance().GetTickCount();
        _state = DriverState::Running;
    }
    else
    {
        _state = DriverState::Error;
    }

    return success;
}

bool STM32F4xxEthernetDriver::StopEthernet()
{
    // Stop DMA Rx and Tx (clear ST and SR) and flush transmist FiFo (set FTF)
    EnforceWriteDelay(_dmaomrLastWrite);
    ETH->DMAOMR = ( ETH->DMAOMR & ~( ETH_DMAOMR_ST | ETH_DMAOMR_SR )  | ETH_DMAOMR_FTF );
    _dmaomrLastWrite = uPDriver::Instance().GetTickCount();

    // Stop the MAC receive and transmit (clear RE and TE)
    EnforceWriteDelay( _maccrLastWrite );
    ETH->MACCR &= ~ ( ETH_MACCR_RE | ETH_MACCR_TE );
    _maccrLastWrite = uPDriver::Instance().GetTickCount();

    // If auto-negotiation is enabled, clear the speed and mode setting
    // - they will need to be negotiated again if the link comes back up.
    if ( (_interfaceConfig & EthernetInterfaceConfig::AutoNegotiation) == EthernetInterfaceConfig::AutoNegotiationOn )
    {
        _interfaceConfig = (EthernetInterfaceConfig) (_interfaceConfig & ~( EthernetInterfaceConfig::Speed | EthernetInterfaceConfig::Mode ));
    }

    _state = DriverState::Stopped;
    return true;
}

void STM32F4xxEthernetDriver::HandlePhyInterrupt( uint32_t channel )
{
    if ( channel != _PHYInterruptChannel )
    {
        return;
    }

    uint16_t misr = 0;
    if ( ReadPHYRegister(_PHY_MISR, misr) )
    {
        if ( (misr & _PHY_MISR_LINK_INT) != 0)
        {
            // Link status changed
            // Read PHY_BMSR to determine status
            // PHY_BMSR also contains the link status but the latching behaviour is a little
            // odd - it latches low until AFTER a Link-Up event AND a read of BMSR, which means
            // the first time you read it after Link-Up it will still say link-down, so you have to read twice
            // to be sure. Instead use PHY_STS which doesn't latch.
            uint16_t sts = 0;
            if ( ReadPHYRegister(_PHY_STS, sts) )
            {
                bool linkIsUp = ( ( sts & _PHY_STS_LINK_STATUS ) != 0 );
                if (linkIsUp && !_linkIsUp)
                {
                    _linkIsUp = true;
                    LinkUps++;
                    // Reset external comms related counters on link-up
                    ReceivedAndQueued = 0;
                    FramesWithErrors = 0;
                    Transmitted = 0;
                    TransmitErrors = 0;
                    BusErrors = 0;
                    RxOverruns = 0;
                    RemoteFaults = 0;
                }
                else if (!linkIsUp && _linkIsUp)
                {
                    _linkIsUp = false;
                }
                // else no change
            }
            else
            {
                // Read failed, set state to error
                _state = DriverState::Error;
            }
        }
        if ( (misr & _PHY_MISR_ANC_INT) != 0)
        {
            // Auto-Negotiation complete
            _autoNegotiationComplete = true;
        }
    }
    else
    {
        // Read failed, set state to error
        _state = DriverState::Error;
    }

}

void STM32F4xxEthernetDriver::HandleEthInterrupt()
{
    if ( (ETH->DMASR & ETH_DMASR_RS) != 0)
    {
        // Write 1 to RS to clear - writing 0 elsewhere has no effect
        ETH->DMASR = ETH_DMASR_RS;
        ReceivedAndQueued++;
        ISettable::SafeSet(_prxEvent);
    }
    if ( (ETH->DMASR & ETH_DMASR_TS) != 0)
    {
        // Write 1 to TS to clear - writing 0 elsewhere has no effect
        ETH->DMASR = ETH_DMASR_TS;
        Transmitted++;
        ISettable::SafeSet(_ptxEvent);
    }
    // Clear the normal interrupt summary bit too - otherwise the interrupt keeps coming back!
    ETH->DMASR = ETH_DMASR_NIS;
}

bool STM32F4xxEthernetDriver::ReadPHYRegister( uint16_t registerAddress, uint16_t& value )
{
    // Wait for MII not busy
    if (!WaitForStatus( ETH->MACMIIAR, 0, ETH_MACMIIAR_MB ) )
    {
        // Device busy!
        PHYCommsErrors++;
        return false;
    }

    // Set the MII Address Register
    //   - Keep existing clock setting
    //   - Set PHY address
    //   - Set register address
    //   - Set the busy bit (MB) but leave write bit (MW) = 0
    ETH->MACMIIAR = (ETH->MACMIIAR & ETH_MACMIIAR_CR) |
                    SHIFT_AND_MASK( _PHYAddress, ETH_MACMIIAR_PA) |
                    SHIFT_AND_MASK( registerAddress, ETH_MACMIIAR_MR ) |
                    ETH_MACMIIAR_MB;

    // Wait for MII not busy
    bool success = WaitForStatus( ETH->MACMIIAR, 0, ETH_MACMIIAR_MB );

    if ( success )
    {
        // Success - get the read result
        value = (uint16_t) ETH->MACMIIDR;
    }
    else
    {
        PHYCommsErrors++;
    }

    return success;
}

bool STM32F4xxEthernetDriver::WritePHYRegister( uint16_t registerAddress, uint16_t value )
{

    // Wait for MII not busy
    if (!WaitForStatus( ETH->MACMIIAR, 0, ETH_MACMIIAR_MB ) )
    {
        // Device busy!
        return false;
    }

    // Write to the MII Data Register
    ETH->MACMIIDR = (uint32_t) value;

    // Set the MII Address Register
    //   - Keep existing clock setting
    //   - Set PHY address
    //   - Set register address
    //   - Set write bit and busy bit
    ETH->MACMIIAR = (ETH->MACMIIAR & ETH_MACMIIAR_CR) |
                    SHIFT_AND_MASK( _PHYAddress, ETH_MACMIIAR_PA) |
                    SHIFT_AND_MASK( registerAddress, ETH_MACMIIAR_MR ) |
                    ETH_MACMIIAR_MW | ETH_MACMIIAR_MB;

    // Wait for MII not busy
    bool success = WaitForStatus( ETH->MACMIIAR, 0, ETH_MACMIIAR_MB );

    if (!success)
    {
        PHYCommsErrors++;
    }

    return success;
}

void STM32F4xxEthernetDriver::EnforceWriteDelay( uint16_t& lastWrite )
{
    if (lastWrite != 0)
    {
        uint16_t timeSinceWrite = ( uPDriver::Instance().GetTickCount() - lastWrite );
        if (timeSinceWrite < _DMAWriteInterval)
        {
            STM32F4xxuPDriver::Instance().Delay( _DMAWriteInterval - timeSinceWrite);
        }
    }
}

/// Wait for a particular bit or mask to be set/clear in a
/// register.
bool STM32F4xxEthernetDriver::WaitForStatus(volatile uint32_t& statusReg, uint32_t status, uint32_t mask /*=0*/)
{
    uint32_t timeout = 10000;

    mask = (mask == 0) ? status : mask;

    // Wait for it to have the correct value
    while ((statusReg & mask) != status && --timeout != 0)
    {
    }
    // We could Assert on this - but instead we may try to recover...
    return (timeout != 0);
}


void STM32F4xxEthernetDriver::UpdateErrorCounters()
{
    // Read the PHY_BMSR to check for remote faults
    // For now we just count them and let the hardware deal
    // with any fault
    // Note - the PHY SMI operates at 2.5 MHz, and a read operation requires
    // takes 64 clock cycles = 25.6 us
    uint16_t bmsr = 0;
    if (ReadPHYRegister(_PHY_BMSR, bmsr))
    {
        // Reading the BMSR clears the remote fault flag
        if ( (bmsr & _PHY_BMSR_REMOTE_FAULT) == _PHY_BMSR_REMOTE_FAULT )
        {
            RemoteFaults++;
        }
    }
    // Increment the RxOverrun counter
    // Reading DMAMFBOCR clears it, so no double counting here
    RxOverruns += (( ETH->DMAMFBOCR & ETH_DMAMFBOCR_MFC ) >> ETH_DMAMFBOCR_MFC_Pos);

    // Update Fault Detection:
    {
        bool changed = false;
        _deviceErrorCount.DetectChange( changed, PHYCommsErrors );
        if ( changed )
        {
            _deviceFault.Increment();
        }
        else
        {
            _deviceFault.Decrement();
        }
    }
    {
        bool changed = false;
        _commsErrorCount.DetectChange( changed, BusErrors, TransmitErrors, FramesWithErrors, RemoteFaults );
        if ( changed )
        {
            _commsFault.Increment();
        }
        else
        {
            _commsFault.Decrement();
        }
    }
}
