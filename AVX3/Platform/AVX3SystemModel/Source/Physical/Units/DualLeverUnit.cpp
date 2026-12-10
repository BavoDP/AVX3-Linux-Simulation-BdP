/// A DualLeverUnit in the System Model
///
/// @file DualLeverUnit.cpp
/// @date 18/11/2016
///

// Includes
#include "AVX3SystemModel/Physical/Units/DualLeverUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    ControlStation* DualLeverUnit::ControlStation() const
    {
        if ( _pdualInput != nullptr )
        {
            // Even when the DualInput has multiple Parents, each Parent must still be in the same Operating Position.
            // So we can trust that the Primary Parent is representative.
            return _pdualInput->PrimaryParent().ParentOperatingPosition()->ParentControlStation();
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet