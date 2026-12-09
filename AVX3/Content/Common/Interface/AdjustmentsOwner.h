/// Base class for managing Adjustments Ownership for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///

#pragma once

// Includes
#include "HamRTime/Patterns/Hermit.h"
#include "HamRTime/Patterns/Steppable.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "NMEA2000Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"

#include "RateLimitedSender.h"

#include "Adjustments.h"

// Defines

// Types
namespace AVX3
{
    // Structure to encapsulate the data which AdjustmentsOwner need for
    // owning ONE Adjustment Record.
    struct AdjustmentsOwnerData
    {
        AdjustmentsOwnerData();
        explicit AdjustmentsOwnerData( AdjustmentsRecordHeader& record ) :
            Initialised( false ),
            RecordPage(),
            AdjustmentSender(),
            ChangedItem(),
            SendCount( 0u ),
            RecordPageNumber( 0u ),
            Record( record )
        {
        };

        bool Initialised;
        HamJet::Protocols::AVX3Protocol::AdjustmentsRecordPage RecordPage;
        RateLimitedSender AdjustmentSender;
        HamJet::Types::AVX3Types::AdjustmentItemID ChangedItem;
        uint8_t SendCount;
        uint8_t RecordPageNumber;
        AdjustmentsRecordHeader& Record;
    };

    /// Base class for managing Adjustments Ownership for the other classes in this Node.
    ///
    /// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
    /// This can be achieved with the use of Steppables, and by selecting valid defaults which are
    /// 'In Range' (as they should be).
    ///
    class AdjustmentsOwner : public Adjustments, HamJet::RTE::Patterns::Hermit<AdjustmentsOwner>
    {
    public:
        static constexpr uint32_t AdjustmentsOwnerDataCapacity = 2;
        using DataVector = HamJet::RTE::Collections::ReferenceVector<AdjustmentsOwnerData, AdjustmentsOwnerDataCapacity>;

        /// @attribute Handler(CommandTick, 100)
        static void Tick();


        // Message Handlers

        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentItem)
        ///
        static bool HandleAdjustmentItemRequest( const HamJet::Protocols::AVX3Protocol::AdjustmentItemParameterPairs& fields,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                 HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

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

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecordStatus)
        ///
        static void HandleAdjustmentsRecordStatus( const HamJet::Protocols::AVX3Protocol::AdjustmentsRecordStatus& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecord)
        ///
        static bool HandleAdjustmentsRecordRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                    HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecord)
        ///
        static void HandleAdjustmentsRecord( const HamJet::Protocols::AVX3Protocol::AdjustmentsRecord& message,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    protected:
        static const uint_fast8_t _SendOnInitCount = 3;
        static const uint_fast8_t _SendOnChangeCount = 3;

        // NOTE that even tho' the interface is all static, this is not quite a static class (due
        // to the virtual functions) - So we don't delete the constructor.
        // BUT we do make it protected as you shouldn't create a instance of this on it's own.
        // Rather it is intended to be inherited by a Highlander or Hermit subclass...
        AdjustmentsOwner() = default;

        /// @see Adjustments::FindItem
        AdjustmentItem* FindItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                                  HamJet::Types::AVX3Types::AdjustmentItemID itemID ) const override;

        /// Return true if we are the master for the given Adjustments Record ID.
        static bool IsMasterForRecord( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID );

        /// Attempt to Increment or Decrement a specific Adjustment Item as a result of User input.
        /// MUST be implemented by inheriting subclasses.
        /// Returns true if the Item was successfully changed.
        virtual bool IncDecItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID, HamJet::Types::AVX3Types::AdjustmentItemID itemID, HamJet::Types::HJTypes::IncDec change ) = 0;

        // Helper functions to do the mandate parts of Inc/Dec'ing of Steppables
        // Here so they're available to ALL Adjustments Owners
        static bool DoIncDec( HamJet::Types::HJTypes::IncDec change, AVX3::AdjustmentItem& item,
                              HamJet::RTE::Patterns::ISteppable<uint8_t>& steppable );
        static bool DoIncDec( HamJet::Types::HJTypes::IncDec change, AVX3::AdjustmentItem& item,
                              HamJet::RTE::Patterns::ISteppable<int8_t>& steppable );

        static void Init( const AdjustmentsOwner::DataVector& data );

        static ErrorNo Load();

        static void ItemChanged( HamJet::Types::HJTypes::IncDec change,
                                 HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                                 HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                                 uint8_t newValue );

        static void SaveAsGeneration( AdjustmentsRecordHeader& record, uint16_t generation );

    private:
        static void UpdatePageToSend();

        // Actual data is defined in the concrete Adjustments Owner implementation
        static DataVector _data;

        static bool RecordIDMatch( const AdjustmentsOwnerData& data, const HamJet::Types::AVX3Types::AdjustmentsRecordID& idToMatch )
        {
            return ( data.Record.RecordID == idToMatch );
        }
    };

}
