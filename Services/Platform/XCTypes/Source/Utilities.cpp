/// Utility functions for operating on XC Types.
///

// Includes
#include "XCTypes/Utilities.h"


using namespace HamJet::Types::XCTypes;

// Global Functions

bool Utilities::IsUsableAddress( const Address address )
{
    return ( Address::First <= address ) && ( address <= Address::LastAssigned );
}
