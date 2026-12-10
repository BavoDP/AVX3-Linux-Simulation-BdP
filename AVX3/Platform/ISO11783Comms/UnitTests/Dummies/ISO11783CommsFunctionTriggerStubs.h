#pragma once

#include "ISO11783Protocol/NodeAddress.h"

namespace ISO11783CommsFunctionTriggerStubs
{
    using ClaimedAddressCallback = void( HamJet::Protocols::ISO11783Protocol::Address );
    using LostAddressCallback = void();

    inline ClaimedAddressCallback* pClaimedAddressCallback = nullptr;
    inline LostAddressCallback* pLostAddressCallback = nullptr;
}
