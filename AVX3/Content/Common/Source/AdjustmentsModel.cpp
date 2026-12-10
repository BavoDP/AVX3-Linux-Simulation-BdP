/// A model of the Adjustments subsystem for the GUI.
/// The actual instantiation is left up to the AdjustmentMenuScreen.
///
/// @file   AdjustmentsModel.h
/// @date   13/11/2018
///

// Includes
#include "AdjustmentsModel.h"
#include "HJTypes/Types.h"

// Defines & Macros
using namespace HamJet::Types::HJTypes;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace AVX3 {
namespace AdjustmentsModel
{
    // AdjustmentType Overrides:
    template<>
    AdjustmentViewType Adjustment<HamJet::Types::HJTypes::PercentageShort>::AdjustmentType()
    {
        // Only Default or Vertical are valid here:
        switch ( _subType )
        {
        case SubType::Default:
        case SubType::Vertical:
            return AdjustmentViewType::Vertical;
        case SubType::Horizontal:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    AdjustmentViewType Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar>::AdjustmentType()
    {
        // Either Horizontal or Vertical must be specified
        switch ( _subType )
        {
        case SubType::Horizontal:
            return  AdjustmentViewType::BipolarHorizontal;
        case SubType::Vertical:
            return AdjustmentViewType::BipolarVertical;
        case SubType::Default:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    AdjustmentViewType Adjustment<bool>::AdjustmentType()
    {
        // Only Default is valid here:
        switch ( _subType )
        {
        case SubType::Default:
            return AdjustmentViewType::EnableDisable;
        case SubType::Vertical:
        case SubType::Horizontal:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    AdjustmentViewType Adjustment<uint8_t>::AdjustmentType()
    {
        // Only Default is valid here:
        switch ( _subType )
        {
        case SubType::Default:
            return AdjustmentViewType::Integer;
        case SubType::Vertical:
        case SubType::Horizontal:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

}
}
