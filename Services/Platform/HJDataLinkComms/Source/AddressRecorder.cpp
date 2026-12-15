///
/// An Address recorder
///
/// Tracks the age of an Address since its last Update
///

// Includes
#include "HJDataLinkComms/AddressRecorder.h"

using namespace HamJet::Protocols;
using namespace HamJet::Drivers;

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Types

    // External Functions & Data

    // Global data

    // Local data

    // Constant data

    // Local Functions

    // Class Implementation

    AddressRecorder::AddressRecorder( HWMap::CANPort portNumber ) : _port ( portNumber )
    {
        Clear();
    }

    bool AddressRecorder::Update( HamJet::Protocols::ISO11783Protocol::Address address, uint_fast8_t receivedPortIndex )
    {
        bool updated = false;
        if ( address <= ISO11783Protocol::AddressLast )
        {
            uint8_t* _paddressAge = ( ( receivedPortIndex == 0 ) ? _addressesAge0 : _addressesAge1 );
            updated = ( _paddressAge[address] == UINT8_MAX );
            _paddressAge[address] = 0;
        }

        return updated;
    }

    void AddressRecorder::Remove( HamJet::Protocols::ISO11783Protocol::Address address, uint_fast8_t receivedPortIndex )
    {
        if ( address <= ISO11783Protocol::AddressLast )
        {
            uint8_t* _paddressAge = ( ( receivedPortIndex == 0 ) ? _addressesAge0 : _addressesAge1 );
            _paddressAge[address] = UINT8_MAX;

        }
    }

    uint_fast8_t AddressRecorder::GetActiveAddresses( ISO11783Protocol::Address* pinto, uint_fast8_t size, uint_fast8_t receivedPortIndex )
    {
        uint_fast8_t countActive = 0;
        uint8_t* _paddressAge = ( ( receivedPortIndex == 0 ) ? _addressesAge0 : _addressesAge1 );

        for ( uint_fast8_t i = 0; i < _MaxNumRecords; i++ )
        {
            if ( _paddressAge[i] < _ExpiryThreshold )
            {
                if ( countActive < size )
                {
                    pinto[countActive] = ( ISO11783Protocol::Address )i;
                }
                else
                {
                    // Don't assert - we will report how many active addresses there are
                    // and let the caller deal with the fact this is more
                    // than they have in their array
                }
                countActive++;
            }
            else
            {
                // Not active
            }
        }

        return countActive;
    }

    void AddressRecorder::Clear()
    {
        for ( auto& addressAge : _addressesAge0 )
        {
            addressAge = UINT8_MAX;
        }

        for ( auto& addressAge : _addressesAge1 )
        {
            addressAge = UINT8_MAX;
        }
    }

    void AddressRecorder::Tick()
    {
        for ( auto& addressAge : _addressesAge0 )
        {
            if ( addressAge < _ExpiryThreshold )
            {
                addressAge++;
            }
            else if ( addressAge != UINT8_MAX )
            {
                addressAge = UINT8_MAX;
            }
            else
            {
                // Don't do anything to unrecorded entries
            }
        }

        for ( auto& addressAge : _addressesAge1 )
        {
            if ( addressAge < _ExpiryThreshold )
            {
                addressAge++;
            }
            else if ( addressAge != UINT8_MAX )
            {
                addressAge = UINT8_MAX;
            }
            else
            {
                // Don't do anything to unrecorded entries
            }
        }
    }
}
}
}
