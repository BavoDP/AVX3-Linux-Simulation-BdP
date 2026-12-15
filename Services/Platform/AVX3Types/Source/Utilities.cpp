/// Utility functions for working with AVX3Types
///

// Includes
#include "AVX3Types/Utilities.h"
#include "HJTypes/Types.h"


using namespace HamJet::Types::HJTypes;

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
    uint_fast8_t& index )
{
    locationIndex = ((uint16_t)code & (uint16_t)InstanceCode::LocationMask) >>
                    BIT_POSN16( (uint16_t)InstanceCode::LocationMask );
    areaIndex = ((uint16_t)code & (uint16_t)InstanceCode::AreaMask) >>
                BIT_POSN16( (uint16_t)InstanceCode::AreaMask );
    controlStationIndex = ((uint16_t)code & (uint16_t)InstanceCode::ControlStationMask) >>
                          BIT_POSN16( (uint16_t)InstanceCode::ControlStationMask );
    operatingPositionIndex = ((uint16_t)code & (uint16_t)InstanceCode::OperatingPositionMask) >>
                             BIT_POSN16( (uint16_t)InstanceCode::OperatingPositionMask );
    controlSetIndex = ((uint16_t)code & (uint16_t)InstanceCode::ControlSetMask) >>
                      BIT_POSN16( (uint16_t)InstanceCode::ControlSetMask );
    displayControllerIndex = ((uint16_t)code & (uint16_t)InstanceCode::DisplayControllerMask) >>
                             BIT_POSN16( (uint16_t)InstanceCode::DisplayControllerMask );
    remoteControllerIndex = ((uint16_t)code & (uint16_t)InstanceCode::RemoteControllerMask) >>
                            BIT_POSN16( (uint16_t)InstanceCode::RemoteControllerMask );
    index = ((uint16_t)code & (uint16_t)InstanceCode::IndexMask) >>
            BIT_POSN16( (uint16_t)InstanceCode::IndexMask );
}

void PackInstanceCode(InstanceCode& instanceCode, uint_fast8_t locationIndex )
{
    // PENDING: Implement
    (void)instanceCode;
    (void)locationIndex;
}

void PackInstanceCode( InstanceCode& instanceCode,
    uint_fast8_t areaIndex,
    uint_fast8_t controlStationIndex,
    uint_fast8_t operatingPositionIndex,
    uint_fast8_t controlSetIndex )
{
    // PENDING: Implement
    (void)instanceCode;
    (void)areaIndex;
    (void)controlStationIndex;
    (void)operatingPositionIndex;
    (void)controlSetIndex;
}

void UnpackXCPElectricalSystemInstanceCode( XCPElectricalSystemInstanceCode code,
    uint_fast8_t& systemIndex,
    uint_fast8_t& subsytemIndex,
    ElectricalSystemFunction& systemFunction )
{
    systemIndex = ((uint16_t)code & (uint16_t)XCPElectricalSystemInstanceCode::SystemIndexMask) >>
                    BIT_POSN16( (uint16_t)XCPElectricalSystemInstanceCode::SystemIndexMask );
    subsytemIndex = ((uint16_t)code & (uint16_t)XCPElectricalSystemInstanceCode::SubSystemIndexMask) >>
                    BIT_POSN16( (uint16_t)XCPElectricalSystemInstanceCode::SubSystemIndexMask );
    systemFunction = static_cast<ElectricalSystemFunction>(
                            ((uint16_t)code & (uint16_t)XCPElectricalSystemInstanceCode::SystemFunctionMask) >>
                            BIT_POSN16( (uint16_t)XCPElectricalSystemInstanceCode::SystemFunctionMask ) );
}

bool IsOperational( OperatingCondition operatingCondition )
{
    return ( ( operatingCondition == OperatingCondition::FullyOperational) ||
             ( operatingCondition == OperatingCondition::OperationalWithNonCriticalFaults ) );
}

void UnpackElectricalSystemInstanceCode( ElectricalSystemInstanceCode code,
    ElectricalSystemModelType& systemModel,
    ExternalElectricalSystemFunctionIndex& index,
    ExternalElectricalSystemFunctionSubSection& subSection )
{
    systemModel = static_cast<ElectricalSystemModelType>(
                  ((uint16_t)code & (uint16_t)ElectricalSystemInstanceCode::SystemModelMask) >>
                  BIT_POSN16( (uint16_t)ElectricalSystemInstanceCode::SystemModelMask ) );
    index = static_cast<ExternalElectricalSystemFunctionIndex>(
                ((uint16_t)code & (uint16_t)ElectricalSystemInstanceCode::IndexMask) >>
                BIT_POSN16( (uint16_t)ElectricalSystemInstanceCode::IndexMask ) );
    subSection = static_cast<ExternalElectricalSystemFunctionSubSection>(
                ((uint16_t)code & (uint16_t)ElectricalSystemInstanceCode::SubSectionMask) >>
                BIT_POSN16( (uint16_t)ElectricalSystemInstanceCode::SubSectionMask ) );
}


}
