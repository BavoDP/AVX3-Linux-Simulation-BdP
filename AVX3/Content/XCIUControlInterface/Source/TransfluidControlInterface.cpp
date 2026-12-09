/// Manages the Transfluid and AVX3 message interface between the local AVX3 System and the Transfluid Lever-controlled Hybrid System on
/// an 11-bit CANopen External Network.
///

// Includes
#include "TransfluidTypes/Types.h"
#include "HJNetworkComms/NetworkService.h"

#include "OperatingConditionManager.h"
#include "SystemModelManager.h"
#include "MembershipManager.h"

#include "XCPOutputManager.h"
#include "TransfluidTypeConvert.h"
#include "HJDataUtilities/Convert.h"

#include "Generated/NetworkMap.h"
#include "TransfluidControlInterface.h"
#include "XCIUControlInterface.h"

#include "XCIUControlInterfaceParameters.h"

using HamJet::RTE::Timing::ExpiryTimer;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols::TransfluidProtocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types::TransfluidTypes;
using namespace HamJet::Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::Data::Utilities::Convert;

using namespace AVX3;


// Local Data
// We assume Transfluid is in control by default. It probably won't be, but we need to negotiate to establish who is ...
bool TransfluidControlInterface::_transfluidControlSetInControl = true;
bool TransfluidControlInterface::_hjInControl = false;

NetworkPortReference TransfluidControlInterface::_transfluidNetworkID = NoNetwork;
TransfluidSystemModelManager TransfluidControlInterface::_transfluidModelManager;

// The order of this array matches the private 'Location' enum
TransfluidControlInterface::DrivetrainDemandSet TransfluidControlInterface::_drivetrainDemands[MaximumTransfluidPropulsionLines];
// The order of this array matches the order of the HybridPropulsionLines in the Transfluid System Model
TransfluidControlInterface::AVXExternalHybridFeedbackSender TransfluidControlInterface::_avxExternalHybridFeedbackSenders[MaximumTransfluidPropulsionLines];


// Local Functions

void TransfluidControlInterface::AVXExternalHybridFeedbackSender::Reset()
{
    bool dummy;

    Availabilities.DetectChange( dummy, false, false, false, false );
    PowerMode.DetectChange( dummy, AVX3Types::PropulsionLinePowerMode::Invalid );
    PropulsionLineRPM.DetectChange( dummy, HJTypes::RPM::Error );
    RateLimiter.Reset();
}


void TransfluidControlInterface::HandleTransfluidSystemModelUpdated()
{
    for ( auto& sender : _avxExternalHybridFeedbackSenders )
    {
        // Reset all the Senders (The order of this array matches the order of the HybridPropulsionLines in the Transfluid System Model)
        sender.Reset();
    }
    // return to default state, until we establish otherwise ...
    _transfluidControlSetInControl = true;
    _hjInControl = false;
}

void TransfluidControlInterface::HandleAVX3SystemModelUpdated()
{
    for ( auto& item : _drivetrainDemands )
    {
        item.pAVX3PropulsionLine = nullptr;
        item.Gear = GearState::Neutral;
        item.Throttle = Percent::Minimum;
    }
    // Link our locally-stored Transfluid-side Demands to the AVX3 System Model component
    // The order of this array matches the private 'Location' enum
    if ( auto* pport = SystemModelManager::Instance().SystemModel().FindPropulsionLine( HJTypes::PropulsionLineLocation::PortOuter );
         pport != nullptr )
    {
        _drivetrainDemands[DrivetrainDemandSet::Location::Port].pAVX3PropulsionLine = pport;
    }
    if ( auto* pstarboard = SystemModelManager::Instance().SystemModel().FindPropulsionLine( HJTypes::PropulsionLineLocation::StarboardOuter );
         pstarboard != nullptr )
    {
        _drivetrainDemands[DrivetrainDemandSet::Location::Starboard].pAVX3PropulsionLine = pstarboard;
    }
}

bool TransfluidControlInterface::OKToSend()
{
    // PENDING: We always assume that an ExternalHybrid is a Transfluid vessel, and that
    // the XCIU Standard control set represents the Transfluid system. This will need to
    // change for future ExternalHybrid implementations.
    return ( _transfluidNetworkID != NoNetwork &&
             XCIUControlInterfaceParameters::PropulsionType() == HJTypes::VesselPropulsionType::ExternalHybrid );
}

void TransfluidControlInterface::HandleExternalNetwork1Established( NetworkPortReference networkReference )
{
    // At this point we have attempted to load a Node Record AND the External Network has been established - guaranteed.
    // The Transfluid protocol is currently hard-coded to be on ExternalNetwork1 in XCIUControlInterfaceNetworkStack.xml

    _transfluidNetworkID = networkReference;
}

void TransfluidControlInterface::HandleInControlSetUpdated( RemoteController& remoteController )
{
    if ( XCIUControlInterface::NodeRecordExists() &&
         XCIUControlInterface::Configuration().ExternalControlStationIsFitted )
    {
        const auto context = remoteController.InControlSetContext().Latched();
        // Assume TF is in Control, if we have a functionality fault
        _transfluidControlSetInControl = !context.has_value() ||
                                         context.value().ControlSetMatches( XCIUControlInterface::Configuration().ExternalControlStation.AreaIndex,
                                                                            XCIUControlInterface::Configuration().ExternalControlStation.ControlStationIndex,
                                                                            0, 0, HJTypes::ControlSetType::Standard );
    }
    else
    {
        // return to default state
        _transfluidControlSetInControl = true;
    }
}

void TransfluidControlInterface::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine )
{
    if ( auto* ptransfluidModelItem = _transfluidModelManager.SystemModel().FindHybridPropulsionLine( propulsionLine.BoundLocation() );
         ptransfluidModelItem != nullptr )
    {
        // ALWAYS Enable if the Mode Source is Dysfunctional - only Disable if we KNOW FOR SURE it is in Backup or Local
        ptransfluidModelItem->SetSourcesEnabled( propulsionLine.Mode().IsDysfunctional() ||
                                                 ( propulsionLine.Mode().NotEquals( AVX3Types::PropulsionLineMode::Backup ) &&
                                                   propulsionLine.Mode().NotEquals( AVX3Types::PropulsionLineMode::Local ) ) );
        if ( auto *ptransfluidStation = _transfluidModelManager.SystemModel().FindCommandStation( NodeID::TransfluidStation );
             ptransfluidStation != nullptr )
        {
            ptransfluidStation->SetSourcesEnabled( !AllPropulsionLinesDisabled() );
        }
    }
}


void TransfluidControlInterface::HandleCommandStationUpdated( Transfluid::CommandStation& updatee, const SourceEvents& eventFlags )
{
    if ( &updatee == _transfluidModelManager.SystemModel().FindCommandStation( NodeID::HJStation ) && updatee.IsInCommand().Value( false ) )
    {
        // Enable when the HJ-Station is in-command - and NEVER Disable.
        // This keeps the global Command Station Sources kosher.
        updatee.SetSourcesEnabled( true );
    }
}


// ===== "Tick"-triggered 'Send' Functions =====

void TransfluidControlInterface::SendDrivetrainControlRequest()
{
    // Early return if the required infrastructure is not up-and-running yet (OR configured OFF)
    if ( !OKToSend() )
    {
        return;
    }

    DrivetrainControlRequestHJ message;

    message.StationActive = OperatingConditionManager::IsOperational();

    // The transfer of control mechanism is essentially a pair of SR (Set-Reset) latches implemented here,
    // and on the Transfluid side. Either side may request control by setting the StationCommandRequest flag,
    // and waiting for the other side to release control by clearing the StationCommand flag.
    // The XCPInputManager actions the Transfluid requests by pressing a virtual XCIU 'take control' button
    // (see XCPInputManager::HandleCommandStationUpdated()) and getting the Vessel Controller to transfer control
    // to the XCIU, Standard control set (designated the TransfluidControlSet).
    // The transfer conditions/inhibits (Neutral and zero throttle) are handled by the
    // VesselController (see Transfer.h/.cpp)
    // Here, we request control when the VesselController has assigned control to a control set other
    // than the TransfluidControlSet, and wait for the Transfluid system to Relinquished control before seizing it.

    const auto* ptfStation = _transfluidModelManager.SystemModel()
                                                    .FindCommandStation( TransfluidTypes::NodeID::TransfluidStation );

    // Paranoid code :- if anything is wrong here (we can't find the TF station, or IsInCommand has a functionality
    // fault) we resolve to transfluidStationInCommand == true, which prevents us from seizing control when TF may
    // hold it.
    // NOTE that if we have deliberately Disabled this Station then it CANNOT be in-command and CANNOT request command.
    // Such is the way of these things...
    // So here we need to check explicitly for 'Disabled' and treat that as NOT In-Command (and NOT requesting command) so that we allow
    // AVX Control Sets to take command whilst the TF sources are disabled.
    bool transfluidStationInCommand = ( ptfStation == nullptr ) || ( ptfStation->SourcesAreEnabled() && ptfStation->IsInCommand().Value( true ) );
    bool transfluidStationRequestingControl = ( ptfStation == nullptr ) || ( ptfStation->SourcesAreEnabled() && ptfStation->IsRequestingCommand().Value( true ) );

    bool hjRequestingControl = !_transfluidControlSetInControl && !_hjInControl && !transfluidStationRequestingControl;
    if ( hjRequestingControl && !transfluidStationInCommand )
    {
        // We're requesting control, and Transfluid external system has relinquished (or never had) control, so seize it
        _hjInControl = true;
    }
    else if ( _transfluidControlSetInControl )
    {
        // Vessel Controller has placed the Transfluid ControlSet (XCIU, Standard) in control, so relinquish our
        // InControl state
        _hjInControl = false;
    }
    message.StationCommandRequest = hjRequestingControl;
    message.StationCommand = _hjInControl;

    // We never use this...
    message.Synchronised = false;

    // Update the Demands - we use the same values in this message and DrivetrainControl
    for ( auto& item : _drivetrainDemands )
    {
        auto* poutputController = ( item.pAVX3PropulsionLine == nullptr ) ? nullptr
                                                                          : item.pAVX3PropulsionLine->PropulsionOutputController();
        if ( poutputController != nullptr )
        {
            // Demand 'Neutral' for ANYTHING other than 'Drive' - we control Backflush all by our lonesome...
            item.Gear = poutputController->ShaftEngagementOutput().Equals( HJTypes::GearboxState::Drive ) ? GearState::Forward
                                                                                                                 : GearState::Neutral;
            item.Throttle = ToNumericTransfluidType<Percent>( poutputController->ThrottleOutput().Value( HJTypes::PercentageUnipolar::Error ) );
        }
        else
        {
            item.Gear = GearState::Neutral;
            item.Throttle = Percent::Minimum;
        }
    }

    // Only set "Warm" if gearbox demand's and feedback's are disengaged, for all PLines that aren't in backup/local
    // the Warm bit is global...
    // Doesn't matter if we're in-command or not as we'll be ignored if we aren't...
    bool inWarm = true;
    for ( auto& item : _drivetrainDemands )
                                        {
        if ( item.GearboxIsConfigured() )
        {
            // We're NOT in warm-up if (we're in Remote or Throttle-Shutdown) AND (either demand or feedback are not 'Neutral')
            if ( !item.PropulsionLineModeIsBackupOrLocal() && !item.GearboxIsNeutral() )
            {
                inWarm = false;
            }
        }
        else
        {
            // If there is no Propulsion-Line or Gearbox, don't stop the ALL check...
        }
    }
    message.StationWarm = inWarm;

    // If we're NOT in Warm mode, limit the Throttle for any Propulsion-Line that's in Neutral
    if ( !message.StationWarm )
    {
        for ( auto& item : _drivetrainDemands )
        {
            // Only need to do this for FITTED Propulsion-Lines...
            if ( (item.pAVX3PropulsionLine != nullptr) && (item.Gear == GearState::Neutral) )
            {
                item.Throttle = Percent::Minimum;
            }
        };
    }

    if ( hjRequestingControl )
    {
        // When requesting control, force Neutral and 0 Throttle. They should be these values anyway, for the
        // VesselController to grant the transfer, but we want to minimise the chances of the Transfluid
        // System denying our request.
        message.PortGear = GearState::Neutral;
        message.PortThrottle = Percent::FromConstant( 0 );
        message.StarboardGear = GearState::Neutral;
        message.StarboardThrottle = Percent::FromConstant( 0 );
    }
    else
    {
        message.PortGear = _drivetrainDemands[DrivetrainDemandSet::Location::Port].GearForTF( inWarm );
        message.PortThrottle = _drivetrainDemands[DrivetrainDemandSet::Location::Port].Throttle;
        message.StarboardGear = _drivetrainDemands[DrivetrainDemandSet::Location::Starboard].GearForTF( inWarm );
        message.StarboardThrottle = _drivetrainDemands[DrivetrainDemandSet::Location::Starboard].Throttle;
    }

    // Send on the 11-bit CANopen Transfluid Network...
    // BUT only if we have something listening - otherwise all we do is Loopback...
    if ( AllPropulsionLinesDisabled() || NetworkService::Send( &message, _transfluidNetworkID ) )
    {
        // ... and Loop it back to ourselves too...
        static_assert( NetworkService::LoopbackIsSupported( PGNDrivetrainControlRequestHJ, DrivetrainControlRequestHJ::MaxEncodedSize ),
                       "Loop-back not supported for DrivetrainControlRequestHJ!" );
        (void)NetworkService::Loopback( message );
    }
}

void TransfluidControlInterface::SendDrivetrainControl()
{
    // Early return if the required infrastructure is not up-and-running yet (OR configured OFF)
    if ( !OKToSend() || !SystemModelManager::Exists() )
    {
        return;
    }
    // Early return unless we are PRETTY CERTAIN the TF Station is NOT In-Command of the system
    if ( !_hjInControl )
    {
        return;
    }
    DrivetrainControl message;

    // If we're sending this then we are In-Command!
    message.StationCommand = true;
    message.StationActive = OperatingConditionManager::IsOperational();

    // Only set "Warm" if gearbox demands and feedbacks are disengaged, for all PLines that aren't in backup/local
    // the Warm bit is global...
    bool inWarm = true;
    // _drivetrainDemands were calculated when we sent the `DrivetrainControlRequestHJ` - which we ALWAYS send...
    for ( auto& item : _drivetrainDemands )
    {
        if ( item.GearboxIsConfigured() )
        {
            // We're NOT in warm-up if (we're in Remote or Throttle-Shutdown) AND (either demand or feedback are not 'Neutral')
            if ( !item.PropulsionLineModeIsBackupOrLocal() && !item.GearboxIsNeutral() )
            {
                inWarm = false;
            }
        }
        else
        {
            // If there is no Propulsion-Line or Gearbox, don't stop the ALL check...
        }
    }
    message.StationWarm = inWarm;

    // NOTE: Here we need to combine the individual Propulsion-Line Power Modes (from 'External Hybrid Output')
    // into ONE Power Mode to rule them all...
    // So we look for changes in each Output Power Mode and use that to trigger Button "Presses" (except for Boost - which is different)
    static auto demandedMode = TransfluidTypes::DriveMode::NoControl;
    static ExpiryTimer modePressTimer;

    // This is so we can detect changes in the Output from the Propulsion-Line Controller
    // Incoming Demand is in terms of (AVX) Vessel Power Mode
    // Output and Sensed Input are in terms of (TF) Drive Mode
    // Outgoing Feedback is in terms of (AVX) Propulsion-Line Power Mode
    // Default for TransfluidTypes::DriveMode = 'NoControl
    static ChangeDetector2<TransfluidTypes::DriveMode, uint8_t> outputPowerModes[MaximumTransfluidPropulsionLines];
    static ExpiryTimer timerInBackupOrLocal[MaximumTransfluidPropulsionLines];

    // Transfluid takes up to 500 ms to notice Button Presses - NOTE that Boost needs to be held down for as long as the Mode is required
    static constexpr uint32_t SimulatedButtonPressTime = 1000;

    if ( modePressTimer.IsExpired() )
    {
        modePressTimer.Stop();
        demandedMode = TransfluidTypes::DriveMode::NoControl;
    }
    bool changedMode = false;
    for ( auto& iteration : SystemModelManager::Instance().SystemModel().PropulsionLines() )
    {
        bool changed = false;
        auto i = iteration.Index();
        auto& propulsionLine = iteration.Item();

        auto requestedDriveMode = ToDriveMode( propulsionLine.PropulsionOutputController()->ExternalHybridModeOutput().Value( AVX3Types::VesselPowerMode::Invalid ) );

        outputPowerModes[i].DetectChange( changed,
                                          requestedDriveMode,
                                          propulsionLine.PropulsionOutputController()->ExternalHybridModeSequenceOutput().Value( 0 ) );

        // We ignore mode changes for Backup and Local propulsion lines (they are forced to Diesel by their wiring)
        // This allow the _other_ propulsion line to be controlled
        bool inBackupOrLocal = propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Backup ) ||
                               propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Local );
        if ( inBackupOrLocal )
        {
            timerInBackupOrLocal[i].Start( 2000 );
        }

        auto* ptransfluidModelItem = _transfluidModelManager.SystemModel().FindHybridPropulsionLine( propulsionLine.BoundLocation() );
        auto feedbackDriveMode = ( ptransfluidModelItem != nullptr ) ? ptransfluidModelItem->DriveMode().Value( DriveMode::NoControl )
                                                                     : DriveMode::NoControl;

        // We also ignore transitions after exiting backup or local, and if the PLine is already in the required mode
        if ( !timerInBackupOrLocal[i].IsRunning() &&
             changed &&
             ( requestedDriveMode != feedbackDriveMode ) &&
             ( requestedDriveMode != DriveMode::NoControl ) )
        {
            changedMode = true;
            demandedMode = requestedDriveMode;
        }

        if ( timerInBackupOrLocal[i].IsExpired() )
        {
            timerInBackupOrLocal[i].Stop();
        }
    }
    // NOTE that Boost needs to be held down for as long as the Mode is required - so we continually restart the Timer
    if ( changedMode || ( demandedMode == TransfluidTypes::DriveMode::BoostMode ) )
    {
        modePressTimer.Start( SimulatedButtonPressTime );
        Trace::WriteLineIf( _Trace && changedMode, "%s: Demanded Mode => %s", __FUNCTION__, ToString( demandedMode ) );
    }

    message.BoostMode = ( demandedMode == TransfluidTypes::DriveMode::BoostMode );
    message.GenerationMode = ( demandedMode == TransfluidTypes::DriveMode::GenerationMode );
    message.DieselMode = ( demandedMode == TransfluidTypes::DriveMode::DieselMode );
    message.ElectricMode = ( demandedMode == TransfluidTypes::DriveMode::ElectricMode );

    // We never use this...
    message.Synchronised = false;

    // These were calculated when we sent the `DrivetrainControlRequestHJ` - which we ALWAYS send...
    message.PortGear = _drivetrainDemands[DrivetrainDemandSet::Location::Port].GearForTF( inWarm );
    message.PortThrottle = _drivetrainDemands[DrivetrainDemandSet::Location::Port].Throttle;
    message.StarboardGear = _drivetrainDemands[DrivetrainDemandSet::Location::Starboard].GearForTF( inWarm );
    message.StarboardThrottle = _drivetrainDemands[DrivetrainDemandSet::Location::Starboard].Throttle;

    // Send on the 11-bit CANopen Transfluid Network...
    // BUT only if we have something listening - otherwise all we do is Loopback...
    if ( AllPropulsionLinesDisabled() || NetworkService::Send( &message, _transfluidNetworkID ) )
    {
        // ... and Loop it back to ourselves too...
        static_assert( NetworkService::LoopbackIsSupported( PGNDrivetrainControl, DrivetrainControl::MaxEncodedSize ),
                       "Loop-back not supported for DrivetrainControl!" );
        (void)NetworkService::Loopback( message );
    }
}

void TransfluidControlInterface::SendHeartbeat()
{
    // Early return if the Network is not up-and-running yet (OR configured OFF)
    if ( !OKToSend() || AllPropulsionLinesDisabled() )
    {
        return;
    }

    HeartbeatStatus status = HeartbeatStatus::Bootup;

    if ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped )
    {
        status = HeartbeatStatus::Stopped;
    }
    else if ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating )
    {
        status = HeartbeatStatus::Preoperational;
    }
    else if ( OperatingConditionManager::IsOperational() )
    {
        status = HeartbeatStatus::Operational;
    }
    else
    {
        // Either in Non-Functional or Init - leave as 'Bootup'
    }

    Heartbeat message( status );
    // Send on the 11-bit CANopen Transfluid Network...
    (void)NetworkService::Send( &message, _transfluidNetworkID );
}


void TransfluidControlInterface::SendExternalHybridFeedback()
{
    // Get WarmUp state (see TransfluidControlInterface::SendDrivetrainControlRequest())
    // If there is no station in command, or source is dysfunctional, we assume WarmMode
    auto* pinComandStation = _transfluidModelManager.SystemModel().FindCommandStationInCommand();
    const bool inWarmMode = ( pinComandStation == nullptr ) || pinComandStation->IsInThrottleWarmUp().NotEquals( false );

    // AVX-side Sending...
    for ( const auto& iteration : _transfluidModelManager.SystemModel().HybridPropulsionLines() )
    {
        const auto& propulsionLine = iteration.Item();

        // NOTE that if we are in Backup/Local (and this Source is "Disabled") - this will revert to the Fallback of 'NoControl'
        const auto driveMode = propulsionLine.DriveMode().Value( DriveMode::NoControl );
        const bool isDisabled = !propulsionLine.SourcesAreEnabled();

        // NOTE: Hard-coded to Twin-Jet ONLY (PortOuter + StarboardOuter)
        auto location = ( propulsionLine.Location() == HJTypes::PropulsionLineLocation::PortOuter ) ? DrivetrainDemandSet::Location::Port
                                                                                                    : DrivetrainDemandSet::Location::Starboard;

        // Throttle is reduced when Drive Mode is in "Transition" (electric -> diesel), or in Diesel.
        HJTypes::PercentageUnipolar throttleAttenuation = HJTypes::PercentageUnipolar::Maximum;
        if ( driveMode == DriveMode::TransitionMode ||
             driveMode == DriveMode::DieselMode )
        {
            auto attenuation = propulsionLine.ThrottleAttenuation().Value( TransfluidTypes::Percent::Maximum );
            throttleAttenuation = ScaleTo<HJTypes::PercentageUnipolar>( attenuation );
        }

        // If we're NOT in Warm mode, limit the Throttle for any Propulsion-Line
        // that's in Neutral on the Transfluid-side - which means Neutral or Backflush on the AVX-side
        HJTypes::PercentageUnipolar throttleLimit = HJTypes::PercentageUnipolar::Maximum;
        if ( !inWarmMode )
        {
            auto item = _drivetrainDemands[location];

            // Only need to do this for FITTED Propulsion-Lines that aren't in backup/local
            if ( item.GearboxIsConfigured() &&
                 item.GearboxIsNeutral() &&
                 !item.PropulsionLineModeIsBackupOrLocal() )
            {
                throttleLimit = HJTypes::PercentageUnipolar::Minimum;
            }
        }

        // There is no 'Error' value (or ANY special values) for TransfluidTypes::RPM - so we need to handle these explicitly...
        // For the 'Disabled' case we need something that is Valid, but indeterminate. For now at least, we're going with "Stopped"...
        const auto rpmOutput = isDisabled ? HJTypes::RPM::Stopped
                                    : ( propulsionLine.RPMOutput().IsDysfunctional() ? HJTypes::RPM::Error
                                                                                     : ToNumericNonTransfluidType<HJTypes::RPM>( propulsionLine.RPMOutput().Value( 0 ) ) );

        AVX3Protocol::ExternalHybridFeedback message( propulsionLine.Location(),
            // The AVX equivalent of "Drive Mode" is called "Power Mode" (not to be confused with the Power Mode of Electric Machines).
            // We perform the translation HERE...
            // NOTE: DriveMode::NoControl => PropulsionLinePowerMode::FailSafe.
            // When SourcesAreDisabled should send PropulsionLinePowerMode::Invalid.
                                                      isDisabled ? AVX3Types::PropulsionLinePowerMode::Invalid : ToPropulsionLinePowerMode( driveMode ),
                                                      isDisabled ? false : propulsionLine.DieselModeAvailable().Value( false ),
                                                      isDisabled ? false : propulsionLine.ElectricModeAvailable().Value( false ),
                                                      isDisabled ? false : propulsionLine.BoostModeAvailable().Value( false ),
                                                      isDisabled ? false : propulsionLine.GenerationModeAvailable().Value( false ),
                                                      rpmOutput,
                                                      throttleLimit,
                                                      throttleAttenuation );

        // The order of this array matches the order of the HybridPropulsionLines in the Transfluid System Model
        auto& sender = _avxExternalHybridFeedbackSenders[ iteration.Index() ];
        bool somethingChanged = false;
        sender.Availabilities.DetectChange( somethingChanged, message.DieselModeAvailable, message.ElectricModeAvailable,
                                                                message.BoostModeAvailable, message.GenerationModeAvailable );
        sender.PowerMode.DetectChange( somethingChanged, message.PowerMode );
        sender.PropulsionLineRPM.DetectChange( somethingChanged, message.PropulsionLineRPM );
        // Send on the AVX3 Networks...
        (void)sender.RateLimiter.SendAsRequired( &message, false, somethingChanged, AVXNetworkID() );
    }
}


bool TransfluidControlInterface::AllPropulsionLinesDisabled()
{
    for ( const auto& iteration : _transfluidModelManager.SystemModel().HybridPropulsionLines() )
    {
        if ( iteration.Item().SourcesAreEnabled() )
        {
            return false;
        }
    }
    return ( _transfluidModelManager.SystemModel().HybridPropulsionLines().Count() > 0 );
}

NetworkPortReference TransfluidControlInterface::AVXNetworkID()
{
    // Must be Operational and Internal networks must be established
    if ( OperatingConditionManager::IsOperational() )
    {
        return NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) +
               NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 );
    }
    return NoNetwork;
}