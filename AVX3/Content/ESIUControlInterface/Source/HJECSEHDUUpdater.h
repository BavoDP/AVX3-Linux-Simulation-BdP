/// HJ ECS EHDU update hooks.
///

#pragma once

#include "XCProtocol/Protocol.h"

namespace AVX3::HJECSEHDUUpdater
{
    void UpdateDCLinkStatus( HamJet::Protocols::XCProtocol::DCLinkStatus& message );
}
