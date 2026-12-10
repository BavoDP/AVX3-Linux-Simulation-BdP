/// This class only exists to re-broadcast the Electrical System Clear Faults Sequence to ESIUs
/// when they are on the propulsion-line, because they don't track the VCU so can't handle messages
/// from it (and they are filtered out on the propulsion-line bus anyway).
/// It just forwards the sequence set by the Vessel Controller.
/// PENDING: This is a temporary fix to get electrical system fault clearing working with propulsion-line ESIUs
///          After Waianakarua this should be replaced with a better design.
///

#pragma once

#include "RateLimitedSender.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"

namespace AVX3
{
// PENDING - This sends a RemoteElectricalSystemDemand message, which may be mis-named
class PropulsionLineElectricalSystemController
{
public:

    /// @attribute Handler(ElectricalSystemDemandUpdated, Function)
    ///
    static void HandleElectricalSystemDemandUpdated( const HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ElectricalSystemOperationUpdated, Function)
    ///
    static void HandleElectricalSystemOperationUpdated( const HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:

    static inline RateLimitedSender _demandSender;
    static inline RateLimitedSender _operationSender;
};
}
