/// CAN Identifier Filters
///
/// @date 03/05/2016
///

#ifndef __CANFILTERS_H__
#define __CANFILTERS_H__

// Includes
#include <stdint.h>

namespace AVX3 
{ 
    // PENDING: Filters need to be updated as more PGNs are added to the protocols.
    // Filters accurate for PGNs in Software repository as at 03/05/16
    static const uint32_t AVX3ProtocolIdentifier = 0x0FF0000;
    static const uint32_t AVX3ProtocolMask = 0x1FF0000;

    static const uint32_t HJProtocolIdentifier = 0x0FFF000;
    static const uint32_t HJProtocolMask = 0x0FFF000;

    static const uint32_t ISO11783ProtocolIdentifier = 0x0E00000;
    static const uint32_t ISO11783ProtocolMask = 0x1F0FF00;

    static const uint32_t NMEA2000ProtocolIdentifier = 0x1000000;
    static const uint32_t NMEA2000ProtocolMask = 0x1000F00;

} // namespace AVX3

#endif //__CANFILTERS_H__