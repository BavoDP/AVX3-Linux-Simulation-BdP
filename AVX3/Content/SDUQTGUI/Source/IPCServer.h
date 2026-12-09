/// The IPCServer listens to a Socket and Populates the ViewModels in this GUI.
/// Implements a server listening to the local socket
/// (Linux Domain Socket or Windows Named Pipe)
/// This gets all the comms from the SDU node app.
///
/// This uses the Qt QLocalServer framework to make a connection
/// and receive data.
///
/// @file   IPCServer.h
///

#ifndef __IPC_SERVER_H__
#define __IPC_SERVER_H__

#include "ViewModel.h"
#include "Protocol.h"

#include <QtCore>
#include <QtNetwork>
#include <qlocalserver.h>
#include <qlocalsocket.h>
#include <stdint.h>


namespace AVX3
{
    class IPCServer :QObject
    {
        Q_OBJECT
    public:
        /// Initialise the IPCServer with the name of a pipe or socket to serve.
        ///
        static void Init( QString pipeName );

        /// Register a ViewModel with the IPCServer. When a message is recieved that
        /// matches the ViewModel name given, it will call Populate with the remaining arguments
        ///
        static void RegisterViewModel( const char* pViewModelName, ViewModel* pViewModel );

        public slots:
        /// Event handler for a new server connection
        ///
        void NewServerConnection();
        
        /// Event handler for the socket having data to read
        ///
        void SocketReadReady();

    private:
        struct RegisteredViewModel
        {
            char* pname;
            ViewModel* pViewModel;
        };

        static const uint32_t _BufferSize = 200;

        /// The constructor is private as this is a singleton class
        ///
        IPCServer( QString pipeName );

        /// Handle a message from the pipe. Returns a response string.
        ///
        QString HandleString();

        /// Split a character array into a set of messages
        ///
        char* ParseString( char** pbuffer );

        static IPCServer* _ptheOne;

        QString       _name;
        QLocalServer* _pserver;
        QLocalSocket* _psocket;
        QList<RegisteredViewModel> _registeredViewModels;
        char _buffer[_BufferSize];
        uint32_t _bufferIndex;
    };

} // namespace AVX3

#endif // __IPC_SERVER_H__
