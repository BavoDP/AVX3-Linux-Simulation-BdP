/// A DataHandler for Linux which uses a Pipe to send and receive Pipe Messages, and a list
/// of specific DataHandlers to notify of received Pipe Messages.
///
/// This is intended to multiplex several specific DataHandlers onto ONE Pipe with ONE Reactor
/// and ONE Thread for the Reactor.
///

#pragma once

// Includes
#include <stdint.h>
#include <thread>

#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Collections/Vector.h"
#include "LinuxFormattedPipeDriver.h"
#include "HJHAL/Extensions/LinuxIOHWDataHandler.h"
#include "HamRTime/Extensions/Blocking/LinuxReactor.h"


// Defines

// Types
namespace HamJet {
namespace Drivers
{

class LinuxIOHWDataHandler : public HamJet::RTE::Comms::DataHandler
{
public:
    LinuxIOHWDataHandler( const char* ppipeName, HamJet::RTE::Blocking::ISettable& upEvent );
    virtual ~LinuxIOHWDataHandler();

    /// @see DataHandler::Dispatch()
    ///
    bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

    /// @see    DataHandler::Connected()
    ///
    void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override;

    HamJet::RTE::Comms::ClientPipe& Pipe() const { return *_ppipe; }

    void Register( HamJet::RTE::Comms::DataHandler& dataHandler )
    {
        _dataHandlers.Add( dataHandler );
    }

private:
    // PENDING: Arbitrary maximum number of DataHandlers
    static constexpr uint32_t _MaximumHWDataHandlers = 100;
    HamJet::RTE::Comms::ClientPipe* _ppipe;
    HamJet::RTE::Collections::ReferenceVector<HamJet::RTE::Comms::DataHandler, _MaximumHWDataHandlers> _dataHandlers;

    HamJet::RTE::Blocking::Reactor _reactor;
    bool _notConnected;

    std::thread _reactorThread;

};

}
}
