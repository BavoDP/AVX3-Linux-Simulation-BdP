/// The implementation of Diagnostics for lwIP connects the lwIP Stats display to a TraceDatabase.
/// If lwIP Stats display is not configured, it instead provides a null Database implementation.
///

#include <optional>
#include "HJInternetComms/Diagnostics.h"
#include "HamRTime/Diagnostics/TraceDatabase.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/String.h"

#include "lwIP/stats.h"


using HamJet::RTE::Diagnostics::TraceDatabase;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms::Internet;

namespace
{
    enum class Title
    {
        TCP,
        UDP,
        ICMP,
        IP,
        IPFRAG,
        ETHARP,
        LINK,
        MEMHEAP,
        MEMRAWPCB,
        MEMUDPPCB,
        MEMTCPPCB,
        MEMTCPPCBLISTEN,
        MEMTCPSEG,
        MEMREASSDATA,
        MEMFRAGPBUF,
        MEMSYSTIMEOUT,
        MEMPBUFREFROM,
        MEMPBUFPOOL
    };

#if LWIP_STATS && LWIP_STATS_DISPLAY
    // PENDING: The presence or absence of each batch of statistics depends on more lwIP defines.
    // See stats.h and stats.c for how this works. We could choose to use the same defines to condition our database size.
    // For now, it's set up for the current configuration.
    static constexpr HamJet::RTE::Collections::Pair<Title, const char*> TitleAndText[]
    {
        { Title::TCP, "TCP" },
        { Title::UDP, "UDP" },
        { Title::ICMP, "ICMP" },
        { Title::IP, "IP" },
        { Title::IPFRAG, "IP_FRAG" },
        { Title::ETHARP, "ETHARP" },
        { Title::LINK, "LINK" },
        { Title::MEMHEAP, "MEM HEAP" },
        { Title::MEMRAWPCB, "MEM RAW_PCB" },
        { Title::MEMUDPPCB, "MEM UDP_PCB" },
        { Title::MEMTCPPCB, "MEM TCP_PCB" },
        { Title::MEMTCPPCBLISTEN, "MEM TCP_PCB_LISTEN" },
        { Title::MEMTCPSEG, "MEM TCP_SEG" },
        { Title::MEMREASSDATA, "MEM REASSDATA" },
        { Title::MEMFRAGPBUF, "MEM FRAG_PBUF" },
        { Title::MEMSYSTIMEOUT, "MEM SYS_TIMEOUT" },
        { Title::MEMPBUFREFROM, "MEM PBUF_REF/ROM" },
        { Title::MEMPBUFPOOL, "MEM PBUF_POOL" }
    };

    struct TryParseTitle
    {
        constexpr std::optional<Title> operator()( const char* pstring )
        {
            // For all of the strings we're looking at, titles all have the form:
            // "\n{name}\n\t"
            if ( pstring[0] != '\n' || !StringHelper::EndsWith( pstring, "\n\t") )
            {
                return {};
            }

            // Exclude the leading \n:
            pstring++;
            // Don't compare the final two characters, as we know these are \n\t, which we haven't put in the title-text array.
            const uint32_t lengthToCompare = StringHelper::Length( pstring ) - 2;

            for ( const auto& [title, text] : TitleAndText )
            {
                if ( StringHelper::CompareCaseInsensitive( pstring, text, lengthToCompare ) == 0 )
                {
                    return title;
                }
            }
            // We can't say it's a title if it doesn't match, but we also expect all content to not start with \n and end with \n\t.
            // Therefore, if we hit this assert, we are probably trying to append extra text that should be its own new title.
            // However, that's better as on failure to append we will just drop the unknown data that doesn't fit, whereas
            // if we accepted unknown titles we would use up one of the slots in the database and prevent one of our known titles from working.
            _DEBUG_ASSERT_( false );
            return {};
        }
    };

    // Assuming uint16_t maximum for statistics (lwIP not STATS_LARGE)
    constexpr uint32_t MaximumTrace = String::MaximumLength(
        // Protocols all use the same format:
        "xmit: 65535\nrecv: 65535\nfw: 65535\ndrop: 65535\nchkerr: 65535\nlenerr: 65535\nmemerr: 65535\nrterr: 65535\nproterr: 65535\nopterr: 65535\nerr: 65535\ncachehit: 65535",
        // Memory Pools too:
        "avail: 65535\nused: 65535\nmax: 65535\nerr: 65535"
    );

    // This is where all the text from stats_display is buffered on each Poll, for subsequent retrieval by Diagnostics.
    // This is necessarily quite a large amount of RAM (and a good chunk of code size, too).
    // Disabling LWIP_STATS etc removes this cost (and functionality) entirely, replacing it with the NullTraceDatabase.
    TraceDatabase<Title, TryParseTitle, std::size( TitleAndText ), MaximumTrace> database;
#else
    // There won't be any lwIP PlatformDiagnostics coming to us. Save the RAM.
    struct NullTraceDatabase
    {
        void VAdd( const char* format, va_list args ) {}
        const char* Get( Title ) const { return "NotFitted"; }
    } database;
#endif
}

// Declared in lwIP/ports/ARMv7EM-HAMRTime\arch\cc.h
// We provide this implementation here, and the linker will do the rest.
extern "C" {
    void lwIP_PlatformDiagnostic( const char* pformat, ... )
    {
        va_list args;
        va_start( args, pformat );
        database.VAdd( pformat, args );
        va_end( args );
    }
}

void Diagnostics::Poll()
{
    stats_display();
}

const char* Diagnostics::TCPStatistics()
{
    return database.Get( Title::TCP );
}

const char* Diagnostics::UDPStatistics()
{
    return database.Get( Title::UDP );
}

const char* Diagnostics::ICMPStatistics()
{
    return database.Get( Title::ICMP );
}

const char* Diagnostics::IPStatistics()
{
    return database.Get( Title::IP );
}

const char* Diagnostics::IPFRAGStatistics()
{
    return database.Get( Title::IPFRAG );
}

const char* Diagnostics::ARPStatistics()
{
    return database.Get( Title::ETHARP );
}

const char* Diagnostics::LinkStatistics()
{
    return database.Get( Title::LINK );
}

const char* Diagnostics::HeapStatistics()
{
    return database.Get( Title::MEMHEAP );
}

const char* Diagnostics::RawPCBMemoryStatistics()
{
    return database.Get( Title::MEMRAWPCB );
}

const char* Diagnostics::UDPPCBMemoryStatistics()
{
    return database.Get( Title::MEMUDPPCB );
}

const char* Diagnostics::TCPPCBMemoryStatistics()
{
    return database.Get( Title::MEMTCPPCB );
}

const char* Diagnostics::TCPPCBListenMemoryStatistics()
{
    return database.Get( Title::MEMTCPPCBLISTEN );
}

const char* Diagnostics::TCPSegmentationMemoryStatistics()
{
    return database.Get( Title::MEMTCPSEG );
}

const char* Diagnostics::TCPReassemblyMemoryStatistics()
{
    return database.Get( Title::MEMREASSDATA );
}

const char* Diagnostics::FragmentedPBUFMemoryStatistics()
{
    return database.Get( Title::MEMFRAGPBUF );
}

const char* Diagnostics::TimeoutMemoryStatistics()
{
    return database.Get( Title::MEMSYSTIMEOUT );
}

const char* Diagnostics::PBUFMemoryStatistics()
{
    return database.Get( Title::MEMPBUFREFROM );
}

const char* Diagnostics::PBUFPoolStatistics()
{
    return database.Get( Title::MEMPBUFPOOL );
}
