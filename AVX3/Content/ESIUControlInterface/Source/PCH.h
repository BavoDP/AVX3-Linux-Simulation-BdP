
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "NMEA2000Types/Types.h"
#include "ISO11783Types/Types.h"
#include "DanfossECSTypes/Types.h"
#include "CorvusESSTypes/Types.h"

#include "HJProtocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"

#include "AVX3SystemModel/SystemModel.h"
#include "DanfossECSModel/DanfossECSModel.h"
#include "CorvusESSModel/CorvusESSModel.h"

#include "HJHAL/HAL.h"
#include "HJNetworkComms/NetworkService.h"

#include "MembershipManager.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"

#include "algorithm"
#include "new"
#include "optional"
#include "stdint.h"
