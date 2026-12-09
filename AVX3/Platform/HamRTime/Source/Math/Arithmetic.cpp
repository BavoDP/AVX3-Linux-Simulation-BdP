/// Provides constants and static methods for common arithmetic functions.
///

// Includes
#include "HamRTime/Math/Arithmetic.h"

namespace HamJet {
namespace RTE {
namespace Math
{

uint16_t SquareRoot(uint32_t x)
{
    uint32_t result = 0;
    // The second-to-top bit is set: 1 << 30 for 32 bits
    uint32_t bit = 1 << 30;

    // "bit" starts at the highest power of four <= the argument.
    while (bit > x)
    {
        bit >>= 2;
    }

    while (bit != 0)
    {
        if (x >= result + bit)
        {
            x -= result + bit;
            result = (result >> 1) + bit;
        }
        else
        {
            result >>= 1;
        }
        bit >>= 2;
    }
    return result;
}

float Modf( float value, float& integer )
{
    float whole, fraction;
    fraction = modff( value, &whole );
    integer = whole;
    return fraction;
}

}
}
}
