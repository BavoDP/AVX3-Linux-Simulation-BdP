/// Linux implementation of SPI Master Driver.
///

// Includes
#include "HJHAL/Extensions/LinuxSPIMasterDriver.h"

using namespace HamJet::Drivers;

namespace
{
    void RunCallbackThread( void* parg )
    {
        LinuxSPIMasterDriver* pdriver = static_cast<LinuxSPIMasterDriver*>( parg );
        if ( pdriver != nullptr )
        {
            pdriver->CallCallbacks();
        }
    }
}


/// LinuxSPIMasterDriver Constructor
///
LinuxSPIMasterDriver::LinuxSPIMasterDriver( uint16_t port, LinuxSPIDataHandler& dataHandler )
    : SPIMasterDriver(),
    _stopCallbackThread(false), _callbackThreadIsRunning(false),
    _port( port ), _dataHandler( dataHandler ), _pcallback( nullptr ), _returnSuccess( false )
{
    _callCallbackEvent = CreateEvent( nullptr, false, false, nullptr );

    // Start thread for calling callbacks
    DWORD callbackThreadId;
    _callbackThread = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)RunCallbackThread, this, 0, &callbackThreadId );
}

LinuxSPIMasterDriver::~LinuxSPIMasterDriver()
{
    _stopCallbackThread = true;
    while ( _callbackThreadIsRunning )
    {
    }
    CloseHandle( _callbackThread );
    CloseHandle( _callCallbackEvent );
}

void LinuxSPIMasterDriver::Tx( uint32_t data )
{
    // PENDING: because the FT810 emulator does self chip select on pipe
    // message receive. This doesn't work in simulation... :(
    _dataHandler.Tx( _port, (uint8_t*)&data, 4 );
}

uint32_t LinuxSPIMasterDriver::Rx( uint32_t data /*= 0xFFFFFFFF*/, uint16_t delay_usec /*= 0*/ )
{
    Tx( data );

    uint32_t receivedData;
    _dataHandler.Rx( _port, ( uint8_t* )&receivedData, 4 );

    return receivedData;
}

uint32_t LinuxSPIMasterDriver::TxRx( uint32_t data, uint16_t delay_usec /*= 0*/ )
{
    // PENDING: Not implemented
    return 0;
}

bool LinuxSPIMasterDriver::Tx( const uint8_t* pdata, uint32_t ndata,
    HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    if ( _pcallback != nullptr )
    {
        // Fail if a callback is already set - indicates an asynchronous
        // operation is already in process
        return false;
    }
    bool success = _dataHandler.Tx( _port, pdata, ndata );

    _pcallback = pcallback;
    _returnSuccess = success;
    return SetEvent( _callCallbackEvent );
}

bool LinuxSPIMasterDriver::Rx( uint8_t* pdata, uint32_t ndata,
    HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    if ( _pcallback != nullptr )
    {
        // Fail if a callback is already set - indicates an asynchronous
        // operation is already in process
        return false;
    }
    bool success = _dataHandler.Rx( _port, pdata, ndata );

    _pcallback = pcallback;
    _returnSuccess = success;
    return SetEvent( _callCallbackEvent );
}

bool LinuxSPIMasterDriver::TxRx( const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
    HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    if ( _pcallback != nullptr )
    {
        // Fail if a callback is already set - indicates an asynchronous
        // operation is already in process
        return false;
    }
    bool success = ( _dataHandler.Tx( _port, ptxData, ndata ) == ndata );

    if ( success )
    {
        success = ( _dataHandler.Rx( _port, prxData, ndata ) == ndata );
    }

    _pcallback = pcallback;
    _returnSuccess = success;
    return SetEvent( _callCallbackEvent );
}

void LinuxSPIMasterDriver::CallCallbacks()
{
    _callbackThreadIsRunning = true;
    while ( !_stopCallbackThread )
    {
        if ( WaitForSingleObject( _callCallbackEvent, INFINITE ) == WAIT_OBJECT_0 )
        {
            if ( _pcallback != nullptr )
            {
                auto pcallback = _pcallback;
                _pcallback = nullptr;
                ( *pcallback)( _returnSuccess );
            }
        }
    }
    _callbackThreadIsRunning = false;
}
