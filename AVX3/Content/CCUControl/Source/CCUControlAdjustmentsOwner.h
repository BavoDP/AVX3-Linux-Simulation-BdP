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
#include "JetControlAdjustments.h"
#include "VesselControlAdjustments.h"
#include "PropulsionControlAdjustments.h"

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
class CCUControlAdjustmentsOwner : public AdjustmentsOwner, public HamJet::RTE::Patterns::Highlander<CCUControlAdjustmentsOwner>
{
public:
    static void Init();

    static void Load();


    // Accessor methods for Adjustments - All values are guaranteed to be 'In Range'
    // Even tho' these are short (maybe one-line) functions, we still put them in the .cpp file
    // so that they can be mocked by Unit Tests (and we mock them mercilessly!)


    /// Attempt to Increment or Decrement the ThreeAxisGain Adjustment.
    /// This one is specifically public as it is done by MouseBoat Button Handling.
    static bool IncDecThreeAxisGain( HamJet::Types::HJTypes::IncDec change );

    /// Attempt to Increment or Decrement an Area Illumination Level Adjustment.
    /// This one is specifically public as it is done by Operator HMI Input Handling.
    /// It will automagically change the correct value WRT Night Vision Mode.
    static bool IncDecAreaIllumination( uint_fast8_t areaIndex, HamJet::Types::HJTypes::IncDec change );

    /// Check all the CCUControl Adjustments are valid and consistent with Parameters, Node Record, etc.
    /// Should be called when ALL relevant configuration has been loaded and initialised; and again if
    /// any relevant things change (such as Parameters).
    ///
    static void CheckAdjustments();

private:
    // NOTE that even tho' the interface is all static, this is not quite a static class (due
    // to the virtual functions) - So we don't delete the constructor.
    // BUT we do make it private as it is intended to only be called by the Init() function.
    CCUControlAdjustmentsOwner() = default;

    /// Overridden so we can update our Steppable's and keep them in-sync with the Adjustment
    /// Record.
    /// @see Adjustments::SyncItem
    bool SyncItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                   HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t value ) override;

    /// @see AdjustmentsOwner::IncDecItem
    bool IncDecItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                     HamJet::Types::AVX3Types::AdjustmentItemID itemID, HamJet::Types::HJTypes::IncDec change ) override;

};

}
