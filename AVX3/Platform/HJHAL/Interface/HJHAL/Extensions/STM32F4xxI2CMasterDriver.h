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

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/I2CMasterDriver.h"
#include "HJHAL/uPDriver.h"

#include "HamRTime/Threading/AutoLock.h"


// Types

namespace HamJet::Drivers
{
/// Interface to the I2C Master implementation.
///
class STM32F4xxI2CMasterDriver : public I2CMasterDriver
{
public:

    enum class Port : uint32_t
    {
        I2C1 = 0x40005400,
        I2C2 = 0x40005800,
        I2C3 = 0x40005C00
    };

    enum class Mode : uint8_t
    {
        Write = 0,
        Read
    };

    /// STM32F4xxI2CMasterDriver Constructor
    ///
    /// @param port     I2C peripheral to use
    /// @param bitRate  Bit rate of the data
    /// @param config   Configuration for all transfers on this port
    /// @param multiMasterEnabled   Enables Multi-Master support
    ///
    explicit STM32F4xxI2CMasterDriver( enum Port port,
                                       uint32_t bitRate =I2CMasterDriver::BitRate::DefaultBitRate,
                                       I2CMasterDriver::Config config =I2CMasterDriver::Config::DefaultConfig,
                                       bool multiMasterEnabled =false );

    /// Blocking Write/Read
    bool Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata ) override;
    bool Read( uint16_t address, uint32_t command, uint32_t ncommand, uint8_t* pdata, uint32_t ndata ) override;

    /// Asynchronous Write/Read
    bool Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;
    bool Read( uint16_t address, uint32_t command, uint32_t ncommand, uint32_t ndata,
               HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* pcallback ) override;

private:
    static const uint32_t TotalNumOfPorts = 3;

    static const uint32_t _InterruptPrePriority = 0;
    static const uint32_t _InterruptSubPriority = 0;

    /// Number of errors in a row before attempting recovery
    static const uint32_t _ErrorCountBeforeRecovery = 3;

    /// Number of ticks before we cancel an Asynchronous operation when starting a Blocking one.
    /// Most operations take on the order of 2-3ms at most.
    /// Set to 5ms
    static_assert( uPDriver::TickFrequency == 1'000'000, "Assumes 1us per Tick" );
    static const int16_t _AsyncTimeoutTickCount = 5000;

    static const bool _Trace = false;

    struct I2CRegisters& _i2cBase;
    Port _port;
    /// Selected Bit-Rate. Held here as it's needed each time we Reset the I2C.
    uint32_t _bitRate;
    /// Selected Configuration. Held here as it's needed on each transaction.
    Config _config;
    /// Mask for checking for SCL activity when determining if the Bus is BUSY or not
    // PENDING: We should take a reference to the ExternalInterruptDriver and add the ability to do "callback-less"
    // or "notify-only" interrupts, rather than splitting the handling and risking making a hard to catch mistake.
    // http://hamctl/trac/ticket/7428
    uint16_t _sclEXTIMask;

    HamJet::RTE::Threading::Mutex _i2cBusMutex;

    /// How many times in a row have we had errors
    uint32_t _errorCount;

    /// Reset & Initialise the I2C peripheral.
    void Reset() const;
    /// Attempt to recover the I2C Bus from a Slave that is holding the SDA line
    /// low waiting for more Clocks.
    bool Recover() const;
    /// Handle failure in a Read or Write. Decides on the most appropriate course of
    /// action depending on the status registers.
    void HandleFailure();

    /// Wait for a particular bit or mask to be set/clear in I2C Device SRx register.
    static bool WaitForStatus( volatile uint32_t& statusReg, uint16_t status, uint16_t mask =0 );

    void EnableInterrupts();
    void DisableInterrupts();

    /// Start an Asynchronous operation.
    /// Sets up the InProgress and StartTickCount variables common to
    /// both read and write operations.
    ///
    void StartAsynchronousOperation();

    /// In the event of Mux switchover, an Async operation may fail silently.
    /// If we don't cancel it after a timeout, it will prevent blocking operations
    /// indefinitely.
    ///
    void CancelLongRunningAsynchronousOperation();

    /// End the Asynchronous Operation and fire the relevant callbacks.
    ///
    void AsynchronousOperationFailed();

    I2CFrame _frame;
    uint8_t _dataIndex;
    uint8_t _commandIndex;
    Mode _mode;
    bool _asyncInProgress;
    int16_t _asyncStartTickCount;
    const bool _MultiMasterEnabled;
    static constexpr uint32_t _StatusCountOut = 2000;

    HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* _preadCallback;
    HamJet::RTE::Patterns::IFunctor1<void, bool>* _pwriteCallback;

public:
    // These members are public only for access from ISRs.

    /// Instance-specific IRQ handlers.
    /// Virtual so they can be over-ridden by STM32F4xx I2C Driver sub-classes.
    virtual void EventIsrFunc( STM32F4xxI2CMasterDriver::Port port );
    virtual void ErrorIsrFunc( STM32F4xxI2CMasterDriver::Port port );

    /// Store a pointer to this object statically for access from the ISRs.
    static STM32F4xxI2CMasterDriver* pI2C1;
    static STM32F4xxI2CMasterDriver* pI2C2;
    static STM32F4xxI2CMasterDriver* pI2C3;

};

}
// namespace HamJet::Drivers
