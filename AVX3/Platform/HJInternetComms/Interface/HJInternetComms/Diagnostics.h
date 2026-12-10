#pragma once


namespace HamJet::Comms::Internet::Diagnostics
{
    /// To interoperate with lwIP, it's safest for this to be on MainTick.
    /// @attribute Handler(MainTick, 5000)
    ///
    void Poll();

    const char* TCPStatistics();

    const char* UDPStatistics();

    const char* ICMPStatistics();

    const char* IPStatistics();

    const char* IPFRAGStatistics();

    const char* ARPStatistics();

    const char* LinkStatistics();

    const char* HeapStatistics();

    const char* RawPCBMemoryStatistics();

    const char* UDPPCBMemoryStatistics();

    const char* TCPPCBMemoryStatistics();

    const char* TCPPCBListenMemoryStatistics();

    const char* TCPSegmentationMemoryStatistics();

    const char* TCPReassemblyMemoryStatistics();

    const char* FragmentedPBUFMemoryStatistics();

    const char* TimeoutMemoryStatistics();

    const char* PBUFMemoryStatistics();

    const char* PBUFPoolStatistics();
}