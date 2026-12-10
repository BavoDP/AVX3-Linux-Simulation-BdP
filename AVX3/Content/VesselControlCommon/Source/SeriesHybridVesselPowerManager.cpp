/// The Series Hybrid implementation of a Vessel Power Manager.
///
///
#include "SeriesHybridVesselPowerManager.h"
#include "OperatingConditionManager.h"
#include "ControlModeManager.h"
#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;

SeriesHybridVesselPowerManager::SeriesHybridVesselPowerManager() :
    _handlePowerModeSTMStateChanged( this, &SeriesHybridVesselPowerManager::HandlePowerModeSTMStateChanged ),
    _powerModeSTM( _handlePowerModeSTMStateChanged )
{
}

void SeriesHybridVesselPowerManager::HandleButtonInputs( const OperatorHMI& operatorHMI, InputSource inputSource )
{
    using Button = SeriesHybridVesselPowerModeSTM::Button;
    const auto buttonSetID = operatorHMI.GlobalIndex();
    CheckButtonEvent( operatorHMI.SeriesHybridElectricInput(), buttonSetID, inputSource, Button::Electric );
    CheckButtonEvent( operatorHMI.SeriesHybridGensetNominalInput(), buttonSetID, inputSource, Button::GensetNominal );
    CheckButtonEvent( operatorHMI.SeriesHybridGensetMaximumInput(), buttonSetID, inputSource, Button::GensetMaximum );
    CheckButtonEvent( operatorHMI.SeriesHybridDieselInput(), buttonSetID, inputSource, Button::Diesel );
}

void SeriesHybridVesselPowerManager::CheckButtonEvent( const Source<HJTypes::Discrete>& buttonSource,
                                                       ButtonID buttonID, InputSource source, SeriesHybridVesselPowerModeSTM::Button button )
{
    const bool buttonEvent = _buttonReceivers[source][button].Update( buttonSource.Value( HJTypes::Discrete::Error ), buttonID );

    if ( buttonEvent )
    {
        _powerModeSTM.HandleButtonPressed( button );
    }
}

void SeriesHybridVesselPowerManager::SynchroniseToPeer( RemoteController& remoteController )
{
    // Synchronise the Vessel Power Mode with the active RemoteDemandController if we're in Standby.
    // We have to do this as we may have started up after a button press changed the Active Power Mode.
    // If any of the Sources we need are NonFunctional, just stay where we are.
    const auto ourPowerMode = PowerMode();
    if ( const auto powerMode = remoteController.VesselPowerMode().Value( ourPowerMode );
            powerMode != ourPowerMode )
    {
        _powerModeSTM.SynchroniseTo( powerMode );
    }
    else
    {
        // No Peer Power Mode to synchronise to, or we are already synchronised, do nothing
    }
}

void SeriesHybridVesselPowerManager::HandlePowerModeSTMStateChanged()
{
    _powerModeSequence.Increment();
}

VesselPowerManager::PowerModeInputAvailability SeriesHybridVesselPowerManager::InputsAvailableToOperator() const
{
    // Series Hybrid Power Modes are always available.
    // The modes unique to Series Hybrid do not even have a spot in the struct, as they can never be dynamically unavailable.
    // We only need to worry about the ones shared with other propulsion types - Electric and Diesel.
    // PENDING - In future we may want to make Diesel mode availability enabled or disabled based on configuration.
    PowerModeInputAvailability availability{};
    availability.Electric = true;
    availability.Diesel = true;
    return availability;
}

HJTypes::Discrete SeriesHybridVesselPowerManager::BatteryDischargeIsAllowed() const
{
    // This is simply a function of Power Mode:
    // Battery Discharge is allowed in all Series Hybrid Power Modes apart from Diesel.
    const auto powerMode = _powerModeSTM.PowerMode();
    switch ( powerMode )
    {
        case AVX3Types::VesselPowerMode::Electric:
        case AVX3Types::VesselPowerMode::GensetNominal:
        case AVX3Types::VesselPowerMode::GensetMaximum:
            return HJTypes::Discrete::On;
        case AVX3Types::VesselPowerMode::Diesel:
            return HJTypes::Discrete::Off;
        default:
            // Should never get here if the PowerModeSTM is correctly implemented:
            _DEBUG_ASSERT_( false );
            return HJTypes::Discrete::Error;
    }
}

AVX3Types::GensetContributionStrategy SeriesHybridVesselPowerManager::GensetContributionDemand() const
{
    // This is simply a function of Power Mode:
    const auto powerMode = _powerModeSTM.PowerMode();
    // Only the first two Strategies are currently implemented for "Nominal" and "Maximum" respectively,
    // there are more bits available for future strategies but these are currently treated as "out of range".
    // The assignment of which is which is arbitrary, the important part is that this mapping is aligned with the
    // Electrical System Interface's Parameters defining the Genset Power Curve for each Strategy.
    // The DanfossSeriesElectricalSystemManager also assumes GensetMaximum is strategy 1.
    switch ( powerMode )
    {
        case AVX3Types::VesselPowerMode::Electric:
            return AVX3Types::GensetContributionStrategy::NotFitted;
        case AVX3Types::VesselPowerMode::GensetNominal:
            // PENDING - Previously, when in Genset Nominal power mode and in Advanced or Three-Axis Control, we set the
            // Genset Contribution Strategy to NotFitted, in order to force the Electrical System to be in Electric mode,
            // to prevent start starting the Genset if the thrust demand gets too high while in Advanced Controls.
            // However using Propulsion-Power based Genset curves to switch the genset on and off hasn't worked well in practice,
            // and Fullers want to use GensetNominal as a "run at low genset power continuously" mode, and this defeated that
            // so we have disabled it until we refine how GensetNominal works.
            return AVX3Types::GensetContributionStrategy{ 0 };
        case AVX3Types::VesselPowerMode::GensetMaximum:
            return AVX3Types::GensetContributionStrategy{ 1 };
        case AVX3Types::VesselPowerMode::Diesel:
            // PENDING - Should we define a new strategy for this? Or set it to NotFitted and
            // assume the ESIU will set it to Maximum when BatteryDischargeIsAllowed is Off?
            // Currently the ESIU forces strategy 1 in this case anyway.
            return AVX3Types::GensetContributionStrategy{ 1 };
        default:
            // Should never get here if the PowerModeSTM is correctly implemented:
            _DEBUG_ASSERT_( false );
            return AVX3Types::GensetContributionStrategy::Error;
    }
}
