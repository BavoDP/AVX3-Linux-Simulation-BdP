#pragma once

#include <stdio.h>
#include <stdint.h>

#include "HamRTime/Interoperability/C/HamRTime/Diagnostics/Trace.h"

#define BYTE_ORDER  LITTLE_ENDIAN

typedef uint8_t     u8_t;
typedef int8_t      s8_t;
typedef uint16_t    u16_t;
typedef int16_t     s16_t;
typedef uint32_t    u32_t;
typedef int32_t     s32_t;

typedef uintptr_t   mem_ptr_t;

#define LWIP_ERR_T  int

/* Define (sn)printf formatters for these lwIP types */
#define U16_F "hu"
#define S16_F "hd"
#define X16_F "hx"
#define U32_F "u"
#define S32_F "d"
#define X32_F "x"
#define SZT_F "uz"

/* define compiler specific symbols */
#if defined (__ICCARM__)

#define PACK_STRUCT_BEGIN
#define PACK_STRUCT_STRUCT
#define PACK_STRUCT_END
#define PACK_STRUCT_FIELD(x) x
#define PACK_STRUCT_USE_INCLUDES

#elif defined (__CC_ARM)

#define PACK_STRUCT_BEGIN __packed
#define PACK_STRUCT_STRUCT
#define PACK_STRUCT_END
#define PACK_STRUCT_FIELD(x) x

#elif defined (__GNUC__)

#define PACK_STRUCT_BEGIN
#define PACK_STRUCT_STRUCT __attribute__ ((__packed__))
#define PACK_STRUCT_END
#define PACK_STRUCT_FIELD(x) x

#elif defined (__TASKING__)

#define PACK_STRUCT_BEGIN
#define PACK_STRUCT_STRUCT
#define PACK_STRUCT_END
#define PACK_STRUCT_FIELD(x) x

#endif

#ifdef __cplusplus
extern "C" {
#endif
// This can be defined at a higher level in the stack, in order to customise the behaviour of LWIP_PLATFORM_DIAG.
// For example, an implementation is defined in HJInternetComms/Extensions/lwIPDiagnostics.cpp
// In the (unlikely) event that the HamRTime port of lwIP is used without HJInternetComms, that user will need to define this.
void lwIP_PlatformDiagnostic( const char *pformat, ... );
#ifdef __cplusplus
}
#endif


#define LWIP_PLATFORM_DIAG(x) do {lwIP_PlatformDiagnostic x;} while(0)

#define LWIP_PLATFORM_ASSERT(x) _TRACE_ASSERT_INFO_C_(0, x)

