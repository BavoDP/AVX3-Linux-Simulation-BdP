/// A Battery System Controller in the Corvus ESS Model
///
/// A Battery System Controller (BSC) manages the whole Energy Storage System
///

#include "CorvusESSModel/BatterySystemController.h"
#include "CorvusESSModel/CorvusESSModel.h"

using namespace HamJet::Models::System::CorvusESS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;


void BatterySystemController::SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client )
{
    _faults1.SetClient( client );
    _faults2.SetClient( client );
    _faults3.SetClient( client );
    _minStateOfChargeActiveStrings.SetClient( client );
    _minStateOfChargeLiveStrings.SetClient( client );
    _stateOfHealth.SetClient( client );
    _averageActiveStringVoltage.SetClient( client );
    _totalPower.SetClient( client );
    _totalCurrent.SetClient( client );
    _maximumCellTemperature.SetClient( client );
    _minimumCellTemperature.SetClient( client );
    _ambientBatteryTemperature1.SetClient( client );
    _ambientBatteryTemperature2.SetClient( client );
    _availableDischargeEnergy.SetClient( client );
    _availableChargePower.SetClient( client );
    _availableDischargePower.SetClient( client );
    _numberOfConnectedStrings.SetClient( client );
    _busVoltage.SetClient( client );
    _gen1Heartbeat.SetClient( client );
    _chargeCurrentLimit.SetClient( client );
    _dischargeCurrentLimit.SetClient( client );
    _gen4Heartbeat.SetClient( client );
    _packControllerStatus.SetClient( client );
    _gen4Faults.SetClient( client );
    _gen4Warnings.SetClient( client );
}

bool BatterySystemController::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _faults1 ) &&
        visitor.Visit( _faults2 ) &&
        visitor.Visit( _faults3 ) &&
        visitor.Visit( _minStateOfChargeActiveStrings ) &&
        visitor.Visit( _minStateOfChargeLiveStrings ) &&
        visitor.Visit( _stateOfHealth ) &&
        visitor.Visit( _averageActiveStringVoltage ) &&
        visitor.Visit( _totalPower ) &&
        visitor.Visit( _totalCurrent ) &&
        visitor.Visit( _maximumCellTemperature ) &&
        visitor.Visit( _minimumCellTemperature ) &&
        visitor.Visit( _ambientBatteryTemperature1 ) &&
        visitor.Visit( _ambientBatteryTemperature2 ) &&
        visitor.Visit( _availableDischargeEnergy ) &&
        visitor.Visit( _availableChargePower ) &&
        visitor.Visit( _availableDischargePower ) &&
        visitor.Visit( _numberOfConnectedStrings ) &&
        visitor.Visit( _busVoltage ) &&
        visitor.Visit( _gen1Heartbeat ) &&
        visitor.Visit( _chargeCurrentLimit ) &&
        visitor.Visit( _dischargeCurrentLimit ) &&
        visitor.Visit( _gen4Heartbeat ) &&
        visitor.Visit( _packControllerStatus ) &&
        visitor.Visit( _gen4Faults ) &&
        visitor.Visit( _gen4Warnings );
    return keepHosting;
}

bool BatterySystemController::HasFault() const
{
    // Note that we don't check the Gen1 faults directly here - these are checked at the String
    // level because for Gen1 we don't have string level flags, so we have to make each
    // string in the UI red if we know one of them has a fault.

    // Will return false if Gen4 Faults is not fitted
    return !_gen4Faults.Value( {} ).IsEmpty();
}

bool BatterySystemController::HasLossOfRedundancy() const
{
    return _packControllerStatus.Value( {} ).Contains( CorvusESSTypes::PackControllerStatusFlagID::PackControllerRedundancyLost );
}
