#include "HJInternetComms/Diagnostics.h"

using namespace HamJet::Comms::Internet;

namespace
{
    constexpr const char NotFitted[] = "NotFitted";
}

void Diagnostics::Poll()
{
    // Do nothing
}

const char* Diagnostics::TCPStatistics()
{
    return NotFitted;
}

const char* Diagnostics::UDPStatistics()
{
    return NotFitted;
}

const char* Diagnostics::ICMPStatistics()
{
    return NotFitted;
}

const char* Diagnostics::IPStatistics()
{
    return NotFitted;
}

const char* Diagnostics::IPFRAGStatistics()
{
    return NotFitted;
}

const char* Diagnostics::ARPStatistics()
{
    return NotFitted;
}

const char* Diagnostics::LinkStatistics()
{
    return NotFitted;
}

const char* Diagnostics::HeapStatistics()
{
    return NotFitted;
}

const char* Diagnostics::RawPCBMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::UDPPCBMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::TCPPCBMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::TCPPCBListenMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::TCPSegmentationMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::TCPReassemblyMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::FragmentedPBUFMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::TimeoutMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::PBUFMemoryStatistics()
{
    return NotFitted;
}

const char* Diagnostics::PBUFPoolStatistics()
{
    return NotFitted;
}