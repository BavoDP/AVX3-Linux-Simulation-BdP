#include "ChargeControllerDirector.h"
#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "InTechCCLModelManager.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "MembershipManager.h"

using namespace AVX3;
using HamJet::Types::HJTypes::ChargeControllerInterfaceType;
using namespace HamJet::Models::SystemModels::AVX3;

void ChargeControllerDirector::HandleNewNodeRecordLoaded()
{
    _builder.Destroy();
    if ( !ESIUControlInterface::NodeRecordExists() )
    {
        return;
    }

    const auto& binding = ESIUControlInterface::Binding();
    if ( binding.InTechCLL.ChargeControllerCount > 0 )
    {
        _builder.Emplace<InTechCCLManager>( ESIUControlInterfaceParameters::ChargeControllerInterfaceSourceAddress() );
        // This call comes *after* HandleNewParametersLoaded in the node record update sequence
        // so we have to call this manually here
        Instance().HandleNewParametersLoaded();
        Instance().InitInlets( binding.InTechCLL.ChargeControllerCount );
    }
    // PENDING: Other interfaces (as well as NRC check that only one type of interface at a time is supported, unless that changes too)
    // else: Leave un-built, either NotFitted or unsupported
}

void ChargeControllerDirector::HandleNewParametersLoaded()
{
    if ( Exists() )
    {
        Instance().HandleNewParametersLoaded();
    }
}

void ChargeControllerDirector::FastTick()
{
    if ( Exists() )
    {
        Instance().FastTick();
    }
}

void ChargeControllerDirector::SlowTick()
{
    if ( Exists() )
    {
        Instance().SlowTick();
        for ( uint32_t i = 0; i < InletCount(); ++i )
        {
            Instance().UpdateInletDiagnostics( i );
        }
    }
}

void ChargeControllerDirector::HandleElectricalSystemDemandUpdated( const ElectricalSystemController& electricalSystemController,
                                                                    const SourceEvents& eventFlags )
{
    // Handle both Updates and Expiries, but only from our Leader.
    // The Electrical System Controller may be bound to a Vessel or Propulsion Control Unit,
    // but this will always match our Leader Unit type.
    if ( Exists() && MembershipManager::IsLastSeenLeader( *electricalSystemController.BoundUnit() ) )
    {
        Instance().SetLockAndChargePermission( electricalSystemController.ShoreChargingInletLockIsAllowed().Value( false ) );
    }
}
