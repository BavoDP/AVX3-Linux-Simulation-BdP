/// An XCIU in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/ExternalControlInterfaceUnit.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


// Functions
namespace
{
    bool MatchOperatorHMI( const OperatorHMI& operatorHMI,
                           const AreaIndex& area,
                           const ControlStationIndex& controlStation,
                           const OperatingPositionIndex& operatingPosition )
    {
        return ( operatorHMI.ParentControlStation() != nullptr &&
                 operatorHMI.ParentControlStation()->AreaIndex() == area &&
                 operatorHMI.ParentControlStation()->Index() == controlStation &&
                 operatorHMI.ParentOperatingPosition() != nullptr &&
                 operatorHMI.ParentOperatingPosition()->Index() == operatingPosition );
    }
}

Node* ExternalControlInterfaceUnit::NodeByNumber( NodeNumber nodeNumber )
{
    switch ( (uint8_t)nodeNumber )
    {
    case 0:
        return &_busGuardianNodeA;
    case 1:
        return &_busGuardianNodeB;
    case 2:
        return &_controlNode;
    }
    return nullptr;
}

const Node* ExternalControlInterfaceUnit::NodeByNumber( NodeNumber nodeNumber ) const
{
    switch ( ( uint8_t )nodeNumber )
    {
    case 0:
        return &_busGuardianNodeA;
    case 1:
        return &_busGuardianNodeB;
    case 2:
        return &_controlNode;
    }
    return nullptr;
}

ExternalHybridControlInterface* ExternalControlInterfaceUnit::ExternalHybridControlInterface( PropulsionLineLocation location ) const
{
    return HamJet::Types::IsValid( location ) ? _pexternalHybridControlInterfaces[location] : nullptr;
}

OperatorHMI* ExternalControlInterfaceUnit::AssociatedHMI( AreaIndex area, ControlStationIndex controlStation, OperatingPositionIndex operatingPosition ) const
{
    // Cast-away the 'const'  - the key thing is that the this* of this OperatorHMI* is 'const' - not
    // the resulting OperatorHMI.
    // PENDING - I'm not sure that is very const-correct, but following the existing pattern in PropulsionControlUnit::SharedGearboxInput
    return const_cast<HamJet::Models::SystemModels::AVX3::OperatorHMI*>( _associatedOperatorHMIs.Find( MatchOperatorHMI, area, controlStation, operatingPosition ) );
}

void ExternalControlInterfaceUnit::BindSourceOwner( AVX3::ExternalHybridControlInterface& systemFunction,
                                                    PropulsionLineLocation location )
{
    if ( HamJet::Types::IsValid( location ) && ( _pexternalHybridControlInterfaces[location] == nullptr ) )
    {
        _pexternalHybridControlInterfaces[location] = &systemFunction;
        _pexternalHybridControlInterfaces[location]->Bind( this );
    }
}
