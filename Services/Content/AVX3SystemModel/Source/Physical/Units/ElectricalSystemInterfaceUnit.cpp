/// A ElectricalSystemInterfaceUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/ElectricalSystemInterfaceUnit.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels;



AVX3::Node* AVX3::ElectricalSystemInterfaceUnit::NodeByNumber( NodeNumber nodeNumber )
{
    return const_cast<AVX3::Node*>( const_cast<const AVX3::ElectricalSystemInterfaceUnit*>(this)->NodeByNumber( nodeNumber ) );
}

const AVX3::Node* AVX3::ElectricalSystemInterfaceUnit::NodeByNumber( NodeNumber nodeNumber ) const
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

AVX3::ElectricMachineInterface* AVX3::ElectricalSystemInterfaceUnit::ElectricMachineInterface( PropulsionLineLocation location ) const
{
    return IsValid( location ) ? _pelectricMachineInterfaces[location] : nullptr;
}

void AVX3::ElectricalSystemInterfaceUnit::BindSourceOwner( AVX3::ElectricMachineInterface& electricMachineInterface,
    PropulsionLineLocation location )
{
    if ( IsValid( location ) && ( _pelectricMachineInterfaces[location] == nullptr ) )
    {
        _pelectricMachineInterfaces[location] = &electricMachineInterface;
        _pelectricMachineInterfaces[location]->Bind( this );
    }
}
