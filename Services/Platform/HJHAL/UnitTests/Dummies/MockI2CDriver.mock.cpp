/// A mock implementation of a I2CMasterDriver for use in unit tests.
///
/// The way this is meant to be used is that your Driver under test writes to the I2C, and you
/// then read out what it wrote and compare it against what you expected.
/// You can also pre-fill the I2C with some data to be read by the Device and check that it
/// responds in the expected way.
///
/// @file   MockI2CDriver.mock.cpp
/// @date   21/07/2016
///

#include <stdint.h>

#include "HJHAL/Dummies/MockI2CDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;


bool MockI2CDriver::Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata )
{
    if ( I2CError )
    {
        return false;
    }

    bool success = false;
    address = (address << 1) | _WriteBit;
    if ( (TxData.Add( (const uint8_t*)&address, sizeof( address ) ) == sizeof( address ))
        && (TxData.Add( (const uint8_t*)&command, ncommand ) == ncommand)
        && (TxData.Add( pdata, ndata ) == ndata) )
    {
        success = true;
    }
    return success;
}

bool MockI2CDriver::Read( uint16_t address, uint32_t command, uint32_t ncommand, uint8_t* pdata, uint32_t ndata )
{
    if ( I2CError )
    {
        return false;
    }

    uint16_t rxAddress = 0u;
    uint32_t rxCommand = 0uL;

    bool success = false;
    address = (address << 1) | _ReadBit;
    if ( (RxData.Remove( (uint8_t*)&rxAddress, 2 ) == 2)
        && rxAddress == address )
    {
        if ( (RxData.Remove( (uint8_t*)&rxCommand, ncommand ) == ncommand)
            && rxCommand == command )
        {
            if ( RxData.Remove( pdata, ndata ) == ndata )
            {
                success = true;
            }
        }
    }
    return success;
}

bool MockI2CDriver::Write( uint16_t address, uint32_t command, uint32_t ncommand, const uint8_t* pdata, uint32_t ndata,
    HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    // Not supported
    (void)address;
    (void)command;
    (void)ncommand;
    (void)pdata;
    (void)ndata;
    (void)pcallback;
    return false;
}

bool MockI2CDriver::Read( uint16_t address, uint32_t command, uint32_t ncommand, uint32_t ndata,
    HamJet::RTE::Patterns::IFunctor2<void, uint8_t*, uint32_t>* pcallback )
{
    // Not supported
    (void)address;
    (void)command;
    (void)ncommand;
    (void)ndata;
    (void)pcallback;
    return false;
}
