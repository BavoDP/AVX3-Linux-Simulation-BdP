#pragma once

#include  "AVX3SystemModel/Layout/ElectricalSystemController.h"

namespace AVX3
{
    class ElectricalSystemOperationManager
    {
    public:

        /// Handle the Electrical System Operation being updated
        /// @attribute Handler(ElectricalSystemOperationUpdated, Function)
        ///
        static void HandleElectricalSystemOperationUpdated( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle the conclusion of a Start / Stop operation
        /// @attribute Handler(StartStopOperationConcluded, Function)
        ///
        static void HandleStartStopOperationConcluded( bool operationSucceeded );


    private:
        ElectricalSystemOperationManager() = delete;

        static void HandleResetOperation( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController );
        static void HandleStartStopOperation( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController );
        static void HandleGensetWarmUpOperation( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController );
    };
}
