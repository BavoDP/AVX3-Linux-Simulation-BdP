/// A Stub for an Operating Position in the System Model
///
/// @file OperatingPosition.stub.cpp
/// @date 08/07/2016
///

//Includes
#include "AVX3SystemModel/Layout/Area/OperatingPosition.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;

namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{
/// Stub handler for Trigger(RemoteGearboxInputStatusUpdated, Function)
///
void OperatingPosition::RemoteGearboxInputStatusUpdated( OperatingPosition& operatingPosition, SourceStatus status )
{
    (void)operatingPosition;
    (void)status;
}

/// Stub handler for Trigger(IlluminationInputStatusUpdated, Function)
///
void OperatingPosition::IlluminationInputStatusUpdated( OperatingPosition& operatingPosition, SourceStatus status )
{
    (void)operatingPosition;
    (void)status;
}

/// Stub handler for Trigger(AlarmAcknowledgementStatusUpdated, Function)
///
void OperatingPosition::AlarmAcknowledgementStatusUpdated( OperatingPosition& operatingPosition, SourceStatus status )
{
    (void)operatingPosition;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
