#include "ModbusComms/DataItemUtilities.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Arithmetic.h"

using namespace HamJet::Comms::Modbus;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;

void DataItemUtilities::PackRegisters( BigEndianPacker& packer, DataItem& firstItem, uint32_t count )
{
    DataItem* pitem = &firstItem;

    const uint32_t endAddress = firstItem.Address() + count;
    for ( uint32_t address = firstItem.Address(); address < endAddress; )
    {
        if ( ( pitem != nullptr ) &&
             ( pitem->Address() == address ) )
        {
            for ( uint32_t i = 0; ( i < pitem->LocationCount() ) && ( address < endAddress ); i++ )
            {
                uint16_t value = 0;
                bool read = pitem->LocationValue( i, value );
                _DEBUG_ASSERT_( read );
                packer.AddUInt16( value );
                address++;
            }
            pitem = pitem->Next();
        }
        else
        {
            packer.AddUInt16( RegisterGapFiller<uint16_t> );
            address++;
        }
    }
}

void DataItemUtilities::PackDiscrete( BigEndianPacker& packer, DataItem& firstItem, uint32_t count )
{
    DataItem* pitem = &firstItem;

    uint32_t byteIndex = 0;
    uint8_t currentByte = 0;

    const uint32_t endAddress = firstItem.Address() + count;
    for ( uint32_t address = firstItem.Address(); address < endAddress; address++ )
    {
        bool bit = DiscreteGapFiller;
        if ( ( pitem != nullptr ) &&
             ( pitem->Address() == address ) )
        {
            uint16_t value{};
            pitem->LocationValue( 0, value );
            bit = static_cast<bool>( value );
            pitem = pitem->Next();
        }

        currentByte |= ( bit << byteIndex );
        byteIndex++;
        if ( byteIndex == 8 )
        {
            packer.AddUInt8( currentByte );
            currentByte = 0;
            byteIndex = 0;
        }
    }
    if ( byteIndex != 0 )
    {
        packer.AddUInt8( currentByte );
    }
}

void DataItemUtilities::UnpackRegisters( BigEndianUnpacker& unpacker, DataItem& firstItem, uint32_t registerCount )
{
    uint32_t registersLeft = registerCount;
    DataItem* pitem = &firstItem;
    DataItemAddress nextAddress = firstItem.Address();

    while ( registersLeft > 0 )
    {
        if ( ( pitem == nullptr ) ||
             ( pitem->Address() != nextAddress ) )
        {
            // Discard
            (void) unpacker.GetUInt16();
            nextAddress++;
            registersLeft--;
        }
        else
        {
            const uint32_t locationCount = Min<uint32_t>( pitem->LocationCount(), registersLeft );
            for ( uint32_t i = 0; i < locationCount; i++ )
            {
                pitem->SetLocationValue( i, unpacker.GetUInt16() );
            }
            nextAddress += locationCount;
            registersLeft -= locationCount;

            pitem = pitem->Next();
        }
    }
}

void DataItemUtilities::UnpackDiscrete( BigEndianUnpacker& unpacker, DataItem& firstItem, uint32_t count )
{
    uint32_t coilsLeft = count;
    DataItem* pitem = &firstItem;

    uint8_t currentByte = 0;
    uint32_t byteIndex = 0;

    DataItemAddress nextAddress = firstItem.Address();

    while ( coilsLeft-- > 0 )
    {
        if ( byteIndex == 0 )
        {
            currentByte = unpacker.GetUInt8();
        }

        if ( ( pitem != nullptr ) &&
             ( pitem->Address() == nextAddress ) )
        {
            uint16_t value = ( currentByte >> byteIndex ) & 0x1;
            pitem->SetLocationValue( 0, value );
            pitem = pitem->Next();
        }
        // else: discard this bit
        nextAddress++;
        if ( ++byteIndex == 8 )
        {
            byteIndex = 0;
        }
    }
}
