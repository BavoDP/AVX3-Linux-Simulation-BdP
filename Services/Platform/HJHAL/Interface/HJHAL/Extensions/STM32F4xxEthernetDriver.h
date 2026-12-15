/// STM32F4xxx Ethernet driver
///
/// Limitations:
///   - This driver is intended for single threaded use only
///   - The driver only supports ONE PHY (the STM32F469 Ethernet device can handle 32 PHYs).
///   - This driver assumes the PHY is a TI DP83848I, which is what is used on the
///     EIU. If a different PHY is used, the extended PHY regsiter definitions may
///     not be correct.
///   - ASSUME that the PHY reset value for autonegotiation enable is 1 (= on). This
///     is the case for the EIU where the PHY is strapped in such a way that it defaults
///     to autonegtiation on.
///   - ASSUME that the PHY has its own 25 Mhz clock source - this is the case on the
///     EIU where the Eth has an external crystal oscillator.
///   - Doesn't support transmission of frames greater than 1525 bytes. This is the
///     maximum size of a 'regular' (non-Jumbo) ethernet frame, so should be OK for
///     our application. It's a reasonably trivial modification to remove this limitation,
//      but more buffers would likely be needed.


#include <stdint.h>

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/Utilities/ChangeDetection.h"

#include "HJHAL/EthernetDriver.h"
#include "HJHAL/ExternalInterruptDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"

namespace HamJet {
namespace Drivers {

/// DMADescriptor
/// The descriptors are read and written by DMA, so the layout has to align with
/// the layout specified in the F469 reference manual. Since we use the hardware
/// CRC offset, have to use the extended descriptor format.
///
struct DMADescriptor
{
    // Note that ControlAndBufferSize is only written by the application (not
    // the DMA) but still needs to be marked as volatile so that the compiler
    // won't re-order writes to it with respect to StatusAndControl. To avoid any
    // weird issues mark ALL fields as volatile.
    volatile uint32_t StatusAndControl;
    volatile uint32_t ControlAndBufferSize;
    uint8_t* volatile pBuffer1;
    // Note that this field *can* also be used to store a pointer to a second
    // buffer (in which case the descriptors have to be contiguous in memory),
    // but since one descriptor can only contain one frame, that is only useful
    // if the buffer size is smaller than the frame size, which I think is
    // useful if handling "Jumbo" frames or if there aren't large blocks of
    // contiguous memory available. Instead we operate in chain mode, where this
    // field points to the next descriptor
    DMADescriptor* volatile pNextDescriptor;
    // Only relevant for receive descriptors, for transmit descriptors
    // this is reserved
    volatile uint32_t ExtendedStatus;
    volatile uint32_t Reserved;
    volatile uint32_t TimeStampHigh;
    volatile uint32_t TimeStampLow;
};

/// This is a highlander to provide easy access via ISR, and and to enforce the
/// creation of only ONE instance (since the F4xx only has ONE ethernet device)
class STM32F4xxEthernetDriver : public EthernetDriver, private HamJet::RTE::Patterns::Highlander<STM32F4xxEthernetDriver>
{
public:

    /// Constructor
    ///
    STM32F4xxEthernetDriver( HardwareConfig config, uint16_t phyAddress,
                             ExternalInterruptDriver& phyInterruptPort, uint32_t phyInterruptChannel,
                             HamJet::RTE::Blocking::ISettable* prxEvent,
                             HamJet::RTE::Blocking::ISettable* ptxEvent );

    /// @see EthernetDriver::Init
    ///
    ErrorNo Init( EthernetInterfaceConfig interfaceConfig, uint16_t macAddressHigh, uint32_t macAddressLow ) override;

    /// @see EthernetDriver::Tick
    ///
    void Tick() override;

    /// @see EthernetDriver::MaxTxFrameSize
    ///
    uint32_t MaxTxFrameSize() { return _EthernetMaxPacketSize; }

    /// @see EthernetDriver::NextTxBuffer
    ///
    uint8_t* NextTxBuffer( uint32_t& bufferLength ) override;

    /// @see EthernetDriver::StartTrasmit
    ///
    ErrorNo StartTransmit( uint32_t frameLength ) override;

    /// @see EthernetDriver::RxFrameLength
    ///
    uint32_t RxFrameLength() override;

    /// @see EthernetDriver::RxFrame
    ///
    uint8_t* RxFrame( uint32_t offset, uint32_t& bufferLength ) override;

    /// @see EthernetDriver::RxFrameFetched
    ///
    void RxFrameFetched() override;

    /// @see EthernetDriver::DumpCounters
    ///
    void DumpCounters() override;


    /// ---- EthernetDriverDiagnostics implementation ----

    /// @see EthernetDriverDiagnostics::Status()
    ///
    ErrorNo Status() const override;

    /// @see HasCommunicationsFault::HasDeviceFault
    ///
    virtual bool HasDeviceFault() const override;

    /// @see EthernetDriverDiagnostics::HasCommunicationsFault
    ///
    virtual bool HasCommunicationsFault() const override;

    /// @see EthernetDriverDiagnostics::InterfaceConfig
    ///
    virtual EthernetInterfaceConfig InterfaceConfig() const override { return _interfaceConfig; }

    /// @see EthernetDriverDiagnostics::AutoNegotiationAdvertismentRegister
    ///
    uint16_t AutoNegotiationAdvertismentRegister() const override;

    /// @see EthernetDriverDiagnostics::AutoNegotiationLinkPartnerAbilityRegister
    ///
    uint16_t AutoNegotiationLinkPartnerAbilityRegister() const override;

    /// @see EthernetDriverDiagnostics::LinkIsUp
    ///
    bool LinkIsUp() const override { return (_linkIsUp && (_state == DriverState::Running)); }

    /// @see EthernetDriverDiagnostics::MMCTransmittedGoodFrames
    ///
    uint32_t MMCTransmittedGoodFrames() const override;

    /// @see EthernetDriverDiagnostics::MMCReceivedGoodFrames
    ///
    uint32_t MMCReceivedGoodFrames() const override;

    /// @see EthernetDriverDiagnostics::MMCReceivedCRCErrorFrames
    ///
    uint32_t MMCReceivedCRCErrorFrames() const override;

    /// @see EthernetDriverDiagnostics::MMCReceivedAlignmentErrorFrames
    ///
    uint32_t MMCReceivedAlignmentErrorFrames() const override;

    /// @see EthernetDriverDiagnostics::MACAddressHigh
    ///
    uint16_t MACAddressHigh() const override { return _macAddressHigh; }

    /// @see EthernetDriverDiagnostics::MACAddressLow
    ///
    uint32_t MACAddressLow() const override { return _macAddressLow; }

    /// Static ETH interrupt
    /// Doing it this way means we don't need to expose the Highlander
    /// interface to this class, which would break the HAL abstraction
    ///
    static void EthInterrupt();

private:
    enum class DriverState
    {
        NotInitialised,
        AwaitingAutoNegotiation,
        Running,
        Stopped,
        Error
    };


    // ---- Common PHY Registers ----

    // The common register definitions and memory addresses
    // for PHY devices is specified in IEEE 802.3-2008 Section 22.2.4
    // \\hamtech\Datasheets, Downloads & Updates\Protocols\IEEE\8023-2018.pdf

    static constexpr uint32_t _PHY_BMCR = 0x00;
    static constexpr uint32_t _PHY_BMSR = 0x01;
    static constexpr uint32_t _PHY_ANAR = 0x04;
    static constexpr uint32_t _PHY_ANLPAR = 0x05;

    static constexpr uint32_t _PHY_BMCR_RESET = 0x8000;

    static constexpr uint32_t _PHY_BMCR_SPEED_SELECT = 0x2000;
    static constexpr uint32_t _PHY_BMCR_SPEED_SELECT_100M = 0x2000;
    static constexpr uint32_t _PHY_BMCR_SPEED_SELECT_10M = 0x0000;

    static constexpr uint32_t _PHY_BMCR_DUPLEX_MODE = 0x0100;
    static constexpr uint32_t _PHY_BMCR_DUPLEX_MODE_FULL = 0x0100;
    static constexpr uint32_t _PHY_BMCR_DUPLEX_MODE_HALF = 0x0000;

    static constexpr uint32_t _PHY_BMSR_LINK_STATUS = 0x0004;
    static constexpr uint32_t _PHY_BMSR_REMOTE_FAULT = 0x0010;

    // ---- Extended PHY Registers ----

    // PENDING - these regsiters are NOT specified in the 802.3 standard - they are
    // vendor dependent. These definitions are correct for the TI DP83848I used on the EIU.
    // If we ever need to support a different PHY the PHY communication could be moved
    // to a separate drive with abstract interface
    static constexpr uint32_t _PHY_STS = 0x10;
    static constexpr uint32_t _PHY_MICR = 0x11;
    static constexpr uint32_t _PHY_MISR = 0x12;
    static constexpr uint32_t _PHY_PHYCR = 0x19;

    static constexpr uint32_t _PHY_STS_LINK_STATUS = 0x0001;
    static constexpr uint32_t _PHY_STS_SPEED_STATUS = 0x0002;
    static constexpr uint32_t _PHY_STS_SPEED_STATUS_10M = 0x0002;
    static constexpr uint32_t _PHY_STS_SPEED_STATUS_100M = 0x0000;
    static constexpr uint32_t _PHY_STS_DUPLEX_STATUS = 0x0004;
    static constexpr uint32_t _PHY_STS_DUPLEX_STATUS_FULL = 0x0004;
    static constexpr uint32_t _PHY_STS_DUPLEX_STATUS_HALF = 0x0000;

    static constexpr uint32_t _PHY_MICR_INTEN = 0x0002;
    static constexpr uint32_t _PHY_MICR_INT_OE = 0x0001;

    static constexpr uint32_t _PHY_MISR_LINK_INT = 0x2000;
    static constexpr uint32_t _PHY_MISR_SPD_INT = 0x1000;
    static constexpr uint32_t _PHY_MISR_DUP_INT = 0x0800;
    static constexpr uint32_t _PHY_MISR_ANC_INT = 0x0400;

    static constexpr uint32_t _PHY_MISR_LINK_INT_EN = 0x0020;
    static constexpr uint32_t _PHY_MISR_SPD_INT_EN = 0x0010;
    static constexpr uint32_t _PHY_MISR_DUP_INT_EN = 0x0008;
    static constexpr uint32_t _PHY_MISR_ANC_INT_EN = 0x0004;

    static constexpr uint32_t _PHY_PHYCR_LEDCNFG = 0x0060;
    static constexpr uint32_t _PHY_PHYCR_LEDCNFG_MODE2 = 0x0000;

    // ---- DMA Descriptor registers ---

    static constexpr uint32_t _DMADESC_TDES0_OWN = 0x80000000;
    static constexpr uint32_t _DMADESC_TDES0_IC = 0x40000000;
    static constexpr uint32_t _DMADESC_TDES0_LS = 0x20000000;
    static constexpr uint32_t _DMADESC_TDES0_FS = 0x10000000;
    static constexpr uint32_t _DMADESC_TDES0_CIC_FULL = 0x00C00000;
    static constexpr uint32_t _DMADESC_TDES0_TCH = 0x00100000;

    static constexpr uint32_t _DMADESC_TDES1_TBS1 = 0x00001FFF;

    static constexpr uint32_t _DMADESC_RDES0_OWN = 0x80000000;
    static constexpr uint32_t _DMADESC_RDES0_ES = 0x00008000;
    static constexpr uint32_t _DMADESC_RDES0_FS = 0x00000200;
    static constexpr uint32_t _DMADESC_RDES0_LS = 0x00000200;
    static constexpr uint32_t _DMADESC_RDES0_FL = 0x3FFF0000;

    static constexpr uint32_t _DMADESC_RDES1_DIC = 0x80000000;
    static constexpr uint32_t _DMADESC_RDES1_RCH = 0x00004000;
    static constexpr uint32_t _DMADESC_RDES1_RBS = 0x00001FFF;


    // ---- Driver configuration ---

    // These values were originally inspired by the ST reference driver. The RxDescriptor count was bumped up significantly
    // to support 13+ simultaneous Modbus connections http://hamctl-reviewboard/reviews/r/7095/ Though in future we may
    // want to reduce the size of each buffer and increse these counts http://hamctl/trac/ticket/9522
    static constexpr uint32_t _TxDescriptorCount = 4;
    static constexpr uint32_t _RxDescriptorCount = 20;

    static constexpr uint32_t _EthernetMinPayloadSize = 46;
    static constexpr uint32_t _EthernetMaxPayloadSize = 1500;
    static constexpr uint32_t _EthernetHeaderSize = 15;
    static constexpr uint32_t _EthernetCRCSize = 4;
    // Extra bytes in some cases ???
    static constexpr uint32_t _EthernetExtraSize = 2;
    // We don't support this, but someone might send us one
    static constexpr uint32_t _EthernetVLANTagSize = 4;
    // For normal (non-Jumbo frames)
    static constexpr uint32_t _EthernetMaxPacketSize = _EthernetMaxPayloadSize + _EthernetHeaderSize +
                                                _EthernetCRCSize + _EthernetExtraSize + _EthernetVLANTagSize;

    static constexpr uint32_t _BufferSize = _EthernetMaxPacketSize;

    // Delay in us. The ST reference driver waits 255 ms, but the DP838848 datasheet
    // specifies 3 us so 5 us should be plenty!
    static constexpr uint32_t _PHYResetDelay = 5;


    static_assert(uPDriver::TickFrequency == 1'000'000, "DMA minimum write intervals assume a microsecond tick");
    // PENDING - Need to assert on TX_CLK speed too
    static constexpr uint32_t _DMAWriteInterval = 400;

    static constexpr uint32_t _InterruptPrePriority = 0;
    static constexpr uint32_t _InterruptSubPriority = 0;

    // ---- Initialisation methods ---
    bool InitMACDMA( uint16_t macAddressHigh, uint32_t macAddressLow );
    bool InitInterrupts();
    bool InitPHYLED();
    void InitTxDescriptors();
    void InitRxDescriptors();
    void SetTxDescriptorControlBits(DMADescriptor& descriptor);
    void HandleAutoNegotiationComplete();


    // ---- Control methods ---
    bool StartEthernet();
    bool StopEthernet();


    /// ---- Interrupt handlers ----

    /// Handle interrupts from the PHY device
    ///
    void HandlePhyInterrupt( uint32_t channel );

    /// Handle interrupts from the MAC / DMA device
    ///
    void HandleEthInterrupt();


    // ---- Helper methods ---
    bool ReadPHYRegister( uint16_t registerAddress, uint16_t& value );
    bool WritePHYRegister( uint16_t registerAddress, uint16_t value );
    void EnforceWriteDelay( uint16_t& lastWrite );
    static bool WaitForStatus(volatile uint32_t& statusReg, uint32_t status, uint32_t mask = 0);
    void UpdateErrorCounters();

    // Instance constants
    const HardwareConfig _Config;
    const uint32_t _PHYAddress;
    const HamJet::RTE::Patterns::Functor<STM32F4xxEthernetDriver, void, uint32_t> _PHYInterruptCallback;
    const uint32_t _PHYInterruptChannel;
    HamJet::RTE::Blocking::ISettable* const _prxEvent;
    HamJet::RTE::Blocking::ISettable* const _ptxEvent;

    /// DMA Descriptors
    //
    // NOTE that the F469 reference manually is
    // typically confusing here - it says you CAN have the buffers start at any
    // address, but the Rx DMA will still start and stop the write at a aligned
    // addresses, writing dummy data before/after the buffer... so you need to
    // add some padding so that the DMA won't trash other memory... so why the
    // hell not just align the buffers.
    //
    // ALSO NOTE - Since these descriptors are stored in "normal" (and not "device"
    // or "strongley-ordered") memory sections in theory the processor could
    // re-order memory transactions for efficient and speculative reads. Since
    // the descriptors are used as control registers for the DMA, this could
    // lead to unexpected behaviour (for example, by setting the OWN bit before
    // we're done setting up the descriptor). However, according to
    // https://developer.arm.com/docs/103490176/10/does-the-cortex-m3-or-cortex-m4-processor-need-memory-barrier-instructions
    // ' and other websites, the Cortex-M4 does NOT re-order memory access (but
    // the M6 and M7 DO). The solution would be to add memory barriers, but I
    // don't think that is necessary.
    // See also:
    //   - http://infocenter.arm.com/help/index.jsp?topic=/com.arm.doc.dai0321a/BIHJIIIC.html
    //   - http://infocenter.arm.com/help/index.jsp?topic=/com.arm.doc.dui0646a/CHDHHFCC.html
    //   - https://community.st.com/s/question/0D50X0000C4Nk4GSQS/bug-missing-compiler-and-cpu-memory-barriers
    //   - https://static.docs.arm.com/dai0321/a/DAI0321A_programming_guide_memory_barriers_for_m_profile.pdf (section 3.5)
    //
    // PENDING - these need to be word aligned for the DMA to work
    // The ST drivers ensure this using __ALIGN_BEGIN macros - is that
    // necessary here or can we just rely on them being aligned by the order
    // that we lay out class members? The static assert should help
    //
    static_assert( ((sizeof(_Config) + sizeof(_PHYAddress) + sizeof(_PHYInterruptCallback) +
                     sizeof(_PHYInterruptChannel)) % 4 == 0 ), "DMA Descriptors are not correctly aligned!");
    DMADescriptor _txDescriptors[_TxDescriptorCount];
    DMADescriptor _rxDescriptors[_RxDescriptorCount];

    // PENDING - these also need to be word aligned for the DMA to work
    // NOTE - about 12 kB here!!
    static_assert( ((sizeof(_rxDescriptors) + sizeof(_txDescriptors)) % 4 == 0 ), "Rx/Tx buffers are not correctly aligned!");
    uint8_t _rxBuffers[_RxDescriptorCount][_BufferSize];
    uint8_t _txBuffers[_TxDescriptorCount][_BufferSize];

    // Initialisation data
    EthernetInterfaceConfig _interfaceConfig;
    uint16_t _macAddressHigh;
    uint32_t _macAddressLow;

    // Driver state
    DMADescriptor* _pnextTxDescriptor;
    DMADescriptor* _pcurrentRxDescriptor;
    uint32_t _currentFrameLength;
    uint32_t _currentFrameSegmentCount;
    DriverState _state;
    // Link is up flag. This gets set by PHY interrups
    // and checked in Tick
    bool _linkIsUp;
    // Auto-negotiation complete flag. This gets set by the PHY
    // interrupt and cleared after being checked by Tick
    bool _autoNegotiationComplete;
    // Autonegotiation statuses - for diagnostics
    uint16_t _anar;
    uint16_t _anlpar;
    // Fault Detection: The Error Counters only ever increment during a fault condition.
    // If the fault has healed then we expect the counts to stay the same, and not decrement.
    // So to detect the fault condition, use change detectors. Leaky buckets are also used to
    // stop intermittent but frequent faults from rapidly raising and clearing.
    // Change detection and leaky buckets are ticked every UpdateErrorCountersPeriod.
    // It takes 3 checks that increment to report a fault, and 11 checks with no change to clear it.
    // PENDING: Numbers just made up.
    static constexpr uint8_t _ErrorIncrement = 85;
    static constexpr uint8_t _ErrorDecrement = 25;
    HamJet::RTE::Utilities::SimpleLeakyBucket _deviceFault;
    HamJet::RTE::Utilities::ChangeDetector<uint32_t> _deviceErrorCount;
    HamJet::RTE::Utilities::SimpleLeakyBucket _commsFault;
    HamJet::RTE::Utilities::ChangeDetector4<uint32_t, uint32_t, uint32_t, uint32_t> _commsErrorCount;

    // Register write timers
    uint16_t _dmaomrLastWrite;
    uint16_t _dmabmrLastWrite;
    uint16_t _maccrLastWrite;

    static constexpr uint32_t _UpdateErrorCountersPeriod = 100;
    HamJet::RTE::Timing::ExpiryTimer _updateErrorCountersTimer;

};

}
}
