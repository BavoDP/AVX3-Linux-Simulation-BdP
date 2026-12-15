/// Utility functions for working with AVX3Types
///

#pragma once

// Includes
#include <stdint.h>
#include "HJDataUtilities/BitArithmetic.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

namespace HamJet::Types::AVX3Types::Utilities
{

void UnpackInstanceCode( InstanceCode code,
    uint_fast8_t& locationIndex,
    uint_fast8_t& areaIndex,
    uint_fast8_t& controlStationIndex,
    uint_fast8_t& operatingPositionIndex,
    uint_fast8_t& controlSetIndex,
    uint_fast8_t& displayControllerIndex,
    uint_fast8_t& remoteControllerIndex,
    uint_fast8_t& index );

void PackInstanceCode( InstanceCode& instanceCode, uint_fast8_t locationIndex );

void UnpackXCPElectricalSystemInstanceCode( XCPElectricalSystemInstanceCode code,
                                            uint_fast8_t& systemIndex,
                                            uint_fast8_t& subsytemIndex,
                                            HamJet::Types::HJTypes::ElectricalSystemFunction& systemFunction );

void UnpackElectricalSystemInstanceCode( ElectricalSystemInstanceCode code,
                                         HamJet::Types::HJTypes::ElectricalSystemModelType& systemModel,
                                         HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex& index,
                                         HamJet::Types::HJTypes::ExternalElectricalSystemFunctionSubSection& subSection );

bool IsOperational( OperatingCondition operatingCondition );
}
