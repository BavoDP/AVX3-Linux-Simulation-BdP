/// Linux Pipe implementation of USART Driver.
/// This has two pipe names: one for rx data and the other for tx data.
///
/// @file   LinuxUSARTOverPipeDriver.h
/// @date   18/08/2016
///
// Includes

#include "HJHAL/Extensions/LinuxUSARTOverPipeDriver.h"

using HamJet::Drivers::LinuxUSARTOverPipeDriver;

// Local Functions

// Class Implementation

// Note that the USARTDriver and the PipeDriver share the same event. 
// This is what we want: The PipeDriver will set the event and the USARTDriver will expose it.
LinuxUSARTOverPipeDriver::LinuxUSARTOverPipeDriver(const char *prxPipeName,
                                                   const char *ptxPipeName,
                                                   HamJet::RTE::Blocking::ISettable* prxEvent) :
    USARTDriver(prxEvent), 
    _pipeDriver(prxPipeName, ptxPipeName, prxEvent)
{
}

bool LinuxUSARTOverPipeDriver::HasReceiveData()
{
    return _pipeDriver.HasReceiveData();
}

int LinuxUSARTOverPipeDriver::Read(uint8_t* pbuffer, uint32_t count)
{
   return _pipeDriver.Read(pbuffer, count);
}

int LinuxUSARTOverPipeDriver::Write(const uint8_t* pbuffer, uint32_t count)
{
    return _pipeDriver.Write(pbuffer, count);
}

void LinuxUSARTOverPipeDriver::Flush()
{
    _pipeDriver.Flush();
}

