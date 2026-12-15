/// Types for HemisphereGNSS messages.
///
/// @file   Types.h
/// @date   11/10/2017
///

#ifndef __HEMISPHEREGNSS_TYPES_H__
#define __HEMISPHEREGNSS_TYPES_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace HemisphereGNSSProtocol
{
    /// From the BIN1 Message, GNSS Technical Reference Page 366
    /// v1.08 / June 21, 2017
    enum class NavigationMode : uint16_t
    {
        NoFix = 0,
        Fix2DNoDiff = 1,
        Fix3DNoDiff = 2,
        Fix2DWithDiff = 3,
        Fix3DWithDiff = 4,
        RTKFloat = 5,
        RTKFixedInteger = 6
    };
  
}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet

#endif // __HEMISPHEREGNSS_PROTOCOL_H__
