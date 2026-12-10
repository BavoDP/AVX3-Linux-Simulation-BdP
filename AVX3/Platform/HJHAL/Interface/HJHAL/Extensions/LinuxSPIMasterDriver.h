/// Linux implementation of SPI Master Driver.
///
#pragma once

// Includes
#include <stdint.h>
#include <thread>
#include <mutex>
#include <condition_variable>

#include "HJHAL/SPIMasterDriver.h"
#include "LinuxSPIDataHandler.h"

// Types
namespace HamJet {
namespace Drivers
{
    /// Interface to the LinuxSPIMasterDriver implementation.
    ///
    class LinuxSPIMasterDriver : public SPIMasterDriver
    {
    public:

        /// LinuxSPIMasterDriver Constructor
        ///
        ///
        LinuxSPIMasterDriver( uint16_t port, LinuxSPIDataHandler& dataHandler );

        ~LinuxSPIMasterDriver();

        /// @see SPIMasterDriver::Tx
        void Tx( uint32_t data ) override;
        /// @see SPIMasterDriver::Rx
        uint32_t Rx( uint32_t data = 0xFFFFFFFF, uint16_t delay_usec = 0 ) override;
        /// @see SPIMasterDriver::TxRx
        uint32_t TxRx( uint32_t data, uint16_t delay_us = 0 ) override;

        /// @see SPIMasterDriver::Tx
        /// Note that the call is actually synchronous, although it may fail if
        /// the underlying transport (e.g. pipe) isn't connected. The callback
        /// is called from a different thread to simulate the behaviour
        /// in embedded code, where it is called from an interrupt.
        ///
        bool Tx( const uint8_t* pdata, uint32_t ndata,
            HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

        /// @see SPIMasterDriver::Rx
        /// Note that the call is actually synchronous, and will BLOCK until
        /// data is available, even if the underlying transport (e.g. pipe)
        /// isn't connected. The callback is called from a different thread to
        /// simulate the behaviour in embedded code, where it is called from an
        /// interrupt.
        /// PENDING - A proper asynchronous Rx would be a useful addition
        ///
        bool Rx( uint8_t* pdata, uint32_t ndata,
            HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

        /// @see SPIMasterDriver::TxRx
        /// Note that the call is actually synchronous, although if the call to
        /// Tx fails (e.g. because the underlying tranpsport isn't connected),
        /// the Rx call will be skipped. The callback is called from a
        /// different thread to simulate the behaviour in embedded code, where
        /// it is called from an interrupt.
        ///
        bool TxRx( const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
            HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

        void RunCallbackThread(void* parg)

    private:
        std::thread _callbackThread;
        std::mutex _callMutex;
        std::condition_variable _callCv;
        bool _callPending = false;   // guarded by _callMutex
        volatile bool _stopCallbackThread;
        volatile bool _callbackThreadIsRunning;

        Config _configs;

        uint16_t _port;
        LinuxSPIDataHandler& _dataHandler;

        HamJet::RTE::Patterns::IFunctor1<void, bool>* _pcallback;
        bool _returnSuccess;

    public:
        void CallCallbacks();
    };

}
}
