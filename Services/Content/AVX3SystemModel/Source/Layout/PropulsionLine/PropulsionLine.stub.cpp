/// A Stub for the Propulsion Line in the System Model
///
/// @file PropulsionLine.stub.cpp
/// @date 08/07/2016
///

//Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;

namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{
/// Stub Handler for Trigger(PropulsionLineModeStatusUpdated, Function)
///
void PropulsionLine::PropulsionLineModeStatusUpdated( PropulsionLine& propulsionLine, SourceStatus status )
{
    (void)propulsionLine;
    (void)status;
}

/// Stub Handler for Trigger(ControlFeedbackStatusUpdated, Function)
///
void PropulsionLine::ControlFeedbackStatusUpdated( PropulsionLine& propulsionLine, SourceStatus status )
{
    (void)propulsionLine;
    (void)status;
}

/// Stub Handler forTrigger(IndicationFeedbackStatusUpdated, Function)
///
void PropulsionLine::IndicationFeedbackStatusUpdated( PropulsionLine& propulsionLine, SourceStatus status )
{
    (void)propulsionLine;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
