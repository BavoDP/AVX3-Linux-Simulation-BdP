
#ifdef _WIN32
#define NOMINMAX
// Must include this first because HAL-Win32.cpp includes it, which causes build to fail due to mismatched definition/declariations in some places.
#include "windows.h"
#endif

#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "NMEA2000Types/Types.h"
#include "ISO11783Types/Types.h"
#include "XCTypes/Types.h"

#include "HJProtocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "XCProtocol/Protocol.h"

#include "AVX3SystemModel/SystemModel.h"

#include "HJHAL/HAL.h"
#include "HJNetworkComms/NetworkService.h"

#include "MembershipManager.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"

#include "algorithm"
#include "new"
#include "optional"
#include "stdint.h"
