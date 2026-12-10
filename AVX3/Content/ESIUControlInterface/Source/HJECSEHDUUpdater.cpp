#include "HJECSEHDUUpdater.h"

#include "XCTypes/Types.h"

using namespace HamJet::Protocols;
using namespace HamJet::Types;

void AVX3::HJECSEHDUUpdater::UpdateDCLinkStatus( XCProtocol::DCLinkStatus& message )
{
    message.Status = XCTypes::OperationalStatus::NotFitted;
}
