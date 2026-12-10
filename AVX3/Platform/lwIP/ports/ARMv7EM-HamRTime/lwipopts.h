/// HJ AVX lwIP configuration
/// Port for use on ARMv7EM devices using the HamRTE environment
///
#pragma once

// Set NO_SYS = 1 i.e. no multi-threaded OS
#define NO_SYS                  1


/// Allow application to use the raw IP layer (not to be confused with the raw API)
#define LWIP_RAW                1


// SYS_LIGHTWEIGHT_PROT==0: disable inter-task protection (and task-vs-interrupt
// protection) for certain critical regions during buffer allocation, deallocation
// and memory allocation and deallocation.
#define SYS_LIGHTWEIGHT_PROT    0

// Four-byte memory alignement
#define MEM_ALIGNMENT           4

// --- Memory ----
// PENDING - The memory and pool sizes have been sized based on the requirements
// of the ESIUControlInterface node, currently the sole user of lwIP in AVX3.
// If other applications start using lwIP, we may need to create multiple lwIP
// projects (with different lwipopts.h headers), based on the different needs.

// The sizes below are based on running the ESIUControlInterface node with 25 active TCP connections
// and one active UDP connection.

// Size of the heap that lwIP will declare. This will be placed in .bss by default,
// but this can be controlled by declaring LWIP_RAM_HEAP_POINTER to be a void*
// to the memory.
// Se to 5 kB as the max used on the ESIU has been seen to be 3 kB
#define MEM_SIZE                (5*1024)

// MEMP_NUM_PBUF: the number of memp struct pbufs. If the application
//   sends a lot of data out of ROM (or other static memory), this
//   should be set high
// Set to 256 as on the ESIU we have seen up to 216 claimed.
// Note that in "normal" operation, with 25 TCP connections open the maximum used is below 20,
// however if the connection is intermitted (e.g. due to a cable pulled out) then significantly more
// pbufs are required in order to queue up data. If memory were tight, it might be acceptable to just
// drop outgoing frames in this case, in which case we could get away with a lot less here. However each
// pbuf struct is only 16 bytes and we can currently afford 4kB on the ESIU for this.
#define MEMP_NUM_PBUF           256
// MEMP_NUM_UDP_PCB: the number of UDP protocol control blocks. One
//   per active UDP "connection".
// Set to 10: we only use UDP for comms between peer ESIUs
#define MEMP_NUM_UDP_PCB        10
/// MEMP_NUM_TCP_PCB: the number of simultaneously active TCP
//   connections
// Set to 32: the ESIU currently needs to maintain 25 TCP connections
#define MEMP_NUM_TCP_PCB        32
// MEMP_NUM_TCP_PCB_LISTEN: the number of listening TCP
//   connections.
// Set to 4 - the only current use of this is the TCPEchoServer, used for debugging
#define MEMP_NUM_TCP_PCB_LISTEN 4
// MEMP_NUM_TCP_SEG: the number of simultaneously queued TCP
// segments.
// Set to 64 - we have seen up to 40 claimed on the ESIU
#define MEMP_NUM_TCP_SEG        64
// MEMP_NUM_SYS_TIMEOUT: the number of simultaneously active
// timeouts.
// Set to 8 as we have seen max 3 claimed on the ESIU
#define MEMP_NUM_SYS_TIMEOUT    8


// ---- pbuf (protocol buffer) options ----

// PBUF_POOL_SIZE: the number of buffers in the pbuf pool.
// Set to 8. These are currently only used for RX, and we only RX ONE frame at a time,
// and frames can be up to 1518 bytes (= 3 pbufs at 512 bytes per pbuf).
// This could probably be even smaller if we need to save memory
#define PBUF_POOL_SIZE          8

// PBUF_POOL_BUFSIZE: the size of each pbuf in the pbuf pool.
// PENDING - What should this be?
#define PBUF_POOL_BUFSIZE       512

// ---- TCP options ----
#define LWIP_TCP                1
#define TCP_TTL                 255

// Controls if TCP should queue segments that arrive out of
// order. Define to 0 if your device is low on memory.
#define TCP_QUEUE_OOSEQ         1

// TCP Maximum segment size
#define TCP_MSS                 (1500 - 40)	  /* TCP_MSS = (Ethernet MTU - IP header size - TCP header size) */

// TCP sender buffer space (bytes)
#define TCP_SND_BUF             (4*TCP_MSS)

// TCP_SND_QUEUELEN: TCP sender buffer space (pbufs). This must be at least
// as much as (2 * TCP_SND_BUF/TCP_MSS) for things to work.

#define TCP_SND_QUEUELEN        (10* TCP_SND_BUF/TCP_MSS)

/// TCP receive window.
#define TCP_WND                 (2*TCP_MSS)

// ICMP (Internet Control Message Protocol) - useful for PING
#define LWIP_ICMP               1
// Respond to ALL pings - default is unicast only
// PENDING - This is useful for development but may want to turn off later
#define LWIP_BROADCAST_PING     1
#define LWIP_MULTICAST_PING     1


// Disable DHCP
#define LWIP_DHCP               0


// Enable UDP
#define LWIP_UDP                1

// ARP_TABLE_SIZE: Number of active MAC-IP address pairs cached.
// Set to 64 which is a bit more than MEMP_NUM_TCP_PCB + MEMP_NUM_UDP_PCB
// Default is 10, which is insufficient for networks with many nodes
#define ARP_TABLE_SIZE          64

// Enable Protocol and Memory statistics.
// Both must be enabled to enable HJInternetComms Diagnostics,
// but if these are disabled then the Diagnostics implementation will automatically disable itself.
#define LWIP_STATS              1
#define LWIP_STATS_DISPLAY      1

// Disable Link change callbacks
#define LWIP_NETIF_LINK_CALLBACK        0

// --- Checksum options ----

// Our hardware is configured to offload checksums
#define CHECKSUM_BY_HARDWARE
#define CHECKSUM_GEN_IP                 0
#define CHECKSUM_GEN_UDP                0
#define CHECKSUM_GEN_TCP                0
#define CHECKSUM_CHECK_IP               0
#define CHECKSUM_CHECK_UDP              0
#define CHECKSUM_CHECK_TCP              0
#define CHECKSUM_GEN_ICMP               0

// Disable higher-level APIs that we don't need
#define LWIP_NETCONN                    0
#define LWIP_SOCKET                     0

// Debuggering. If debugging is not required it is not actually necessary to (un)define these,
// but having them here makes it obvious how to enable debugging should it be needed
// For additional debug output, set e.g.
//   #define TCP_DEBUG     LWIP_DBG_ON | LWIP_DBG_TRACE
// See src\include\lwip\debug.h for more flags
#undef LWIP_DEBUG
#define TCP_DEBUG               LWIP_DBG_OFF
#define ETHARP_DEBUG            LWIP_DBG_OFF
