/// A helper class for the Applet Runner.
/// Models a uPRAMApplet Image we have loaded from a file, plus all the extra data,
/// such as the Data Image to program.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Utilities/CRC32STM.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    /// A block of data, usually loaded from a file.
    /// Contains all the state required to stream this Image via the AppletRunner.
    ///
    struct Image
    {
        /// The Default state of an image is to have no data
        ///
        Image();

        /// An Image that has a pointer to some image data and a size.
        ///
        Image( uint8_t* pdata, uint32_t size );

        /// Some Images are written piece-wise based on the amount that can be written at a time.
        /// Starting from a set offset into the data means that the write can continue, or be started
        /// at an arbitrary point.
        ///
        void StartWritingFrom( uint32_t offset );

        /// The total size of this Image. Note that this may be a lot larger that the WriteSize the Applet supports.
        ///
        uint32_t Size() const { return _size; }

        /// This should be checked before accessing the RemainingBytes or DataToSend.
        ///
        bool HasDataToSend() const;

        /// The count of remaining bytes to send. Note that this may be a lot larger that the WriteSize the Applet supports.
        ///
        uint32_t RemainingBytes() const { return _size - _bytesSent - _offset; }

        /// A pointer to the next block of data to pack. How much to pack at a time and making sure not to exceed the
        /// RemaingingBytes is up to the user.
        ///
        const uint8_t* DataToPack() const { return &( _pdata[_offset + _bytesSent] ); }

        /// Confirm that some bytes have been packed and are waiting to be sent.
        /// This is neccessary as it is possible for bytes to be packed,
        /// but for the send to eventually fail.
        ///
        void ConfirmPacked( uint16_t byteCount );

        /// Get the count of bytes that are currently waiting to be sent.
        ///
        uint16_t BytesWaitingToBeSent() const { return _bytesWaitingToBeSent; }

        /// Confirm that the bytes that have been waiting have been sent.
        ///
        void ConfirmSent();

        /// The total count of bytes sent.
        /// Excludes any offset given by the StartWritingFrom offset.
        ///
        uint16_t BytesSent() const { return _bytesSent; }

        /// Add all of the bytes that have been sent to a CRC.
        ///
        void AddToCRC( HamJet::RTE::Utilities::CRC32STM& crc ) const;

        /// Once the CRC comes back from the Node we're running the Applet on,
        /// this function can be used to confirm that all of the bytes we've sent
        /// so far have been received successfully.
        ///
        void ConfirmKnownGood();

        /// In the case that the CRC does not match, this function can be used
        /// to roll back to the last known good bytes, so that it can retry.
        ///
        void RollBackToLastKnownGood();

    private:
        uint8_t* _pdata;
        uint32_t _size;
        uint32_t _offset;
        uint16_t _bytesSent;
        uint16_t _knownGoodBytesSent;
        uint16_t _bytesWaitingToBeSent;
    };

    // A struct that encapsulates everything we need to load and run the applet.
    // Contains the setup data for the Applet, the three images we need to stream to the Node,
    // and the write size we can use.
    struct Applet
    {
        static constexpr uint_fast8_t ExtraProgrammingInfoLength = 8;
        enum class AppletType
        {
            Unknown,
            CRC,
            EraseAndProgram,
        };

        AppletType Type = AppletType::Unknown;
        HamJet::Types::HJTypes::uPType NodeuPType = HamJet::Types::HJTypes::uPType::Unknown;
        Image AppletImage;
        Image ExtraInfoImage;
        Image DataImage;

        /// Set up the Applet data structure for a new Applet.
        /// Returns whether the Applet is ready to go.
        ///
        bool Setup( AppletType appletType, HamJet::Types::HJTypes::uPType nodeuPType, uint8_t* pextraInfo,
                    uint8_t* pdataImage, uint32_t imageSize, uint16_t writeSize );

        /// Set the Write Size of the Applet. This is the amount of Image Data that can be written in one go.
        ///
        void SetWriteSize( uint16_t writeSize );

        /// Get whether the Applet is Ready to run (ie has been Set Up properly)
        ///
        bool IsReady() const;

        /// Get the number of bytes the Bootloader and Applet can handle being written in one go.
        /// This is the sum of the Applet, the Extra Info, and as much of the Data Image
        /// that we are allowed to write in one go.
        /// If the size is too large, returns 0.
        ///
        uint16_t TotalWriteSize() const;

        /// Get how many bytes have been sent
        ///
        uint16_t BytesSent() const;

        /// Get how many bytes have just been packed and are waiting to be sent
        ///
        uint16_t BytesWaitingToBeSent() const;

        /// Get how many bytes are remaining to be sent
        ///
        uint16_t RemainingBytes() const;

        /// Get the CRC of all the bytes we have sent since the last Reset.
        ///
        uint32_t GetCRCOfBytesSent() const;

    private:
        static constexpr auto& _STM32F3XXCRC = "CRC-STM32F3xx.bin";
        static constexpr auto& _STM32F4XXCRC = "CRC-STM32F4xx.bin";
        static constexpr auto& _STM32F3XXProgram = "EraseAndProgram-STM32F3xx.bin";
        static constexpr auto& _STM32F4XXProgram = "EraseAndProgram-STM32F4xx.bin";
        /// 600 is larger than all the current applet images so should fit,
        /// limiting this value as don't want to use too much space
        static constexpr uint_fast16_t _MaximumAppletImageSize = 600;

        uint16_t CalculateTotalWriteSize() const;

        /// Find the file name for the applet
        ///
        const char* FindAppletFileName() const;

        /// Load the Applet into RAM
        ///
        bool LoadApplet( const char* pfilename );

        // The write size the Applet can handle
        uint16_t _writeSize = 0;
        // The total we can write in one go, which is the writeSize + the size of the Applet and Extra Info.
        uint16_t _totalWriteSize = 0;

    };
}
