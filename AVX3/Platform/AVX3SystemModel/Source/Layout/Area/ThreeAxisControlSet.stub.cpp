/// A Stub for the Three Axis Control Set in the System Model
///
/// @file ThreeAxisControlSet.stub.cpp
/// @date 15/05/2017
///

//Includes
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"

// Stub Implementation

namespace HamJet {
namespace Services {
namespace Models {
namespace SystemModels {
namespace AVX3
{
/// Stub Handler for Trigger(ThreeAxisControlSetInputStatusUpdated, Function)
///
void ThreeAxisControlSet::ThreeAxisControlInputStatusUpdated( ThreeAxisControlSet& controlSet, SourceStatus status )
{
    (void)controlSet;
    (void)status;
}

/// Stub Handler for Trigger(ThreeAxisButtonInputStatusUpdated, Function)
///
void ThreeAxisControlSet::ThreeAxisButtonInputStatusUpdated( ThreeAxisControlSet& controlSet, SourceStatus status )
{
    (void)controlSet;
    (void)status;
}

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace Services
} // namespace HamJet
