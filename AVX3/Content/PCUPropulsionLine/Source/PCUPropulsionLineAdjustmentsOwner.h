/// Manages the Adjustments Ownership for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///

#pragma once

// Includes
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Patterns/Steppable.h"
#include "HJTypes/Types.h"

#include "AdjustmentsOwner.h"


// Defines

// Types
namespace AVX3
{

    /// Manages the Adjustments Ownership for the other classes in this Node.
    ///
    /// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
    /// This can be achieved with the use of Steppables, and by selecting valid defaults which are
    /// 'In Range' (as they should be).
    ///
    class PCUPropulsionLineAdjustmentsOwner : public AdjustmentsOwner, public HamJet::RTE::Patterns::Highlander<PCUPropulsionLineAdjustmentsOwner>
    {
    public:
        static void Init();

        static void Load();

    private:
        // NOTE that even tho' the interface is all static, this is not quite a static class (due
        // to the virtual functions) - So we don't delete the constructor.
        // BUT we do make it private as it is intended to only be called by the Init() function.
        PCUPropulsionLineAdjustmentsOwner() = default;

        /// Overridden so we can udpate our Steppable's and keep them in-sync with the Adjustment
        /// Record.
        /// @see Adjustments::SyncItem
        bool SyncItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                       HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t value ) override;

        /// @see AdjustmentsOwner::IncDecItem
        bool IncDecItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                         HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                         HamJet::Types::HJTypes::IncDec change ) override;
    };

}
