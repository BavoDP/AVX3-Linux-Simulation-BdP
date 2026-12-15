// A Stub for a Jet in the System Model
///
/// @file Jet.stub.cpp
/// @date 08/07/2016
///

//Includes
#include "AVX3SystemModel/Layout/PropulsionLine/Jet.h"

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Patterns;


namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{

/// Stub handler for Trigger(JetFeedbackStatusUpdated, Function)
///
void Jet::JetFeedbackStatusUpdated( Jet& jet, SourceStatus status )
{
    (void)jet;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
