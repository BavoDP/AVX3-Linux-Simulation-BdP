/// A Stub for the Propulsion Output Controller in the System Model
///
/// @file PropulsionOutputController.stub.cpp
/// @date 08/07/2016
///

//Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;

namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{
/// Stub handler for Trigger(GearboxOutputStatusUpdated, Function)
///
void PropulsionOutputController::GearboxOutputStatusUpdated( PropulsionOutputController& propulsionOutputController, SourceStatus status )
{
    (void)propulsionOutputController;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
