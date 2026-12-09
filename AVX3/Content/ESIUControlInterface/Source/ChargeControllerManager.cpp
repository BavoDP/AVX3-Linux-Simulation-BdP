#include "ChargeControllerManager.h"
#include "HJTypes/Types.h"
#include "XCTypes/Types.h"
#include "HJDataUtilities/BaseTypes.h"


using namespace AVX3;
using namespace HamJet::Types;

HamJet::RTE::Collections::Flags16<HJTypes::ShoreChargingInletStatusFlagID> InletDiagnostics::InletStatus() const
{
    return ( _pmanager != nullptr ) ? _pmanager->InletStatus( _inlet ) : ChargeControllerManager::InletStatusFlags{};
}

HJTypes::ShoreChargingChargeState InletDiagnostics::ChargeState() const
{
    return ( _pmanager != nullptr ) ? _pmanager->ChargeState( _inlet ) : HJTypes::ShoreChargingChargeState::NotFitted;
}

HJTypes::Discrete InletDiagnostics::DisconnectorState() const
{
    return ( _pmanager != nullptr ) ? _pmanager->DisconnectorState( _inlet ) : HJTypes::Discrete::NotFitted;
}

HJTypes::PreChargingState  InletDiagnostics::PreChargeState() const
{
    return ( _pmanager != nullptr ) ? _pmanager->PreChargeState( _inlet ) : HJTypes::PreChargingState::Off;
}

void InletDiagnostics::UpdateInletDiagnostics()
{
    _actualInletVoltageDiagnostic.Update( _pmanager->ChargeQuantities( _inlet ).Voltage, IsInRange );
    _actualChargeCurrentDiagnostic.Update( _pmanager->ChargeQuantities( _inlet ).Current, IsInRange );
    _temperatureMeasurementHighSideDiagnostic.Update( _pmanager->TemperatureMeasurements( _inlet ).DCInletHighSide, IsInRange );
    _temperatureMeasurementLowSideDiagnostic.Update( _pmanager->TemperatureMeasurements( _inlet ).DCInletLowSide, IsInRange );
}

