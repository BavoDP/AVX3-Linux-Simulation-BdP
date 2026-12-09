/// A Stub for a Control Station in the System Model
///
/// @file ControlStation.stub.cpp
/// @date 16/06/2016
///

//Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;

namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{
/// Stub handler for Trigger(BackupGearboxInputStatusUpdated, Function)
///
void ControlStation::BackupGearboxInputStatusUpdated( ControlStation& controlStation, HamJet::Types::HJTypes::PropulsionLineLocation location,
    SourceStatus status )
{
    (void)controlStation;
    (void)location;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
