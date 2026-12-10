/// A Flashing Indicator that wraps a single of GPIO channel.
/// Currently we have no need for wrapping multiple O/P Pins into a single FlashingIndicator - if we ever do, then feel
/// free to add it. Suggest looking back at past implementations of this class for inspiration (circa Revision @30000)
///

// Includes
#include "GPIOIndicator.h"


namespace AVX3
{
    // Local Functions

    void GPIOIndicator::SetState( bool active )
    {
        active = ( _indicationIsEnabled || _alwaysEnabled ) ? active
                                                            : false;
        // Note that the write is sense aware as we want active to mean active!
        HamJet::Drivers::HAL::WritePin( _pin, active, true );
    }

}
// namespace AVX3
