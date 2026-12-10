#include "DanfossECSModel/DCLink.h"
#include "DanfossECSModel/DanfossECSModel.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;

namespace
{
    bool V1InsulationFault( const DCLink& dcLink )
    {
        return dcLink.Warnings().Contains( DanfossECSTypes::DCLinkWarningFlagID::InsulationFault );
    }

    bool V2InsulationFault( const DanfossECSModel* pmodel )
    {
        if ( pmodel == nullptr )
        {
            return false;
        }

        static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
        const auto* pecs = pmodel->EditronControlSystems().ItemIfExists( 0 );
        if ( pecs == nullptr )
        {
            return false;
        }
        return pecs->ECSWarningWord1().ValueOr( {} ).Contains( DanfossECSTypes::ECSWarningWord1FlagID::DCLinkInsulationMonitorAlarm );
    }
}

bool DCLink::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _voltage ) &&
        visitor.Visit( _status ) &&
        visitor.Visit( _v1Warnings );

    return keepHosting;
}

void DCLink::SetParentSystem( DanfossECSModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.SetDCLink( *this );
}

bool DCLink::HasInsulationFault() const
{
    return ( V1InsulationFault( *this ) || V2InsulationFault( _pparentSystem ) );
}

bool DCLink::HasFault() const
{
    if ( _pparentSystem == nullptr )
    {
        return false;
    }

    static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
    const auto* pecs = _pparentSystem->EditronControlSystems().ItemIfExists( 0 );
    if ( pecs == nullptr )
    {
        return false;
    }

    constexpr ECSWarningWord1Flags dcLinkECSWarnings(
    {
        DanfossECSTypes::ECSWarningWord1FlagID::DCLinkRedundantPowerSupplyFailure,
        DanfossECSTypes::ECSWarningWord1FlagID::DCLinkCapacitorPressureAlarm,
        DanfossECSTypes::ECSWarningWord1FlagID::DCLinkTemperatureHighHigh
    } );

    // PENDING: Not yet certain whether this should count towards DC-Link Faults
    // We only raise a Warning on this, however it does represent a real fault with the DC-Link.
    // The only reason it's a Warning rather than an Alarm is that Danfoss have a way to fall-back to another sensor.
    constexpr IOWarningWord1Flags dcLinkIOWarnings(
    {
        DanfossECSTypes::IOWarningWord1FlagID::BusBarVoltageSignalInvalid
    } );
    return pecs->ECSWarningWord1().ValueOr( {} ).ContainsAny( dcLinkECSWarnings ) ||
           pecs->IOWarningWord1().ContainsAny( dcLinkIOWarnings );

}

HJTypes::OperationalStatus DCLink::OperationalStatus() const
{
    if ( !_status.IsFitted() )
    {
        return HJTypes::OperationalStatus::NotFitted;
    }
    else if ( _status.IsDysfunctional() )
    {
        return HJTypes::OperationalStatus::Invalid;
    }
    else
    {
        return _status.Value( { } ).Contains( DanfossECSTypes::DCLinkStatusFlagID::DCLinkUp ) ?
            HJTypes::OperationalStatus::Online :
            HJTypes::OperationalStatus::Offline;
    }
}
