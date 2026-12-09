///
/// Defines an ISO11783 CAN frame.
///

#pragma once

// Includes
#include <stdint.h>
#include "BaseProtocol/CANFrame.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"

// Defines & Macros

namespace HamJet::Protocols::ISO11783Protocol
{
    // Types

    /// A single ISO11783-protocol CAN Frame
    /// ISO11783 splits the 29 bit Identifier of an extended CAN frame into Source, Destination, PGN and
    /// Priority fields (with PGN being encoded into data pages) (see the Mask and Offsets at bottom of file)
    /// This class provides getter and setter functions for the base CANFrame relevant to ISO11783 Protocol fields.
    /// The SetXxx() methods use the BaseProtocol::CANFrame::SetExtendedIdentifier() method to ensure the
    /// msb of the Identity field is cleared, and we Debug Assert for any getter calls that are attempting
    /// to extract a ISO11783 field from a Standard (11bit) identifier
    ///
    struct CANFrame : public HamJet::Protocols::BaseProtocol::CANFrame
    {
        /// Create a new, empty CAN frame
        ///
        CANFrame() = default;

        /// Create a new CAN frame with the specified Identifier fields
        ///
        CANFrame(HamJet::Protocols::ISO11783Protocol::Priority priority,
                 uint32_t pgn,
                 HamJet::Protocols::ISO11783Protocol::Address destination,
                 HamJet::Protocols::ISO11783Protocol::Address source)
        {
            SetPriority(priority);
            SetPGN(pgn);
            SetDestination(destination);
            SetSource(source);
        }


        /// Helper functions that set/extract the ISO11783 Priority from the Identifier.
        void SetPriority( enum HamJet::Protocols::ISO11783Protocol::Priority priority )
        {
            SetExtendedIdentifier( ( Identifier() & ~PriorityMask ) | ( ( priority << PriorityOffset ) & PriorityMask ) );
        }
        enum HamJet::Protocols::ISO11783Protocol::Priority Priority() const
        {
            // Priority only valid for Extended (ISO11783) frames
            _DEBUG_ASSERT_( !IsStandardIdentifier() );
            return static_cast<enum Priority>(( Identifier() & PriorityMask ) >> PriorityOffset);
        }

        /// Helper functions that set/extract the ISO11783 PGN from the Identifier.
        void SetPGN( uint32_t pgn )
        {
            SetExtendedIdentifier( ( Identifier() & ~PGNMask ) | ( ( pgn << PGNOffset ) & PGNMask ) );
        }
        uint32_t PGN() const
        {
            // PGN() only valid for Extended (ISO11783) frames
            _DEBUG_ASSERT_( !IsStandardIdentifier() );

            // Assume PDU2 - extract the entire PGN from the identifier
            uint32_t pgn = ( ( Identifier() & PGNMask ) >> PGNOffset );

            // Check for PDU1 format
            if ( ( ( Identifier() & PFMask ) >> PFOffset ) <= PFLastPDU1 )
            {
                // It's a PDU1 - mask off the destination address and extract the PGN
                pgn = ( ( ( Identifier() & ~PSMask ) & PGNMask ) >> PGNOffset );
            }

            return pgn;
        }

        /// Helper functions that set/extract the ISO11783 Destination Address from the Identifier.
        /// Note that PDU2 messages will return '255' (AddressGlobal).
        void SetDestination( HamJet::Protocols::ISO11783Protocol::Address address )
        {
            uint32_t pduFormat = ( Identifier() & PFMask) >> PFOffset;

            if (pduFormat <= PFLastPDU1)
            {
                SetExtendedIdentifier( ( Identifier() & ~PSMask ) | ( ( address << PSOffset ) & PSMask ) );
            }
        }
        HamJet::Protocols::ISO11783Protocol::Address Destination() const
        {
            // Destination() only valid for Extended (ISO11783) frames
            _DEBUG_ASSERT_( !IsStandardIdentifier() );

            // By default assume PDU2 - no Destination Address - destination is the Broadcast address
            Address destination = Address::AddressGlobal;

            // Check for PDU1 format
            uint32_t pduFormat = ( Identifier() & PFMask) >> PFOffset;

            if (pduFormat <= PFLastPDU1)
            {
                // It's a PDU1 - extract the destination address from the identifier
                destination = static_cast<Address>( ( Identifier() & PSMask ) >> PSOffset );
            }

            return destination;
        }

        /// Helper functions that set/extract the ISO11783 Source Address from the Identifier.
        void SetSource( HamJet::Protocols::ISO11783Protocol::Address address )
        {
            SetExtendedIdentifier( ( Identifier() & ~SourceMask ) | ( ( address << SourceOffset ) & SourceMask ) );
        }
        HamJet::Protocols::ISO11783Protocol::Address Source() const
        {
            // Source() only valid for Extended (ISO11783) frames
            _DEBUG_ASSERT_( !IsStandardIdentifier() );

            return static_cast<Address>( ( Identifier() & SourceMask ) >> SourceOffset );
        }

        /// Helper function that extracts the ISO11783 "Data Page" bit from the Identifier.
        /// The Data Page is set with the SetPGN() helper function.
        uint8_t DataPage() const
        {
            // DataPage() only valid for Extended (ISO11783) frames
            _DEBUG_ASSERT_( !IsStandardIdentifier() );

            return (uint8_t)(( Identifier() & DPMask) >> DPOffset);
        }

        /// Helper function that extracts the ISO11783 "R1" bit from the Identifier.
        /// The R1 bit is set with the SetPGN() helper function.
        /// PENDING:(WLF:) The 'R1' bit has been re-named to 'Extended Data Page' in a
        /// later version of the ISO11783 spec. We should update...
        uint8_t R1() const
        {
            // R1() only valid for Extended (ISO11783) frames
            _DEBUG_ASSERT_( !IsStandardIdentifier() );

            return (uint8_t)(( Identifier() & R1Mask) >> R1Offset);
        }

        static constexpr bool IsPDU2( uint32_t pgn )
        {
            // PDU2 only valid for Extended (ISO11783) frames
            if ( !IsStandardIdentifier( pgn) )
            {
                return (((pgn << CANFrame::PGNOffset) & CANFrame::PFMask) >> CANFrame::PFOffset) > CANFrame::PFLastPDU1;
            }
            return false;
        }

        /// Public constants that can be used for decoding/encoding Arbitrators
        ///
        static const uint32_t PriorityOffset = 26;
        static const uint32_t PriorityMask = ( 0x00000007 << PriorityOffset );
        static const uint32_t R1Offset = 25;
        static const uint32_t R1Mask = ( 0x00000001 << R1Offset );
        static const uint32_t DPOffset = 24;
        static const uint32_t DPMask = ( 0x00000001 << DPOffset );
        static const uint32_t PFOffset = 16;
        static const uint32_t PFMask = ( 0x000000FF << PFOffset );
        static const uint32_t PSOffset = 8;
        static const uint32_t PSMask = ( 0x000000FF << PSOffset );
        // PGN = R1 + DP + PF + PS
        static const uint32_t PGNOffset = PSOffset;
        static const uint32_t PGNMask = ( 0x0003FFFF << PGNOffset );
        static const uint32_t SourceOffset = 0;
        static const uint32_t SourceMask = ( 0x000000FF << SourceOffset );

        static const uint32_t PGNR1Mask = ( 0x00000001 << ( R1Offset - PGNOffset ) );
        static const uint32_t PGNDPMask = ( 0x00000001 << ( DPOffset - PGNOffset ) );
        static const uint32_t PGNPFMask = ( 0x000000FF << ( PFOffset - PGNOffset ) );
        static const uint32_t PGNPSMask = ( 0x000000FF << ( PSOffset - PGNOffset ) );

        static const uint32_t FirstPDU2 = 0xF000;
        static const uint32_t LastPDU1 = 0xEFFF;

        static const uint32_t PFFirstPDU2 = 0xF0;
        static const uint32_t PFLastPDU1 = 0xEF;
    };

}


