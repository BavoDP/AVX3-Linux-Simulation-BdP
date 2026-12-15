/// FIR Filter
///
///

#pragma once

// Includes
#include <stdint.h>

// Defines
// Types

namespace HamJet::RTE::Utilities
{
    /*
    FIR filter designed with
        http://t-filter.appspot.com
    sampling frequency: 100 Hz
    * 0 Hz - 2 Hz
        gain = 1
        desired ripple = 2 dB
        actual ripple = 1.3551405556007414 dB
    * 4 Hz - 10 Hz
        gain = 0
        desired attenuation = -40 dB
        actual attenuation = -41.10369315848689 dB
    */
    static constexpr float DefaultFIR29FilterTaps[] = {
        -0.009580077189272446f,
        -0.026422315230416906f,
        -0.017217771601246743f,
        0.008877157828134492f,
        0.022854441253828257f,
        -0.0037104145043186f,
        -0.032177669049723946f,
        -0.009345384737661094f,
        0.042797661499275996f,
        0.034142922024966944f,
        -0.0518929716340433f,
        -0.08678558148111372f,
        0.05809584256115725f,
        0.31157935235038703f,
        0.43971930420953664f,
        0.31157935235038703f,
        0.05809584256115725f,
        -0.08678558148111372f,
        -0.0518929716340433f,
        0.034142922024966944f,
        0.042797661499275996f,
        -0.009345384737661094f,
        -0.032177669049723946f,
        -0.0037104145043186f,
        0.022854441253828257f,
        0.008877157828134492f,
        -0.017217771601246743f,
        -0.026422315230416906f,
        -0.009580077189272446f
    };

    template<uint32_t NumTaps>
    class FIRFilter
    {
    public:
        /// Creates a new FIR filter.
        ///
        explicit FIRFilter( const float( &taps )[NumTaps] ) :
            _taps( taps )
        {
            Reset();
        }

        /// Step the filter.
        /// Takes the new input and adds it to the filter.
        /// Note: This function is being used in an interrupt to add values to the filter
        /// and therefore must return quickly.
        ///
        /// @param value          the new input to be filtered
        ///
        void Step( float value )
        {
            _history[_nextIndex++] = value;
            if ( _nextIndex == NumTaps )
            {
                _nextIndex = 0;
            }
        }

        /// Gets the most recent output of the filter
        ///
        /// @return the filtered value
        ///
        float Get() const
        {
            float acc = 0;
            uint32_t index = _nextIndex;
            for ( const float tap : _taps )
            {
                index = index != 0 ? index - 1 : NumTaps - 1;
                acc += _history[index] * tap;
            }
            return acc;
        }

        /// Resets the filtered value
        void Reset()
        {
            for ( float& history : _history )
            {
                history = 0;
            }
        }

    private:

        const float( &_taps )[NumTaps];
        float _history[NumTaps];
        uint32_t _nextIndex;
    };
}