/// A simple wrap filter. Takes a range of samples and wraps at a given limit.
///
/// Imported from CTL WrapFilter
///

// Includes
#include "HamRTime/Utilities/WrapFilter.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE;


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet::RTE::Utilities
{
    double WrapFilter::Step( double value, bool valid )
    {
        if (valid)
        {
            if (!_valid)
            {
                _bias = 0;
                _last = value;
                _valid = true;
            }
            else
            {
                double delta = value - _last;

                if (delta >= _limit)
                {
                    // Wrapped around negative
                    _bias -= _limit * 2;
                }
                else if (delta <= -_limit)
                {
                    // Wrapped around positive
                    _bias += _limit * 2;
                }
                else
                {
                    // In range.  Keep
                }

                // Note that as the bias goes up the resolution decreases.
                // It takes quite a while though - the 24 bits of mantessa
                // in a 32 bit float stills gives 0.1 degree resolution
                // after wrapping around 4660 times

                _last = value;
            }
        }
        else
        {
            // Can't really do anything with the value.  Stick on the last
            _valid = false;
        }

        return (_last + _bias);
    }

    void WrapFilter::Reset()
    {
        _last = HUGE_VAL;
        _bias = HUGE_VAL;
        _valid = false;
    }

}
