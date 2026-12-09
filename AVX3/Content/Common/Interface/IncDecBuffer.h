/// A class to provide buffering of Inc/Dec values before they are sent on the wire.
/// Attempts to improve behaviour on the wire, avoiding dropped Inc/Dec demands under
/// poor or unlucky network conditions, by buffering values until they are sent successfully.
///
/// @file   IncDecBuffer.h
/// @date   18/12/2018
///

#ifndef __INCDECBUFFER_H__
#define __INCDECBUFFER_H__

// Includes
#include "HJTypes/Types.h"

// Types
namespace AVX3
{
    class IncDecBuffer
    {
    public:
        /// Construct a buffer for Inc/Dec values.
        ///
        IncDecBuffer();

        /// Get the current value from the buffer.
        ///
        HamJet::Types::HJTypes::IncDec Value() const;

        /// Set the value.
        /// Will not take immediate effect, but will be buffered
        /// in FIFO order. 
        /// Duplicate sets of the same value in a row will be discarded.
        ///
        void SetValue( HamJet::Types::HJTypes::IncDec value );

        /// Get whether the current Value is a new urgent change.
        /// It it recommended to send immediately when there is an
        /// urgent change to synchronise the sender with the first 
        /// value change to minimise lag.
        ///
        bool HasUrgentChangeToSend() const;

        /// Get whether there are any changes in the buffer to send.
        /// It is recommended to send as quickly as possible while there
        /// are changes to send, to avoid overflowing the buffer and
        /// minimise lag.
        ///
        bool HasChangeToSend() const;

        /// Register that a value was sent successfully.
        /// If a value has been sent enough times, this will cause
        /// the Value to change to the next one in the buffer.
        ///
        void RegisterSent();

    private:
        // The higher the required send count the less likely it is that an Inc or a Dec will be dropped,
        // however the more lag will be introduced between successive presses (but not the first).
        // With a 100ms Send Rate, and a 10ms Poll for Immediate sends, the worst case duration for a 
        // single value (from SetValue to the next HasUrgentChangeToSend or !HasChangeToSend) will be:
        // D = (100 * ( _RequiredSendCount - 1 ) ) + 10
        // and the total time for N different values to be sent is T = D * N
        //
        // Therefore given:
        // SetValue(Inc); SetValue(Dec);
        // The Delay between 
        // HasUrgentChangeToSend() && Value() == Inc, and
        // HasUrgentChangeToSend() && Value() == Dec
        // will be at worst 110ms with _RequiredSendCount = 2, and 210ms with _RequiredSendCount = 3.
        //
        // The worst (slowest) case is however:
        // SetValue(Inc); SetValue(None); SetValue(Inc);
        // as the None must also be sent for the reciever to correctly interpret it as two presses.
        // In which case the delay between the first HasUrgentChangeToSend() && Value() == Inc
        // and the second will be at worst 220ms with _RequiredSendCount = 2, and 420ms with _RequiredSendCount = 3.
        // From experience 220ms is short enough to be not noticeable, while 420ms is very noticeable.
        // Therefore this is tuned for 2 sends.
        static constexpr uint8_t _RequiredSendCount = 2;
        // A buffer size of 5 handles up to 3 successive Inc/Dec (with Nones between)
        // or 5 back to back Inc/Decs, within D above (110ms).
        // To clear a full buffer will take 550ms.
        // In this case it will send 11 messages (including the terminating Urgent None) in this time
        // which is on average twice the 1/100ms rate, but is really alternating sends with 100ms and 10ms delays.
        static constexpr uint32_t _BufferSize = 5;
        
        uint8_t _remainingSendCount;
        uint8_t _writeIndex;
        HamJet::Types::HJTypes::IncDec _buffer[_BufferSize];

        void AdvanceBufferIfPossible();
       
    };
} // namespace AVX3

// Global data

// Macros

// Functions

#endif // __INCDECBUFFER_H__

