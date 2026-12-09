/// The Support Operation to load the applet immage for CRC
/// checking and programming.
/// Note that in the event that a message is dropped or an incorrect CRC is supplied as a response, it will continue retrying
/// from the last valid point indefinitely. It is up to the user to put a sensible timeout on programming overall.
///

#pragma once

// Includes
#include "Applet.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJProtocol/Protocol.h"
#include "HamRTime/Utilities/WrapCounter.h"
#include "HJDataUtilities/Packer.h"
#include "HJNetworkComms/NetworkPort.h"

// Types
namespace AVX3
{
    class AppletRunner
    {
    public:
        /// Set the network so applet runner sends data to this network only
        ///
        static void SetNetwork( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Get whether the response is the one we were waiting for
        ///
        static bool IsExpectedResponse( uint8_t responseSequenceNumber );

        /// Setup applet runner to load the applet into the nodes ram with
        /// the associated extra information
        /// NOTE for the CRC applet the Image information will be null
        ///
        static bool Setup( Applet::AppletType appletType, HamJet::Types::HJTypes::uPType nodeuPType,
                           uint8_t* pextraInfo, uint8_t* pdataImage, uint32_t imageOffset,
                           uint32_t imagesize, uint16_t writeSize );

        /// Start sending the applet and image
        /// If slow is true, the program data will be sent at slow rate.
        ///
        static void RunApplet(bool slow = false);

        /// Check the CRC of the data sent in the boot write messages up to this point.
        /// If the CRC is correct and there's no more data to send,
        /// it will automatically send CommandGo to the Node.
        /// If the CRC is correct and there is more data to send,
        /// it will automatically send CommandStartWrite to the Node and await the
        /// next call to ProgramApp.
        /// If the CRC is incorrect, it will roll back to the last known good state,
        /// and send CommandStartWrite to retry.
        ///
        static void HandleMessageCRC( uint32_t receivedCRC );

        /// Reset the state of the applet.
        ///
        static void Reset();

        /// Period command tick, if there is still more data to be sent then
        /// start processing next chunk.
        /// When programming the local SDU console node, we need to send the data
        /// at a slower rate as the USART rx buffer in the SDUmainBootloader can't
        /// handle the incoming messages at the fast rate.
        ///
        /// @attribute Handler(CommandTick, 1)
        ///
        static void Tick();

        // Slow rate is the Tick() rate times this slow factor.
        // This is limited by the SDUmainBootloader UART RX buffer size.
        //
        static constexpr uint32_t SlowFactor = 15;

    private:

        static HamJet::Comms::Network::NetworkPortReference _network;

        /// Limiting the maximum amount of boot write command messages sent
        /// at once so as not to overload other nodes buffers and to make sure
        /// we don't go too long before noticing messages were dropped
        static constexpr uint_fast8_t _MaximumMessagesPerBurst = 32;

        /// This is also defined in SoftwareComapatibilityChecker
        /// PENDING: Move the boot message handle to seperate class
        static constexpr uint8_t _MaxSequenceNumber = 255;

        static Applet _applet;

        enum class State
        {
            NotInitialised,
            AwaitingStarted,
            Running,
            AwaitingCRC,
            AwaitingDone
        };
        static State _state;

        // Give a Node 2.4s to respond before retrying.
        // This may seem quite generous, but note that if this number is too small, the Node will never be able to catch up.
        // It will respond to the command once it is done, but we'll have since retried and we'll ignore it.
        // It has been observed that CommandGo may take around 800ms, so triple it to be extra safe.
        // This will only present a performance loss in the case where it's actually failed, which is hopefully rare.
        // At the very least, it's better than waiting for the Programmer's timeout.
        static constexpr uint32_t _WaitForResponseTimeInMs = 2400;
        static HamJet::RTE::Timing::ExpiryTimer _expectedResponseTimer;
        static uint8_t _expectedResponseSequenceNumber;

        static bool _runSlow;

        static HamJet::RTE::Utilities::WrapCounter<uint8_t> _messageSequence;
        static uint32_t _messagesSentPerBurst;

        /// Send the next boot message of applet/image data
        /// Return true if message is successfully sent, otherwise False
        ///
        static bool ProgramApp();

        /// Send Boot message to start write process.
        /// In response, the Node will send back ResponseStarted.
        /// It is the responsibility of the user to then call RunApplet on us to
        /// kick us into gear to Program the App on Tick.
        ///
        static void SendStartWriteMessage();

        /// Send Boot message to get the CRC.
        /// In response, the Node will send back ResponseCRC.
        /// It is the responsibility of the user to then call HandleCRC with the response
        /// to cause us to proceed or retry.
        ///
        static void SendGetCRCMessage();

        /// Send Boot message to finalise the write.
        /// In response, the Node will send back ResponseDone.
        /// It is the responsibility of the user to then call Setup or Reset to either
        /// start running the next Applet, or to finish.
        ///
        static void SendGoMessage();

        /// Package up the Image to send in boot message
        /// Automatically increments the Image's BytesWaitingToBeSent.
        /// Will safely set 0 in the case that the Image contains no data to send.
        ///
        static void PackProgramData( HamJet::Data::Utilities::Packer& packer, Image& image );
    };
}
