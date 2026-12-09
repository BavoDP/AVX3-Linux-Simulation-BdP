/// Base class for managing Adjustments Caching for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///

#pragma once

// Includes
#include "HamRTime/Patterns/Hermit.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"

#include "Adjustments.h"


// Defines

// Types
namespace AVX3
{

/// Base class for managing Adjustments Caching for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///
class AdjustmentsCache : public Adjustments, HamJet::RTE::Patterns::Hermit<AdjustmentsCache>
{
public:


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

protected:
    // NOTE that even tho' the interface is all static, this is not quite a static class (due
    // to the virtual functions in Adjustments) - So we don't delete the constructor.
    // BUT we do make it protected as you shouldn't create a instance of this on it's own.
    // Rather it is intended to be inherited by a Highlander or Hermit subclass...
    AdjustmentsCache() = default;

    /// @see Adjustments::FindItem
    AdjustmentItem* FindItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
            HamJet::Types::AVX3Types::AdjustmentItemID itemID ) const override;


    static void Init( CachedAdjustmentsDataHeader& cacheData );

    static ErrorNo Load();

private:
    // Actual Cache Data is defined in the concrete Adjustments Cache implementation
    static CachedAdjustmentsDataHeader* _pcacheData;

};

}
// namespace AVX3
