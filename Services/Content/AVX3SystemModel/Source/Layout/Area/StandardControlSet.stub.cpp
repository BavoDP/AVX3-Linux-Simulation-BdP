/// A Stub for a Standard Control Set in the System Model
///
/// @file StandardControlSet.stub.cpp
/// @date 08/07/2016
///

//Includes
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;

namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{
/// Stub handler for Trigger(StandardControlSetInputStatusUpdated, Function)
///
void StandardControlSet::StandardControlSetInputStatusUpdated( StandardControlSet& controlSet, SourceStatus status )
{
    (void)controlSet;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
