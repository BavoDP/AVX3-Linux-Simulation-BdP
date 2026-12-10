/// Base class for managing Adjustments Backup copies for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///

#pragma once

// Includes
#include "ISO11783Comms/PDUBuffer.h"
#include "NMEA2000Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Comms/Requestor.h"

#include "RateLimitedSender.h"

#include "Adjustments.h"


// Defines

// Types
namespace AVX3
{

/// Base class for managing Adjustments Backup copies for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///
class AdjustmentsBackup : public Adjustments, HamJet::RTE::Patterns::Hermit<AdjustmentsBackup>
{
public:
    /// Attempt to increment an Adjustment by sending an 'Increment' request to the Owner.
    /// Returns true if the request was successfully sent.
    static bool IncrementItem( HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                               HamJet::Types::AVX3Types::AdjustmentsRecordID recordID );

    /// Attempt to decrement an Adjustment by sending a 'Decrement' request to the Owner.
    /// Returns true if the request was successfully sent.
    static bool DecrementItem( HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                               HamJet::Types::AVX3Types::AdjustmentsRecordID recordID );

    /// @attribute Handler(CommandTick, 100)
    static void Tick();


    // Message Handlers

    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentItem)
    ///
    static void HandleAdjustmentItem( const HamJet::Protocols::AVX3Protocol::AdjustmentItem& message,
                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecordPage)
    ///
    static void HandleAdjustmentsRecordPage( const HamJet::Protocols::AVX3Protocol::AdjustmentsRecordPage& message,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecord)
    ///
    static void HandleAdjustmentsRecord( const HamJet::Protocols::AVX3Protocol::AdjustmentsRecord& message,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecordStatus)
    ///
    static void HandleAdjustmentsRecordStatus( const HamJet::Protocols::AVX3Protocol::AdjustmentsRecordStatus& message,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// @attribute Handler(GroupFunctionError, Function)
    ///
    static void HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

protected:
    // NOTE that even tho' the interface is all static, this is not quite a static class (due
    // to the virtual functions) - So we don't delete the constructor.
    // BUT we do make it protected as you shouldn't create a instance of this on it's own.
    // Rather it is intended to be inherited by a Highlander or Hermit subclass...
    AdjustmentsBackup() = default;

    /// @see Adjustments::FindItem
    AdjustmentItem* FindItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                              HamJet::Types::AVX3Types::AdjustmentItemID itemID ) const override;


    static void Init( AdjustmentsRecordHeader* const* pprecords, uint_fast8_t nrecords );

    static ErrorNo Load();

private:
    /// Tick period in ms.
    static const uint32_t _TickPeriod = 100;

    /// A record of who the current AdjustmentsOwner 'Master' is.
    /// This is who we will address when we need to request any changes to Adjustments
    struct RecordOwnerData
    {
        HamJet::Types::AVX3Types::AdjustmentsRecordID RecordID;
        HamJet::Comms::Network::NetworkPortReference Network;
        HamJet::Protocols::ISO11783Protocol::Address Address;
        uint8_t CountOut;

        // We will count this out after 3 seconds of no messages (as is standard for slow-rate messages)
        static const uint_fast8_t CountOutTicks = 3000 / _TickPeriod;
        // If we see a valid message on the other Network, we count that as 1 second of not seeing it on the current Network.
        // This means that if we lose one Network only this expires quicker and so we will change over to the good Network quicker.
        static const uint_fast8_t NetworkSwapTickEquivalent = 1000 / _TickPeriod;

        void Reset()
        {
            Network = HamJet::Comms::Network::NoNetwork;
            Address = HamJet::Protocols::ISO11783Protocol::AddressNull;
        }

        void CountDown( uint_fast8_t ticks )
        {
            if ( CountOut > 0 )
            {
                CountOut -= ( CountOut > ticks ) ? ticks
                                                 : CountOut;
                if ( CountOut == 0 )
                {
                    // Expired!
                    Reset();
                }
            }
        }
    };

    static AdjustmentsRecordHeader* FindRecord( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID, uint_fast8_t* pindex = nullptr );
    static bool StartRequestor( HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                                HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                                HamJet::Types::HJTypes::IncDec requestedChange );

    // Actual records are defined in the concrete Adjustments Backup implementation
    static AdjustmentsRecordHeader* const* _pprecords;
    static uint8_t _nrecords;

    static RecordOwnerData* _precordOwnerData;

    static HamJet::Comms::NMEA2000::Requestor _requestor;
    static HamJet::Protocols::AVX3Protocol::AdjustmentItemParameterPairs _fields;
};

}
