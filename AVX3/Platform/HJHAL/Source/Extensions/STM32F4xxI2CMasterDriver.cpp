/// STM32F4xx implementation of an I2C Master Driver.
///
/// NOTE that this Driver silently consumes EXTI 8 or 10 (depending on the specific I2C Port) in
/// order to properly achieve Multi-Master capability.
/// If this becomes a problem we should:
///  - Make 2 versions of this Driver OR make it configurable for Multi-Master
///  - Explicitly consume the EXTI by having an instance that we pass in to the constructor
///     (like we do for CS GPIO pins in SPI Drivers).
/// This is captured in a Technical Debt Ticket (#5824 - http://hamctl/trac/ticket/5824)
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxI2CMasterDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"
// Access to the Clock Driver for setting frequencies and bit-rates
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"


using HamJet::Drivers::STM32F4xxI2CMasterDriver;
using namespace HamJet::RTE::Threading;
using namespace HamJet::RTE::Diagnostics;


// Defines & Macros
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef I2C1
#undef I2C2
#undef I2C3

/// Low-level I2C helper macros
#define I2C_START( port )           (port).CR1 |= I2C_CR1_START;
#define I2C_STOP( port )            (port).CR1 |= I2C_CR1_STOP;
#define I2C_WRITE( port, byte )     (port).DR = (uint8_t)( byte );
#define I2C_READ( port )            (uint8_t)(port).DR;

#define I2C_ACK_OFF( port )         (port).CR1 &= ~I2C_CR1_ACK;
#define I2C_ACK_ON( port )          (port).CR1 |= I2C_CR1_ACK;
#define I2C_POS_OFF( port )         (port).CR1 &= ~I2C_CR1_POS;
#define I2C_POS_ON( port )          (port).CR1 |= I2C_CR1_POS;

#define I2C_PEC_ON( port )          (port).CR1 |= I2C_CR1_PEC;
#define I2C_ACK_OFF_PEC_ON( port )  (port).CR1 = ((port).CR1 & ~I2C_CR1_ACK) | I2C_CR1_PEC;

/// Reading I2C_SR2 after reading I2C_SR1 clears the ADDR flag
#define I2C_CLEAR_ADDR( port )      \
{                                   \
    (void)( (port).SR1 );           \
    (void)( (port).SR2 );           \
}


// External Functions
extern "C"
{
// 'C' ISR Vectors

void I2C1EV_ISR( void )
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxI2CMasterDriver::pI2C1->EventIsrFunc(STM32F4xxI2CMasterDriver::Port::I2C1);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(I2C1_EV_IRQHandler, I2C1EV_ISR)

void I2C1ER_ISR( void )
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxI2CMasterDriver::pI2C1->ErrorIsrFunc(STM32F4xxI2CMasterDriver::Port::I2C1);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(I2C1_ER_IRQHandler, I2C1ER_ISR)

void I2C2EV_ISR( void )
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxI2CMasterDriver::pI2C2->EventIsrFunc(STM32F4xxI2CMasterDriver::Port::I2C2);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(I2C2_EV_IRQHandler, I2C2EV_ISR)

void I2C2ER_ISR( void )
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxI2CMasterDriver::pI2C2->ErrorIsrFunc(STM32F4xxI2CMasterDriver::Port::I2C2);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(I2C2_ER_IRQHandler, I2C2ER_ISR)

void I2C3EV_ISR( void )
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxI2CMasterDriver::pI2C3->EventIsrFunc(STM32F4xxI2CMasterDriver::Port::I2C3);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(I2C3_EV_IRQHandler, I2C3EV_ISR)

void I2C3ER_ISR( void )
{
    // This is needed to support Nested Interrupts
    HamJet::RTE::OSAL::EnterISR();
    STM32F4xxI2CMasterDriver::pI2C3->ErrorIsrFunc(STM32F4xxI2CMasterDriver::Port::I2C3);
    HamJet::RTE::OSAL::ExitISR();
}
// Match this function to the weak symbol in the *.vec included by 'STM32_Startup.s'
CREATE_ALIAS(I2C3_ER_IRQHandler, I2C3ER_ISR)

}
// extern "C"


// Class Implementation

STM32F4xxI2CMasterDriver* STM32F4xxI2CMasterDriver::pI2C1;
STM32F4xxI2CMasterDriver* STM32F4xxI2CMasterDriver::pI2C2;
STM32F4xxI2CMasterDriver* STM32F4xxI2CMasterDriver::pI2C3;


/// STM32F4xxI2CMasterDriver Constructor
///
STM32F4xxI2CMasterDriver::STM32F4xxI2CMasterDriver( enum Port port,
                                                    uint32_t bitRate /*=I2CMasterDriver::BitRate::DefaultBitRate*/,
                                                    I2CMasterDriver::Config config /*=I2CMasterDriver::Config::DefaultConfig*/,
                                                    bool multiMasterEnabled ) :
    _i2cBase( *(struct I2CRegisters*)port ),
    _port( port ), _bitRate( bitRate ), _config( config ), _sclEXTIMask( 0 ),
    _i2cBusMutex(),
    _errorCount( 0 ), _frame(), _dataIndex( 0 ),
    _mode( Mode::Write ),
    _asyncInProgress( false ),
    _asyncStartTickCount( 0 ),
    _MultiMasterEnabled( multiMasterEnabled ),
    _preadCallback( nullptr ),
    _pwriteCallback( nullptr )
{
    // STM32F4 can only go up to 'Fast Mode'
    _DEBUG_ASSERT_( bitRate <= BitRate::FastMode );

    uint32_t apb1Mask = 0;
    IRQn_Type evIRQn = NonMaskableInt_IRQn;
    IRQn_Type erIRQn = NonMaskableInt_IRQn;

    switch (port)
    {
    case Port::I2C1:
        // Configure EXTI on SCL on PB8
        // Actual configuration is done by the External Interrupt Driver to make sure
        // interrupt channels are not being shared
        // PENDING:(WLF:) I2C1 can also be mapped to PB6/7 - currently not handled
        if ( _MultiMasterEnabled )
        {
            _sclEXTIMask = ( 1 << 8 );
        }
        // Setup I2C1-specific values
        evIRQn = I2C1_EV_IRQn;
        erIRQn = I2C1_ER_IRQn;
        apb1Mask = RCC_APB1ENR_I2C1EN;
        pI2C1 = this;
        break;
    case Port::I2C2:
        // Configure EXTI on SCL on PB10
        // Actual configuration is done by the External Interrupt Driver to make sure
        // interrupt channels are not being shared
        // PENDING:(WLF:) I2C2 can also be mapped to PF0/1 and PH4/5 (if available) - currently not handled
        if ( _MultiMasterEnabled )
        {
            _sclEXTIMask = ( 1 << 10 );
        }
        // Setup I2C2-specific values
        evIRQn = I2C2_EV_IRQn;
        erIRQn = I2C2_ER_IRQn;
        apb1Mask = RCC_APB1ENR_I2C2EN;
        pI2C2 = this;
        break;
    case Port::I2C3:
        // Configure EXTI on SCL on PA8
        // Actual configuration is done by the External Interrupt Driver to make sure
        // interrupt channels are not being shared
        // PENDING:(WLF:) I2C3 can also be mapped to PFPH7/8 (if available) - currently not handled
        if ( _MultiMasterEnabled )
        {
            _sclEXTIMask = ( 1 << 8 );
        }
        // Setup I2C3-specific values
        evIRQn = I2C3_EV_IRQn;
        erIRQn = I2C3_ER_IRQn;
        apb1Mask = RCC_APB1ENR_I2C3EN;
        pI2C3 = this;
        break;
    default:
        // Invalid I2C register base
        _DEBUG_ASSERT_( false );
        break;
    }
    // Enable I2Cx peripheral
    RCC->APB1ENR |= apb1Mask;
    // Reset the peripheral
    RCC->APB1RSTR = apb1Mask;
    RCC->APB1RSTR = 0;

    // Reset & Initialise the I2C peripheral
    Reset();

    // ALWAYS enable the interrupts in the NVIC - we enable & disable them via the I2C registers
    if ( evIRQn != NonMaskableInt_IRQn )
    {
        NVIC_SetPriority( evIRQn, NVIC_EncodePriority(STM32F4xxuPDriver::NVICPriorityGrouping, _InterruptPrePriority, _InterruptSubPriority) );
        NVIC_SetPriority( erIRQn, NVIC_EncodePriority(STM32F4xxuPDriver::NVICPriorityGrouping, _InterruptPrePriority, _InterruptSubPriority) );
        NVIC_EnableIRQ( evIRQn );
        NVIC_EnableIRQ( erIRQn );
    }

    // Unmask the Interrupt - NOTE that we don't actually USE the interrupt - we leave
    // it disabled in the NVIC and we have no ISR. We just do this so we can use the
    // corresponding 'Pending' bit in EXTI->PR to detect that edges have occurred.
    EXTI->IMR |= _sclEXTIMask;

    // CLEAR the SCL Monitoring
    EXTI->PR = _sclEXTIMask;
    if ( !WaitForStatus( _i2cBase.SR2, 0, I2C_SR2_BUSY ) )
    {
        // Timed-out waiting for !BUSY
        if ( (EXTI->PR & _sclEXTIMask) == 0 )
        {
            // No-one is toggling the SCL - attempt to Recover the I2C
            Recoveries++;
            (void)Recover();
        }
        Reset();
    }
}

/// Reset & Initialise the I2C peripheral.
void STM32F4xxI2CMasterDriver::Reset() const
{
    // For some reason, this saves code space. I admit I don't know why...
    I2CRegisters& i2cPort = _i2cBase;

    // Initialise the I2C Port as:
    //  - Baud Rate = 10, 100 or 400 KBit/s
    //  - Clock Stretching = Disabled (Applies to Slave only)
    //  - Acknowledge = Enabled
    //  - No DMA or Interrupts
    //  - SMBus and PEC according to Configuration

    // First disable the I2C & Do a Software Reset of the I2C to clear any stray
    // BUSY condition
    // And the answer is YES - SWRST *DOES* Reset all of the Control Registers!!!
    i2cPort.CR1 = I2C_CR1_SWRST;
    // Wait for the BUSY bit to become clear
    // (NOTE: we will continue whether this succeeds or not - it should ALWAYS work
    //  as we've effectively shut down the I2C Peripheral)
    WaitForStatus( i2cPort.SR2, 0, I2C_SR2_BUSY );
    // Take the I2C out-of-reset
    i2cPort.CR1 = 0;

    // Find our APB clock
    uPClockDriver& rcc = STM32F4xxuPClockDriver::Instance();
    uint32_t pclk1 = rcc.GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 );

    // Set peripheral clock frequency and leave I2C interrupts DISABLED.
    uint32_t regVal = pclk1 / 1'000'000;
    // Check limits as specified in Datasheet
    _DEBUG_ASSERT_( regVal >= 2 && regVal <= 42 );
    i2cPort.CR2 = regVal;

    // PENDING:(WLF:) All this _DEBUG_ASSERT_'ing is a bit crap - we NEVER build this in Debug anymore...
    // I think it's all a throwback to bA2 where we had Debug, Release, and *Testing* Builds.
    // Regardless, we should be handling these conditions in a much better way...

    // Program clock control register...
    if ( _bitRate <= BitRate::Standard )
    {
        // ...for Standard mode <= 100KHz
        // Sm Mode : Tlow / Thigh = 1
        // NOTE: SMBus I2C MUST be in this category - it MUST be 100 KHz or less...
        _DEBUG_ASSERT_( 0x004 <= (pclk1 / (2 * _bitRate)) && (pclk1 / (2 * _bitRate)) <= 0xFFF );
        i2cPort.CCR = pclk1 / ( 2 * _bitRate );
        // Set maximum rise time (see the STM32F4xx Reference Manual)
        // 1000 ns is the maximum allowed SCL rise time in Fast Mode (from the I2C specification).
        // 1'000'000 is 1000 ns expressed as a frequency...
        _DEBUG_ASSERT_( ((pclk1 / 1'000'000) + 1) <= 0x3F );
        i2cPort.TRISE = (pclk1 / 1'000'000) + 1;
    }
    else
    {
        // ...for fast mode (100KHz < speed <= 400KHz)
        // Cannot have SMBus Mode > 100K bps...
        _DEBUG_ASSERT_((_config & Config::SMBus) == 0);
        if ( _bitRate == 400'000 )
        {
            // Fm FAST DUTY Mode : Tlow / Thigh = 16 / 9
            _DEBUG_ASSERT_(0x001 <= (pclk1 / (25 * 400'000)) && (pclk1 / (25 * 400'000)) <= 0xFFF);
            // APB1 must be a multiple of 10 MHz to reach Fast-Mode maximum of 400 KHz.
            // See the STM32F4xx Datasheet if you don't believe me...
            // Go to the next LOWEST frequency possible if we can't actually get 400 Kbps...
            uint32_t ccrValue = ( pclk1 / (25 * 400'000) ) + ( ( pclk1 % (25 * 400'000) ) != 0 ? 1
                                                                                               : 0 );
            i2cPort.CCR = ccrValue | I2C_CCR_FS | I2C_CCR_DUTY;
        }
        else
        {
            // FmMode : Tlow / Thigh = 2
            _DEBUG_ASSERT_( 0x004 <= (pclk1 / (3 * _bitRate)) && (pclk1 / (3 * _bitRate)) <= 0xFFF );
            i2cPort.CCR = ( pclk1 / (3 * _bitRate) ) | I2C_CCR_FS;
        }
        // Set maximum rise time (see the STM32F4xx Reference Manual).
        // 300 ns is the maximum allowed SCL rise time in Fast Mode (from the I2C specification).
        _DEBUG_ASSERT_( ((((pclk1 / 1'000'000) * 300) / 1000) + 1) <= 0x3F );
        i2cPort.TRISE = (((pclk1 / 1'000'000) * 300) / 1000) + 1;
    }

    // Acknowledge Enable & Peripheral Enable
    regVal = I2C_CR1_ACK | I2C_CR1_PE;
    if ( (_config & Config::SMBus) != 0 )
    {
        // Set as SMBus Host with ARP disabled
        regVal |= I2C_CR1_SMBUS | I2C_CR1_SMBTYPE;
    }
    if ( (_config & Config::EnablePEC) != 0 )
    {
        // Enable PEC
        regVal |= I2C_CR1_ENPEC;
    }
    // Enable the I2C peripheral
    i2cPort.CR1 = regVal;

}

bool STM32F4xxI2CMasterDriver::Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata )
{
    bool success = false;

    // Make sure long running async operations don't block us forever
    CancelLongRunningAsynchronousOperation();

    // Only do a blocking write if we aren't in the middle of an asynchronous one
    if ( !_asyncInProgress )
    {
        // Lock the I2C driver. This makes sure no other code is trying to access this I2C at the same time as us.
        AutoLock lock( _i2cBusMutex );

        DisableInterrupts();

        if ( (address & Address10Bit) == Address10Bit )
        {
            // 10-bit addressing not supported yet - feel free to write it!
            _DEBUG_ASSERT_(false);
        }
        _TRACE_ASSERT_( pdata != nullptr || ndata == 0 );

        // For some reason, this saves code space. I admit I don't know why...
        I2CRegisters& i2cPort = _i2cBase;
        volatile uint32_t& sr1 = ( i2cPort.SR1 );
        volatile uint32_t& sr2 = ( i2cPort.SR2 );

        // Wait for Bus Not BUSY - also checks for a bung Bus that needs Recovery
        // NOTE that multiple calls to write/read one after the other will report
        // the bus as busy for a short time...
        // CLEAR the SCL Monitoring
        EXTI->PR = _sclEXTIMask;
        success = WaitForStatus( _i2cBase.SR2, 0, I2C_SR2_BUSY );
        if ( !success )
        {
            // Timed-out waiting for !BUSY
            if ( (EXTI->PR & _sclEXTIMask) == 0 )
            {
                // No-one is toggling the SCL - attempt to Recover the I2C
                Recoveries++;
                success = Recover();
                // Re-initialise the I2C Peripheral
                Reset();
            }
            if ( !success )
            {
                // Abort this Write attempt
                WritesFailed++;
                return false;
            }
        }
        // We have access to the Bus! YAY! Try and do the Write...

        // Ensure that the STOP bit is not set
        i2cPort.CR1 &= ~I2C_CR1_STOP;
        // Send START
        I2C_START( i2cPort );
        // Wait for EV5 (SB=1)
        success = WaitForStatus( sr1, I2C_SR1_SB );
        if ( success )
        {
            // Send Device Address
            I2C_WRITE( i2cPort, (address << 1) | _WriteBit );
            // Wait for EV6 + EV8 (ADDR=1 + TXE=1), and ensure we are in Master mode
            // (this also clears ADDR by reading SR2)
            success = WaitForStatus( sr1, I2C_SR1_ADDR ) && ((i2cPort.SR2 & I2C_SR2_MSL) != 0);
            // 'success' will be false if we either didn't get an ACK to the
            // Address, or we have fallen out of Master Mode - I have no idea why,
            // it just seems to happen sometimes...
        }
        // Send Command/Register/Memory Address byte(s) - if any
        while ( success && (ncommand > 0) )
        {
            I2C_WRITE( i2cPort, (uint8_t)command );
            command /= 0x100;
            ncommand--;
            // Wait for EV8 (TXE=1 or BTF=1)
            success = WaitForStatus( sr1, I2C_SR1_TXE );
        }
        if ( success && ((_config & Config::SMBus) != 0) && (ndata > 2) )
        {
            // SMBus Block Write - The first byte is the data length.
            // See the SMBus spec if you don't believe me...
            _DEBUG_ASSERT_( ndata <= SMBusBlockTransferMaxBytes );
            I2C_WRITE( i2cPort, ndata );
            success = WaitForStatus( sr1, I2C_SR1_TXE );
        }
        // Loop writing Data and waiting for EV8 (TXE=1 or BTF=1)
        while ( success && (ndata > 0) )
        {
            I2C_WRITE( i2cPort, *pdata );
            pdata++;
            ndata--;
            success = WaitForStatus( sr1, I2C_SR1_TXE );
        }
        if ( success && ((_config & Config::EnablePEC) != 0) )
        {
            // Send the PEC Byte...
            I2C_PEC_ON( i2cPort );
        }
        if ( success )
        {
            success = WaitForStatus( sr1, I2C_SR1_BTF );
            // Send STOP
            I2C_STOP( i2cPort );
        }

        if ( !success )
        {
            // Only 'Handle Failure' if the failure wasn't due to
            // losing Arbitration to another Master - if we lost out then
            // we shouldn't mess with their Bus at all...
            if ( (i2cPort.SR1 & I2C_SR1_ARLO) == 0 )
            {
                HandleFailure();
                _errorCount++;
                WritesFailed++;
            }
            else
            {
                i2cPort.SR1 = ~I2C_SR1_ARLO;
            }
        }
        else
        {
            WritesCompleted++;
            _errorCount = 0;
        }
    }

    return success;
}


bool STM32F4xxI2CMasterDriver::Read( uint16_t address, uint32_t command, uint32_t ncommand, uint8_t* pdata, uint32_t ndata )
{
    bool success = false;

    // Make sure long running async operations don't block us forever
    CancelLongRunningAsynchronousOperation();

    // Only do a blocking read if we are not in the middle of an asynchronous one
    if ( !_asyncInProgress )
    {
        // Lock the I2C driver. This makes sure no other code is trying to access this I2C at the same time as us.
        AutoLock lock( _i2cBusMutex );

        DisableInterrupts();

        if ( (address & Address10BitMask) == Address10Bit )
        {
            // 10-bit addressing not supported yet - feel free to write it!
            _DEBUG_ASSERT_( false );
        }
        // Check that the 7-bit address is not going to be misinterpreted as the
        // first half of a 10-bit address
        _DEBUG_ASSERT_( (address & (Address10BitMask >> 8)) != (Address10Bit >> 8) );
        // Check for stupid values
        _TRACE_ASSERT_( (pdata != nullptr) && (ndata > 0) );

        // For some reason, this saves code space. I admit I don't know why...
        I2CRegisters& i2cPort = _i2cBase;
        volatile uint32_t& sr1 = ( i2cPort.SR1 );
        volatile uint32_t& sr2 = ( i2cPort.SR2 );

        // Wait for Bus Not BUSY - also checks for a bung Bus that needs Recovery.
        // NOTE that multiple calls to write/read one after the other will report
        // the bus as busy for a short time...
        // CLEAR the SCL Monitoring
        EXTI->PR = _sclEXTIMask;
        success = WaitForStatus( _i2cBase.SR2, 0, I2C_SR2_BUSY );
        if ( !success )
        {
            // Timed-out waiting for !BUSY
            if ( (EXTI->PR & _sclEXTIMask) == 0 )
            {
                // No-one is toggling the SCL - attempt to Recover the I2C
                Recoveries++;
                success = Recover();
                // Re-initialise the I2C Peripheral
                Reset();
            }
            if ( !success )
            {
                ReadsFailed++;
                return false;
            }
        }
        // We have access to the Bus! YAY! Try and do the Read...

        // Ensure that the STOP bit is not set
        i2cPort.CR1 &= ~I2C_CR1_STOP;

        // Kick off the transmission by sending I2C start
        I2C_START( i2cPort );
        // Wait for EV5 (SB=1)
        success = WaitForStatus( sr1, I2C_SR1_SB );

        if ( success )
        {
            // Ensure we are in Master mode
            // PENDING - Not actually necessary?
            success = (sr2 & I2C_SR2_MSL) != 0;
        }

        if ( success )
        {
            // Send Device Address
            I2C_WRITE( i2cPort, (address << 1) | _WriteBit );
            // Wait for EV6 + EV8 (ADDR=1 + TXE=1), and ensure we are in Master mode
            // (this also clears ADDR by reading SR2)
            success = WaitForStatus( sr1, I2C_SR1_ADDR ) && ((sr2 & I2C_SR2_MSL) != 0);
            // 'success' will be false if we either didn't get an ACK to the
            // Address, or we have fallen out of Master Mode - I have no idea why,
            // it just seems to happen sometimes...
        }

        // Send Command/Register/Memory Address byte(s) - if any
        while ( success && (ncommand > 0) )
        {
            I2C_WRITE( i2cPort, (uint8_t)command );
            command /= 0x100;
            ncommand--;
            // Wait for EV8 (TXE=1 or BTF=1)
            success = WaitForStatus( sr1, I2C_SR1_TXE );
        }

        if ( success )
        {
            // Send REPEATED START
            I2C_START( i2cPort );
            // Wait for EV5 (SB=1)
            success = WaitForStatus( sr1, I2C_SR1_SB );
        }

        if ( success )
        {
            // Send Device Address
            I2C_WRITE( i2cPort, (address << 1) | _ReadBit );
            // Wait for EV6 (ADDR=1)
            success = WaitForStatus( sr1, I2C_SR1_ADDR ) && ((sr2 & I2C_SR2_MSL) != 0);
        }

        if ( success && ((_config & Config::SMBus) != 0) && (ndata > 2) )
        {
            // SMBus Block Read - The first byte is the data length.
            // See the SMBus spec if you don't believe me...
            _DEBUG_ASSERT_( ndata <= SMBusBlockTransferMaxBytes );
            success = WaitForStatus( sr1, I2C_SR1_RXNE );
            if ( success )
            {
                uint8_t byteCount = I2C_READ( i2cPort );
                success = byteCount <= ndata;
            }
       }

        // Loop waiting for EV7 (RXNE=1) and reading Data
        while ( success && (ndata > 0) )
        {
            // The STM32F4xx I2C Peripheral requires specific sequences for the
            // bytes to be transferred to ensure that the ACK and STOP
            // transitions are generated correctly.
            //
            // See DocID 018909 / RM0090 Rev 12, pages 851-853 for more details.
            // A useful overview that is STM32F1-specific is AN2824 figures
            // 1, 2, and 3.
            switch ( ndata )
            {
            // Invalid case
            case 0:
                success = false;
                break;

            // 1-byte receive sequence per DocID 018909 / RM0090 Rev 12, p. 851
            case 1:
                I2C_ACK_OFF( i2cPort );
                I2C_CLEAR_ADDR( i2cPort );
                I2C_STOP( i2cPort );

                success = WaitForStatus( sr1, I2C_SR1_RXNE );
                if ( success )
                {
                    *pdata = I2C_READ( i2cPort );
                    pdata++;
                    ndata--;
                    break;
                }
                break;

            // 2-byte receive sequence per DocID 018909 / RM0090 Rev 12, p. 852
            case 2:
                // SCL will be clock-stretched until ADDR is cleared if this is a 2-byte read
                // otherwise, clearing the address bit is a NOP.
                I2C_ACK_OFF( i2cPort );
                I2C_POS_ON( i2cPort );
                I2C_CLEAR_ADDR( i2cPort );

                // Wait for BTF (byte 2 will be in DR and byte 1 will be in shift register)
                success = WaitForStatus( sr1, I2C_SR1_BTF );
                I2C_STOP( i2cPort );

                if ( success )
                {
                    // Read byte N-1
                    *pdata = I2C_READ( i2cPort );
                    pdata++;
                    ndata--;

                    // Read byte N
                    *pdata = I2C_READ( i2cPort );
                    pdata++;
                    ndata--;
                }
                break;

            // 3-byte receive sequence per DocID 018909 / RM0090 Rev 12, p. 853
            case 3:
                // Clear ADDR (harmless if ADDR not set)
                I2C_CLEAR_ADDR( i2cPort );

                // Wait for BTF (byte N-2 will be in DR and byte N-1 will be in shift register)
                // and clock will get stretched until N-2 has been read.
                success = WaitForStatus( sr1, I2C_SR1_BTF );
                I2C_ACK_OFF( i2cPort );

                if ( success )
                {
                    // Read byte N-2
                    *pdata = I2C_READ( i2cPort );
                    pdata++;
                    ndata--;

                    // Wait until byte N in shift register, clock will be stretched
                    success = WaitForStatus( sr1, I2C_SR1_BTF );
                    I2C_STOP( i2cPort );

                    if ( success )
                    {
                        // Read byte N-1
                        *pdata = I2C_READ( i2cPort );
                        pdata++;
                        ndata--;

                        // Read byte N
                        *pdata = I2C_READ( i2cPort );
                        pdata++;
                        ndata--;
                    }
                }
                break;

            // N > 3 receive
            default:
                // Clear ADDR (harmless if ADDR not set)
                I2C_CLEAR_ADDR( i2cPort );

                success = WaitForStatus( sr1, I2C_SR1_RXNE );
                if ( success )
                {
                    *pdata = I2C_READ( i2cPort );
                    pdata++;
                    ndata--;
                }
                break;
            }

            if ( (ndata == 0) && ((_config & Config::EnablePEC) != 0) )
            {
                // Got last Data byte - about to get PEC byte
                // Set ACK=0 and PEC=1
                I2C_ACK_OFF_PEC_ON( i2cPort );
                // Send STOP
                I2C_STOP( i2cPort );
                success = WaitForStatus( sr1, I2C_SR1_RXNE );
                if ( success )
                {
                    volatile uint8_t pec = I2C_READ( i2cPort );
                    //PENDING:(WLF:) Wot to do with PEC??? Anything???
                    success = ((i2cPort.SR1 &  I2C_SR1_PECERR) == 0);
                }
            }
        }

        // Clear POS (harmless if not set)
        I2C_POS_OFF( i2cPort );

        // Re-enable the Acknowledge for next time
        I2C_ACK_ON( i2cPort );

        // If there was an error - Try and recover
        if ( !success )
        {
            // Only 'Handle Failure' if the failure wasn't due to
            // losing Arbitration to another Master - if we lost out then
            // we shouldn't mess with their Bus at all...
            if ( (i2cPort.SR1 & I2C_SR1_ARLO) == 0 )
            {
                HandleFailure();
                _errorCount++;
                ReadsFailed++;
            }
            else
            {
                i2cPort.SR1 = ~I2C_SR1_ARLO;
            }
        }
        else
        {
            ReadsCompleted++;
            _errorCount = 0;
        }
    }

    return success;
}

bool STM32F4xxI2CMasterDriver::Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata,
                                      HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    if ( (address & Address10Bit) == Address10Bit )
    {
        // 10-bit addressing not supported yet - feel free to write it!
        _DEBUG_ASSERT_( false );
    }
    _DEBUG_ASSERT_( pdata != nullptr || ndata != 0 );
    _DEBUG_ASSERT_( ndata <= I2CFrame::DataCapacity );

    // For some reason, this saves code space. I admit I don't know why...
    I2CRegisters& i2cPort = _i2cBase;
    volatile uint32_t& sr1 = ( i2cPort.SR1 );
    volatile uint32_t& sr2 = ( i2cPort.SR2 );

    bool success = true;

    // Wait for Bus Not BUSY - also checks for a bung Bus that needs Recovery.
    // NOTE that multiple calls to write/read one after the other will report
    // the bus as busy for a short time...
    // CLEAR the SCL Monitoring
    EXTI->PR = _sclEXTIMask;
    success = WaitForStatus( _i2cBase.SR2, 0, I2C_SR2_BUSY );
    if ( !success )
    {
        // Timed-out waiting for !BUSY
        if ( (EXTI->PR & _sclEXTIMask) == 0 )
        {
            // No-one is toggling the SCL - attempt to Recover the I2C
            Recoveries++;
            success = Recover();
            // Re-initialise the I2C Peripheral
            Reset();
        }
    }
    if ( !success )
    {
        // Write failed as bus is busy - execute the callback function
        if ( pcallback != nullptr )
        {
            (*pcallback)( false );
        }
        WritesFailed++;
    }
    else
    {
        EnableInterrupts();

        _pwriteCallback = pcallback;
        _dataIndex = 0;
        _commandIndex = 0;
        _mode = Mode::Write;
        StartAsynchronousOperation();

        // Set up frame
        _frame.Address = address;
        _frame.Command = command;
        _frame.CommandLength = ncommand;
        _frame.DataLength = ndata;
        for ( uint32_t i = 0; i < ndata; i++ )
        {
            _frame.Data[i] = *pdata++;
        }

        // Enable the Acknowledge
        I2C_ACK_ON( _i2cBase );

        // Start the transaction by setting the start bit
        // Ensure that the STOP bit is not set
        i2cPort.CR1 &= ~I2C_CR1_STOP;
        // Send START
        I2C_START( i2cPort );
    }
    return success;
}


bool STM32F4xxI2CMasterDriver::Read( uint16_t address, uint32_t command, uint32_t ncommand, uint32_t ndata,
                                     HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* pcallback )
{
    if ( (address & Address10Bit) == Address10Bit )
    {
        // 10-bit addressing not supported yet - feel free to write it!
        _DEBUG_ASSERT_( false );
    }
    _DEBUG_ASSERT_( ndata != 0 );
    _DEBUG_ASSERT_( ndata <= I2CFrame::DataCapacity );

    // For some reason, this saves code space. I admit I don't know why...
    I2CRegisters& i2cPort = _i2cBase;
    volatile uint32_t& sr1 = ( i2cPort.SR1 );
    volatile uint32_t& sr2 = ( i2cPort.SR2 );

    bool success = true;

    // Wait for Bus Not BUSY - also checks for a bung Bus that needs Recovery.
    // NOTE that multiple calls to write/read one after the other will report
    // the bus as busy for a short time...
    // CLEAR the SCL Monitoring
    EXTI->PR = _sclEXTIMask;
    success = WaitForStatus( _i2cBase.SR2, 0, I2C_SR2_BUSY );
    if ( !success )
    {
        // Timed-out waiting for !BUSY
        if ( (EXTI->PR & _sclEXTIMask) == 0 )
        {
            // No-one is toggling the SCL - attempt to Recover the I2C
            Recoveries++;
            success = Recover();
            // Re-initialise the I2C Peripheral
            Reset();
        }
    }
    if ( !success )
    {
        // Read failed as bus is busy - execute the callback function
        if ( pcallback != nullptr )
        {
            (*pcallback)( nullptr, 0 );
        }
        ReadsFailed++;
    }
    else
    {
        EnableInterrupts();

        _preadCallback = pcallback;
        _dataIndex = 0;
        _commandIndex = 0;
        _mode = Mode::Read;
        StartAsynchronousOperation();

        // Set up frame
        _frame.Address = address;
        _frame.Command = command;
        _frame.CommandLength = ncommand;
        _frame.DataLength = ndata;

        // Enable the Acknowledge
        I2C_ACK_ON( _i2cBase );

        // Start the transaction by setting the start bit
        // Ensure that the STOP bit is not set
        i2cPort.CR1 &= ~I2C_CR1_STOP;
        // Send START
        I2C_START( i2cPort );
    }
    return success;
}

/// Attempt to recover the I2C Bus from a Slave that is holding the SDA line
/// low waiting for more Clocks.
bool STM32F4xxI2CMasterDriver::Recover() const
{
    Trace::WriteLineIf( _Trace, "%s SR1: %d SR2: %d", __PRETTY_FUNCTION__, _i2cBase.SR1, _i2cBase.SR2 );

    // Using the Rowley enums directly here because to use our
    // GPIORegisters type I'd need to include STM32F4xxGPIODriver.h to get the address mapping.
    GPIO_TypeDef* pportSCL = nullptr;
    GPIO_TypeDef* pportSDA = nullptr;
    uint_fast8_t pinSCL;
    uint_fast8_t pinSDA;
    if ( reinterpret_cast<uint32_t>( &_i2cBase ) == static_cast<uint32_t>( Port::I2C1 ) )
    {
        pportSCL = GPIOB;
        pportSDA = GPIOB;
        // PENDING: I2C1 can also be mapped to PB6/7 - currently not handled
        pinSCL = 8;
        pinSDA = 9;
    }
    else if ( reinterpret_cast<uint32_t>( &_i2cBase ) == static_cast<uint32_t>( Port::I2C2 ) )
    {
        // PENDING: I2C2 can also be mapped to PF0/1 and PH4/5 (if available) - currently not handled
        pportSCL = GPIOB;
        pportSDA = GPIOB;
        pinSCL = 10;
        pinSDA = 11;
    }
    else if ( reinterpret_cast<uint32_t>( &_i2cBase ) == static_cast<uint32_t>( Port::I2C3 ) )
    {
        // PENDING: I2C3 can also be mapped to PFPH7/8 (if available) - currently not handled
        pportSCL = GPIOA;
        pportSDA = GPIOC;
        pinSCL = 8;
        pinSDA = 9;
    }
    else
    {
        _DEBUG_ASSERT_( false );
    }

    // Assuming the uPDriver exists:
    uPDriver& uP = uPDriver::Instance();
    if ( (pportSDA==nullptr) || (pportSCL == nullptr) )
    {
        // PENDING - Should we TRACE_ASSERT here? We can't do recovery so node app functionality
        // could be severely diminished, although we can still run without crashing.
        Trace::WriteLineIf( _Trace, "Unknown I2C port!" );
    }
    else
    {
        Trace::WriteLineIf( _Trace, "Attempting to clock pulse" );

        // PENDING: It would be nice to be able to reconfigure pins using the GPIODriver through the HAL
        // interface. The problem with this is that we'd need to know the GPIOPort enum value for specific
        // GPIO ports, which is (potentially, though maybe not actually) node app dependent.

        // Set SCL to Output
        pportSCL->MODER = (pportSCL->MODER & ~(GPIO_MODER_MODER0 << (pinSCL * 2))) | (0x1 << (pinSCL * 2));
        // Set SDA to Input
        pportSDA->MODER = (pportSDA->MODER & ~(GPIO_MODER_MODER0 << (pinSDA * 2))) | (0x0 << (pinSDA * 2));
        // No need to change AFR - the value is not used when not in AlternateFunction mode

        // Maximum number of attempts
        static const uint32_t maxCount = 16;
        // Half the clock period in us
        static const uint32_t clockHalfPeriod = 5;

        uint_fast8_t count = 0;
        bool sdaState = ( (pportSDA->IDR & (1 << pinSDA)) != 0 );

        Trace::WriteLineIf( _Trace, "After %u clock cycles SDA = %d", count, (uint32_t) sdaState );

        // Emit CLK pulses until the SDA line floats HIGH
        while ( (count < maxCount) && !sdaState )
        {
            // Pull clock high
            pportSCL->BSRR = ( 1 << (pinSCL) );
            uP.Delay( clockHalfPeriod );
            // Pull clock low
            pportSCL->BSRR = ( 1 << (pinSCL + 16) );
            uP.Delay( clockHalfPeriod );
            // Pull clock high
            pportSCL->BSRR = ( 1 << (pinSCL) );
            // Check SDA is high
            sdaState = ( (pportSDA->IDR & (1 << pinSDA)) != 0 );
            count++;
            Trace::WriteLineIf( _Trace, "After %u clock cycles SDA = %d", count, (uint32_t) sdaState );
        }
        // Now do a STOP
        // Set SDA to Output
        pportSDA->MODER = (pportSDA->MODER & ~(GPIO_MODER_MODER0 << (pinSDA * 2))) | (0x1 << (pinSDA * 2));
        pportSDA->BSRR = ( 1 << (pinSDA + 16) );
        uP.Delay( 5 );
        pportSDA->BSRR = ( 1 << (pinSDA) );
        uP.Delay( 10 );

        // Return pins to normal
        // Set SCL to AF
        pportSCL->MODER = (pportSCL->MODER & ~(GPIO_MODER_MODER0 << (pinSCL * 2))) | (0x2 << (pinSCL * 2));
        // Set SDA to AF
        pportSDA->MODER = (pportSDA->MODER & ~(GPIO_MODER_MODER0 << (pinSDA * 2))) | (0x2 << (pinSDA * 2));

        Trace::WriteLineIf( _Trace, "%s: => %s", __FUNCTION__, (count < 9) ? "TRUE" : "FALSE" );

        return sdaState;
    }
    // If we get here. it's an error
    return false;
}

void STM32F4xxI2CMasterDriver::HandleFailure()
{
    _errorCount++;

    // For some reason, this saves code space. I admit I don't know why...
    I2CRegisters& i2cPort = _i2cBase;
    volatile uint32_t& sr1 = ( i2cPort.SR1 );
    volatile uint32_t& sr2 = ( i2cPort.SR2 );

    Trace::WriteLineIf( _Trace, "I2C Fail SR1: %d SR2: %d Fault %d/%d", sr1, sr2, _errorCount, _ErrorCountBeforeRecovery );

    if ( (sr1 & I2C_SR1_TIMEOUT) != 0 )
    {
        // Timed out. The bus should have recovered by now,
        // so it's sufficient just to reset the peripheral
        Reset();
    }
    else if ( ((sr2 & I2C_SR2_MSL) != 0) && ((sr2 & I2C_SR2_BUSY) == 0) )
    {
        // Still in master mode and bus not busy - generate STOP
        I2C_STOP( i2cPort );
        (void)WaitForStatus( sr2, 0, I2C_SR2_BUSY );
    }
    else
    {
        if ( (sr2 & I2C_SR2_BUSY) != 0 )
        {
            // The bus is busy
            // Clear START and STOP so we don't generate spurious ones later
            i2cPort.CR1 &= ~((uint32_t)( I2C_CR1_START | I2C_CR1_STOP ));

            if ( _errorCount >= _ErrorCountBeforeRecovery )
            {
                // Wait for a few failures before attempting manual recovery.
                // This is because most of the time when in SMBus the bus will
                // recover itself, and the manual intervention stuffs things up.
                // Sometimes even in SMBus the bus remains locked, so we need to do this is things
                // don't sort themselves out
                Recover();
                Reset();
            }
        }
    }
    // clear error flags
    sr1 = 0;
    sr2 = 0;
}

/// Wait for a particular bit or mask to be set/clear in I2C Device SRx register.
bool STM32F4xxI2CMasterDriver::WaitForStatus( volatile uint32_t& statusReg, uint16_t status, uint16_t mask /*=0*/ )
{
    // NOTE: HERE BE DRAGONS!!! We need to scale the Count-Out for different uP Core Clock speeds (HCLK).
    // This is crude and ugly and probably error-prone, but when we tried to substitute for a Time-Out (using the
    // uPDriver GetTickCount() usec timer) it all fell apart. Some things worked and others didn't and we have no idea why...
    // See Ticket #7711 and Changeset[24243].
    // ALSO... when we tried to do the Count-Out as a function-level static const the MBUConsole had periodic
    // hissy-fits with the Handle I2C - and again no-one is exactly sure why...
    // See Ticket #8207.
    // The original value was hard-coded to 1000 and this worked perfectly when everything had a 72 MHz HCLK.
    uint32_t countOut = _StatusCountOut;

    mask = ( mask == 0 ) ? status : mask;

    // Wait for it to have the correct value
    while ( ((statusReg & mask) != status) && (--countOut != 0) )
    {
    }
    // We could Assert on this - but instead we may try to recover...
    return ( countOut != 0 );
}


void STM32F4xxI2CMasterDriver::EnableInterrupts()
{
    // Enable the I2C Interrupts we're interested in
    //-----------------------------------------------------------------
    // Interrupt event              Event flag      Enable control bit
    //-----------------------------------------------------------------
    // Start bit sent (Master)      SB              ITEVFEN
    // Address sent (Master) or
    //  Address matched (Slave)     ADDR
    // 10-bit header sent (Master)  ADD10
    // Stop received (Slave)        STOPF
    // Data byte transfer finished  BTF
    //-----------------------------------------------------------------
    // Receive buffer not empty     RxNE            ITEVFEN and ITBUFEN
    // Transmit buffer empty        TxE
    //-----------------------------------------------------------------
    // Bus error                    BERR            ITERREN
    // Arbitration loss (Master)    ARLO
    // Acknowledge failure          AF
    // Overrun/Underrun             OVR
    // PEC error                    PECERR
    // Timeout/Tlow error           TIMEOUT
    // SMBus Alert                  SMBALERT
    //-----------------------------------------------------------------
    _i2cBase.CR2 |= I2C_CR2_ITBUFEN | I2C_CR2_ITEVTEN;
}

void STM32F4xxI2CMasterDriver::DisableInterrupts()
{
    // Disable I2C Interrupts
    //-----------------------------------------------------------------
    // Interrupt event              Event flag      Enable control bit
    //-----------------------------------------------------------------
    // Start bit sent (Master)      SB              ITEVFEN
    // Address sent (Master) or
    //  Address matched (Slave)     ADDR
    // 10-bit header sent (Master)  ADD10
    // Stop received (Slave)        STOPF
    // Data byte transfer finished  BTF
    //-----------------------------------------------------------------
    // Receive buffer not empty     RxNE            ITEVFEN and ITBUFEN
    // Transmit buffer empty        TxE
    //-----------------------------------------------------------------
    // Bus error                    BERR            ITERREN
    // Arbitration loss (Master)    ARLO
    // Acknowledge failure          AF
    // Overrun/Underrun             OVR
    // PEC error                    PECERR
    // Timeout/Tlow error           TIMEOUT
    // SMBus Alert                  SMBALERT
    //-----------------------------------------------------------------
    _i2cBase.CR2 &= ~(I2C_CR2_ITBUFEN | I2C_CR2_ITEVTEN);
}

/// Event ISR Function.
void STM32F4xxI2CMasterDriver::EventIsrFunc( STM32F4xxI2CMasterDriver::Port port )
{
    // Start bit sent
    if ( (_i2cBase.SR1 & I2C_SR1_SB) != 0 )
    {
        uint8_t byte = 0;
        // Check if this is a repeated start by checking command index
        if ( _commandIndex > 0 )
        {
            // This is a repeated start, therefore means we are doing a read.
            byte = (_frame.Address << 1) | _ReadBit;
            // Write address and r/!w bit
            I2C_WRITE( _i2cBase, byte );
        }
        else
        {
            // Leave bit 0 as 0 as we are doing a write
            byte = (_frame.Address << 1);
            // Write address and r/!w bit
            I2C_WRITE( _i2cBase, byte );
        }

    }
    // Address sent
    else if ( ((_i2cBase.SR1 & I2C_SR1_ADDR) != 0) &&
              ((_i2cBase.SR2 & I2C_SR2_MSL) != 0) )
    {
        // Address has been and device is in master mode.
        // Send Command/Register/Memory Address byte(s) - if any
        if ( (_frame.CommandLength > 0) &&
             (_commandIndex < _frame.CommandLength) )
        {
            I2C_WRITE( _i2cBase, (uint8_t)(_frame.Command >> (8 * _commandIndex++)) );
        }
        else
        {
            // I2C in transmitter mode
            if ( (_i2cBase.SR2 & I2C_SR2_TRA) != 0 )
            {
                // Check for SMBus mode.
                if ( ((_config & Config::SMBus) != 0) &&
                     (_frame.DataLength > 2) )
                {
                    // SMBus Block Write - The first byte is the data length.
                    _DEBUG_ASSERT_( _frame.DataLength <= SMBusBlockTransferMaxBytes );
                    I2C_WRITE( _i2cBase, _frame.DataLength );
                }
                else
                {
                    I2C_WRITE( _i2cBase, _frame.Data[_dataIndex++] );
                }
            }
            // I2C in receiver mode
            else
            {
                // Clear ADDR bit
                I2C_CLEAR_ADDR( _i2cBase );

                // Set ACK low and send STOP if we are only reading one byte
                if ( _frame.DataLength == 1 )
                {
                    I2C_ACK_OFF( _i2cBase );
                    I2C_STOP( _i2cBase );
                }
                else
                {
                    // Do nothing
                }
            }
        }
    }
    // I2C in transmitter mode
    else if ( (_i2cBase.SR2 & I2C_SR2_TRA) != 0 )
    {
        if ( ((_i2cBase.SR1 & I2C_SR1_TXE) != 0) &&
             ((_i2cBase.SR1 & I2C_SR1_BTF) == 0) )
        {
            // Write the remaining command byte if any
            if ( (_frame.CommandLength > 0) &&
                 (_commandIndex < _frame.CommandLength) )
            {
                I2C_WRITE( _i2cBase, (uint8_t)(_frame.Command >> (8 * _commandIndex++)) );
            }
            // Command has just been sent - send a repeated start if doing a read
            else if ( _mode == Mode::Read )
            {
                // Only set start bit if its not already set.
                if ( (_i2cBase.CR1 & I2C_CR1_START) == 0 )
                {
                    I2C_START( _i2cBase );
                }
                else
                {
                    // TXE keeps generating interrupts here after setting
                    // the START bit and before sending data
                    // Simply do nothing here and wait for START sent interrupt.
                }
            }
            // SMBus Block Write - Write datalength as first byte
            else if ( ((_config & Config::SMBus) != 0) && (_frame.DataLength > 2) )
            {
                if ( _dataIndex == 0 )
                {
                    _DEBUG_ASSERT_( _frame.DataLength <= SMBusBlockTransferMaxBytes );
                    I2C_WRITE( _i2cBase, _frame.DataLength );
                }
                else
                {
                    // _dataIndex is offset by 1 as the first byte written (index 0) is the data length
                    I2C_WRITE( _i2cBase, _frame.Data[_dataIndex - 1] );
                }
                _dataIndex++;
            }
            // Write next byte
            else if ( _dataIndex < _frame.DataLength )
            {
                I2C_WRITE( _i2cBase, _frame.Data[_dataIndex++] );
            }
            // Send PEC if needed
            else if ( (_config & Config::EnablePEC) != 0 )
            {
                I2C_PEC_ON( _i2cBase );
            }
            else
            {
            }
        }
        // Send STOP
        else if ( (_i2cBase.SR1 & I2C_SR1_BTF) != 0 )
        {
            // Only send STOP if we haven't set the START bit
            if ( (_i2cBase.CR1 & I2C_CR1_START) == 0 )
            {
                I2C_STOP( _i2cBase );
                _asyncInProgress = false;
                if ( _pwriteCallback != nullptr )
                {
                    (*_pwriteCallback)( true );
                }
                WritesCompleted++;
            }
            else
            {
                // Still waiting for the repeated START condition to be sent
                // BTF generates an interrupt here as we haven't written any more data yet.
            }
        }
        else
        {
            // Nothing to do here, wait for next interrupt
        }
    }
    // I2C in receiver mode
    else
    {
        if ( ((_i2cBase.SR1 & I2C_SR1_RXNE) != 0) &&
             ((_i2cBase.SR1 & I2C_SR1_BTF) == 0) )
        {
            // Check for SMBus Block Read - The first byte is the data length
            if ( ((_config & Config::SMBus) != 0) && (_frame.DataLength > 2) )
            {
                uint8_t data = I2C_READ( _i2cBase );

                // First byte is is the data length
                if ( _dataIndex == 0 )
                {
                    _DEBUG_ASSERT_( _frame.DataLength <= SMBusBlockTransferMaxBytes );

                    if ( _frame.DataLength > data )
                    {
                        // Trying to read more bytes than the slave will send
                        _DEBUG_ASSERT_( false );
                    }
                    else
                    {
                    }
                }
                // Store data in array
                else
                {
                    if ( (_dataIndex - 1) >= _frame.DataCapacity )
                    {
                        // Coding error - we will be trying to index outside the
                        // data array here.
                        _TRACE_ASSERT_( false );
                    }
                    _frame.Data[_dataIndex - 1] = data;
                }

                if ( _dataIndex == (_frame.DataLength - 1) )
                {
                    // Next frame to read is the last
                    // Set ACK low and send STOP (EV7_1)
                    I2C_ACK_OFF( _i2cBase );
                    I2C_STOP( _i2cBase );
                }
                else if ( _dataIndex == _frame.DataLength )
                {
                    // This is the last frame.
                    // Set ACK high again for next time and execute the callback function
                    I2C_ACK_ON( _i2cBase );
                    _asyncInProgress = false;
                    if ( _preadCallback != nullptr )
                    {
                        (*_preadCallback)( _frame.Data, _frame.DataLength );
                    }
                }
                else
                {
                    // Nothing to do here - continue to read next byte.
                }
                _dataIndex++;
            }
            // Regular i2c read
            else
            {
                uint8_t data = I2C_READ( _i2cBase );
                if ( _dataIndex >= _frame.DataCapacity )
                {
                    // Coding error - we will be trying to index outside the data array
                    _TRACE_ASSERT_( false );
                }
                _frame.Data[_dataIndex++] = data;

                if ( _dataIndex == (_frame.DataLength - 1) )
                {
                    // Next frame to read is the last
                    // Set ACK low and send STOP (EV7_1)
                    I2C_ACK_OFF( _i2cBase );
                    I2C_STOP( _i2cBase );
                }
                else if ( _dataIndex == _frame.DataLength )
                {
                    // This is the last byte - execute callback function
                    _asyncInProgress = false;
                    if ( _preadCallback != nullptr )
                    {
                        (*_preadCallback)( _frame.Data, _frame.DataLength );
                    }
                    ReadsCompleted++;
                }
                else
                {
                    // Nothing to do here - continue to read next byte.
                }
            }
        }
        else if ( (_i2cBase.SR1 & I2C_SR1_BTF) != 0 )
        {
            if ( _dataIndex >= _frame.DataCapacity )
            {
                // Coding error - we will be trying to index outside the data array
                _TRACE_ASSERT_( false );
            }
            _frame.Data[_dataIndex++] = I2C_READ( _i2cBase );
        }
        else
        {
            // Nothing to do here, wait for next interrupt
        }
    }
}

/// Error ISR Function.
void STM32F4xxI2CMasterDriver::ErrorIsrFunc( STM32F4xxI2CMasterDriver::Port port )
{
    // Bus error
    if ( (_i2cBase.SR1 & I2C_SR1_BERR) != 0 )
    {
        _i2cBase.SR1 &= ~I2C_SR1_BERR;
    }
    // Arbitration lost
    if ( (_i2cBase.SR1 & I2C_SR1_ARLO) != 0 )
    {
        _i2cBase.SR1 &= ~I2C_SR1_ARLO;
    }
    // Acknowledge failure
    if ( (_i2cBase.SR1 & I2C_SR1_AF) != 0 )
    {
        // Send stop and clear error
        I2C_STOP(_i2cBase);
        _i2cBase.SR1 &= ~I2C_SR1_AF;
    }
    // Overrun/Underrun
    if ( (_i2cBase.SR1 & I2C_SR1_OVR) != 0 )
    {
        _i2cBase.SR1 &= ~I2C_SR1_OVR;
    }
    // PEC Error in reception
    if ( (_i2cBase.SR1 & I2C_SR1_PECERR) != 0 )
    {
        _i2cBase.SR1 &= ~I2C_SR1_PECERR;
    }
    // Timeout or Tlow error
    if ( (_i2cBase.SR1 & I2C_SR1_TIMEOUT) != 0 )
    {
        // Stop is sent automatically by hardware
        _i2cBase.SR1 &= ~I2C_SR1_TIMEOUT;
    }
    // SMBus alert
    if ( (_i2cBase.SR1 & I2C_SR1_SMBALERT) != 0 )
    {
        _i2cBase.SR1 &= ~I2C_SR1_SMBALERT;
    }

    AsynchronousOperationFailed();
}

void STM32F4xxI2CMasterDriver::StartAsynchronousOperation()
{
    _asyncInProgress = true;
    // Assuming the uPDriver exists:
    uPDriver& uP = uPDriver::Instance();
    _asyncStartTickCount = (int16_t)uP.GetTickCount();
}

void STM32F4xxI2CMasterDriver::CancelLongRunningAsynchronousOperation()
{
    if ( _asyncInProgress )
    {
        // Assuming the uPDriver exists:
        uPDriver& uP = uPDriver::Instance();
        // Do a 'signed' calculation to correctly handle the wrapping...
        int16_t asyncTickCount = (int16_t)uP.GetTickCount() - _asyncStartTickCount;
        if ( asyncTickCount >= _AsyncTimeoutTickCount )
        {
            AsynchronousOperationFailed();
        }
    }
}

void STM32F4xxI2CMasterDriver::AsynchronousOperationFailed()
{
    // Execute relevant callback function
    if ( (_mode == Mode::Write) && (_pwriteCallback != nullptr) )
    {
        (*_pwriteCallback)( false );
        WritesFailed++;
    }
    else if ( (_mode == Mode::Read) && (_preadCallback != nullptr) )
    {
        (*_preadCallback)( nullptr, 0 );
        ReadsFailed++;
    }
    else
    {
        // Should only get here if nullptr is passed in for the callback.
        _DEBUG_ASSERT_( false );
    }
    _asyncInProgress = false;
}
