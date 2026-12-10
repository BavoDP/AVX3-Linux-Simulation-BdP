/// A simple wrap filter that filters out 'wraps' of a value from -MAX -> +MAX or 0 -> MAX and
/// vice versa.
/// Takes a range of samples and wraps at a given limit.
///
/// Imported from CTL WrapFilter
///
/// Can be used to handle the 360 degree wrap problem on angles.
///
#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Math/Math.h"


// Defines

// Types
// Forward-declaration of Unit Test class for making friends...
class TestWrapFilter;

namespace HamJet::RTE::Utilities
{
    /// PENDING:(WLF:)-Does this NEED to be 'double'? Can it be 'float'?
    /// It was causing a bunch of warnings (hence the StepF() and GetF() functions).
    /// Do we need a templated class? I haven't done it yet as I'm not sure if the 'float'
    /// implementation still needs its inner workings to be double-precision to preserve
    /// overall accuracy...
    class WrapFilter
    {
    public:
        /// Create a new filter that will take the first valid value as the starting point (not
        /// wrapped).
        ///
        WrapFilter( double limit )
            : _last( HUGE_VAL ), _bias( HUGE_VAL ), _limit( limit ), _valid( false )
        { }

        /// Step the filter. Any changes in value of more than the limit will be assumed to be
        /// a 'wrap-around'.
        ///
        /// The 'valid' flag may be used to initialise the filter. When valid is false the 
        /// previous value is reported. When 'valid' goes true the initial value is used as the
        /// first input, and any previous 'wrap-arounds' are cleared.
        ///
        double Step( double value, bool valid = true );
        float StepF( float value, bool valid = true )
                { return static_cast<float>( Step( static_cast<double>(value), valid ) ); }

        /// Get the current value of the filter, including all 'wrap-arounds'
        ///
        double Value() const { return (_last + _bias); }
        float ValueF() const { return static_cast<float>( Value() ); }

        /// Resets the filter back to an invalid state. The next valid value will be used as
        /// the starting point, and any previous 'wrap-arounds' are cleared.
        ///
        void Reset();

    private:
        /// Last value of the wrap filter
        double _last;
        /// Total amount this filter has 'wrapped'
        double _bias;
        /// The wrap filter limit
        double _limit;
        /// Whether or not the last value passed to the wrap filter was valid
        bool _valid;
    };

}
