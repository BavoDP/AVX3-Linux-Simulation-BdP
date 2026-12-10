/// Type definitions for the Transfluid Lever-controlled Hybrid System Model.
/// These make the Model code a lot more concise and easier to see the intent.
///

#pragma once

#include "SystemModelBase/NonRedundantSource.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "TransfluidSystemModel/SystemConstraints.h"
#include "TransfluidTypes/Types.h"


namespace HamJet::Models::System::Transfluid
{

/// Expected Tick period for the Model (and effectively ALL Sources) in System Ticks.
static constexpr uint32_t ModelTickPeriod = 100;

/// Default Timeout for general Sources.
/// Most messages in the Transfluid System have a Cycle Time of 150 ms - and the Rule of Thumb is that the timeout should be 3x the update rate.
/// We'll allow some slack since this is an External non-Dual-Redundant Network...
static constexpr uint16_t DefaultFastTimeout = 1000;

// Forward define for the TransfluidSystemModel::SystemModel class so we can use it as a tag below
class TransfluidSystemModel;
// Other Forward defines
class HybridPropulsionLine;
class CommandStation;


/// Potential source data for a single-redundant Transfluid Source.
/// We could really do with a "Grouped" Non-Redundant Source here - but that's more work than is required...
struct TransfluidPotentialSourceData : public HamJet::Models::System::NonRedundantSourceData<TransfluidSystemModel, ModelTickPeriod>
{
    TransfluidPotentialSourceData() :
        PotentialSourceData( DefaultFastTimeout )
    { }

    explicit TransfluidPotentialSourceData( uint16_t timeout ) :
        PotentialSourceData( timeout )
    { }
};


// System Model containers for the Model items.
template<typename T, uint32_t Capacity>
using ReferenceVector = HamJet::RTE::Collections::ReferenceVector<T, Capacity>;

using HybridPropulsionLineMap = HamJet::Models::System::PropulsionLineSpecific<HybridPropulsionLine*>;
using HybridPropulsionLineVector = ReferenceVector<HybridPropulsionLine, SystemConstraints::MaximumHybridPropulsionLines>;

using CommandStationVector = ReferenceVector<CommandStation, SystemConstraints::MaximumCommandStations>;


/// Cheat function to allow use of Transfluid-specific Diagnostic Codes as if they were the generic HJ-type.
/// This means we are not dependent on AVX3 Types - only Transfluid and HJ Types (as it should be).
inline constexpr HamJet::Types::HJTypes::DiagnosticCode ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode from )
{
    return static_cast<HamJet::Types::HJTypes::DiagnosticCode>( from );
}

}
// namespace HamJet::Models::System::Transfluid
