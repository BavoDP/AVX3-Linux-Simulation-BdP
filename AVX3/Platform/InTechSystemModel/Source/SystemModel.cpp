#include "InTechSystemModel/SystemModel.h"
#include "InTechCCLTypes/Types.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Models::System::InTech;
using namespace HamJet::Protocols;
using namespace HamJet::Types::InTechCCLTypes;
using namespace HamJet::Data::Utilities;

ChargeController::ChargeController( ISO11783Protocol::Address address, bool checkCRCOnSafePlugStates, std::optional<uint64_t> electricVesselCommunicationControllerID ) :
    _address( address ),
    _checkCRCOnSafePlugStates( checkCRCOnSafePlugStates ),
    _electricVesselCommunicationControllerID( electricVesselCommunicationControllerID )
{}
void ChargeController::Tick()
{
    ChargingState.Tick();
    EVSEChargingValues1.Tick();
    EVSEChargingValues2.Tick();
    SafePlugStates.Tick();
    Temperature.Tick();
    Shutdown.Tick();
}

bool ChargeController::NoComms() const
{
    // The model Tick is paused during reset operations, which allows for a grace period
    // for the CCL to sleep, wake, and return to functionality after a Reset.
    return ( !SafePlugStates.IsFunctional() ||
             !ChargingState.IsFunctional() ||
             !EVSEChargingValues1.IsFunctional() ||
             !EVSEChargingValues2.IsFunctional() ||
             !Temperature.IsFunctional() ||
             !Shutdown.IsFunctional() );
}

bool ChargeController::InSafeState() const
{
    return ChargingState.IsFunctional() &&
           ( ChargingState.Value().CCL_State == CCLState::SafeState );
}

bool ChargeController::InSafeStateWithNoRecognisedError() const
{
    if ( !InSafeState() || !Shutdown.IsFunctional() )
    {
        // Not in Safe State, or don't have an Error Number Source.
        // All good (or undetectable)
        return false;
    }

    // All "Safe State" Error Numbers have corresponding Electrical System Errors (Shore Charging Safety Shutdown: <Reason>).
    // This function is used to trigger a "catch-all" Error when we see a Safe State without one of these recognised Errors.
    // This could be because of a Protocol mismatch or a CCL bug, but because we know we can't leave Safe State without a Reset,
    // and that Shore Charging will not work while in Safe State, we still need an Alarm response even though we can't report
    // a specific reason for the Error.
    const auto errorNumber = Shutdown.Value().CCL_ErrorNumber;
    // The CCL Error Number follows a known convention, so we can avoid needing a big exhaustive switch here.
    // Safe State Errors are all in a contiguous block, starting at:
    const auto firstSafeState = CCLErrorNumber::SafeStateApplStateError;
    // and ending at:
    const auto lastSafeState = CCLErrorNumber::SafeStateInternalSupply;
    // Assuming new Safe State Error Numbers are added contiguously, this assert will fail when a new one is added.
    // Adding the new Error and updating lastSafeState to fix the assert should be done at the same time.
    static_assert( !HamJet::Types::IsInRange( CCLErrorNumber{ Enum::Value( lastSafeState ) + 1 } ),
                   "A new CCL Safe State Error Number needs to be added to the Electrical System Errors." );

    // If we get here we are in Safe State, so we need to return true if the error number is NOT in the known Safe State range.
    return !( ( firstSafeState <= errorNumber ) && ( errorNumber <= lastSafeState ) );
}

bool ChargeController::PlugFault() const
{
    return SafePlugStates.IsFunctional() &&
           ( SafePlugStates.Value().CCL_PlugState == PlugState::Defect );
}

bool ChargeController::LockFault() const
{
    return ChargingState.IsFunctional() &&
           ( ChargingState.Value().CCL_LockState == LockState::Error );
}

bool ChargeController::EVSEFault() const
{
    if ( !Shutdown.IsFunctional() )
    {
        return false;
    }
    const auto status = Shutdown.Value().EVSE_StatusCode;
    return ( status == EVSEStatus::EVSEMalfunction ) ||
           ( status == EVSEStatus::EVSEEmergencyShutdown );
}

bool SystemModel::AddChargeController( ISO11783Protocol::Address address, bool checkCRCOnSafePlugStates, std::optional<uint64_t> electricVesselCommunicationControllerID )
{
    return _chargeControllers.Add( ChargeController{ address, checkCRCOnSafePlugStates, electricVesselCommunicationControllerID } );
}

ChargeController* SystemModel::FindChargeController( ISO11783Protocol::Address address )
{
    auto* pccl = std::find_if( _chargeControllers.begin(), _chargeControllers.end(),
                               [address]( const ChargeController& ccl )
                               {
                                   return ccl.Address() == address;
                               } );
    return ( pccl != _chargeControllers.end() ) ? pccl : nullptr;
}

void SystemModel::Tick()
{
    // Clean up the Timer if it has expired:
    if ( _wakeUpGraceTimer.IsExpired() )
    {
        _wakeUpGraceTimer.Stop();
    }
    // While it's active, fail set by pausing the Tick and wait for the CCLs to wake up:
    if ( _wakeUpGraceTimer.IsActive() )
    {
        return;
    }

    for ( auto& ccl : _chargeControllers )
    {
        ccl.Tick();
    }
}

void SystemModel::HandleCCLResetStarted()
{
    // Re-start the timer even if it is already running
    _wakeUpGraceTimer.Start( _WakeUpGraceTime );
}
