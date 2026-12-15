/// A Stub for the BackupDemandController
///
/// @file BackupDemandController.stub.cpp
/// @date 08/07/2016
///

//Includes
#include "AVX3SystemModel/Layout/PropulsionLine/BackupDemandController.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;

namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{
/// Stub Handler for Trigger(BackupGearboxDemandStatusUpdated, Function)
///
void BackupDemandController::BackupGearboxDemandStatusUpdated( BackupDemandController& backupDemandController, SourceStatus status )
{
    (void)backupDemandController;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
