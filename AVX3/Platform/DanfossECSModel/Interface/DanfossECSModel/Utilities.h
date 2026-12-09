/// Utility functions for working with DanFossEcs Model
///

#pragma once

// Includes


#include "DanfossECSTypes/Types.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"
#include "DanfossECSModel/SystemConstraints.h"

#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "HJDataUtilities/Discretionary.h"
#include "HJTypes/Types.h"

namespace HamJet::Models::System::DanfossECS::Utilities
{
    HamJet::Types::HJTypes::OperationalStatus GetStatus( HamJet::Data::Utilities::Discretionary<HamJet::Types::DanfossECSTypes::V2ConverterState> v2State,
                                                         HamJet::Data::Utilities::Discretionary<V1ConverterStatusFlags> v1Status );
    HamJet::Types::HJTypes::OperationalStatus GetStatus( HamJet::Types::DanfossECSTypes::V1ModuleState moduleState );

    template<typename FlagIDT>
    using LocationMap = HamJet::RTE::Collections::UnorderedFlatMap<
        HamJet::Types::HJTypes::PropulsionLineLocation, FlagIDT,
        SystemConstraints::MaximumElectricPropulsionLines>;
}
