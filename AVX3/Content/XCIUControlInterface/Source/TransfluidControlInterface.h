/// Manages the Transfluid and AVX3 message interface between the local AVX3 System and the Transfluid Lever-controlled Hybrid System on
/// an 11-bit CANopen External Network.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "RateLimitedSender.h"
#include "TransfluidSystemModelManager.h"


// Types

namespace AVX3
{

/// Manages the Transfluid and AVX3 message interface between the local AVX3 System and the Transfluid Lever-controlled Hybrid System on
/// an 11-bit CANopen External Network.
///
class TransfluidControlInterface
{
public:
    // Threshold for determining gear from the throttle (<= gives Neutral, > gives forward)
    // This currently only applies in WARM mode (in other modes we use the gearbox demands from AVX)
    static constexpr auto ForwardGearThrottleThreshold = HamJet::Types::TransfluidTypes::Percent::FromConstant( 1 );

    /// Handle the Transfluid System Model being updated by an attempt to load a Node Record.
    /// @attribute Handler(TransfluidSystemModelUpdated, Function)
    static void HandleTransfluidSystemModelUpdated();

    /// Handle the AVX3 System Model being updated by an attempt to load a Node Record.
    /// @attribute Handler(SystemModelUpdated, Function)
    static void HandleAVX3SystemModelUpdated();

    /// Get notified when the External Network has been set-up by the Network Stack. Called AFTER the initial load of the Node Record.
    /// The Transfluid protocol is currently hard-coded to be on ExternalNetwork1 in XCIUControlInterfaceNetworkStack.xml
    /// @attribute Handler(ExternalNetwork1Established, Function)
    static void HandleExternalNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    static bool OKToSend();

    // ===== System Model 'Updated' Handler Functions =====

    // AVX-side System Model

    ///  @attribute Handler(InControlSetUpdated, Function)
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );


    // Transfluid-side System Model

    /// @attribute Handler(CommandStationUpdated, Function)
    static void HandleCommandStationUpdated( HamJet::Models::System::Transfluid::CommandStation& updatee,
                                             const HamJet::Models::System::SourceEvents& eventFlags );


    // ===== "Tick"-triggered 'Send' Functions =====
    // These are all separated to get at least some staggering of all the 'Sends'

    // Transfluid-side Sends

    /// @attribute Handler(CommandTick, 150)
    static void SendDrivetrainControlRequest();

    /// @attribute Handler(CommandTick, 150)
    static void SendDrivetrainControl();

    /// @attribute Handler(CommandTick, 500)
    static void SendHeartbeat();


    // AVX-side Sends

    /// @attribute Handler(CommandTick, 100)
    static void SendExternalHybridFeedback();


    // ===== Configuration & State Reporting =====


private:
    // Private constructor as this is a static class
    TransfluidControlInterface() = delete;
    ~TransfluidControlInterface() = default;

    /// True to enable extended Debug/Trace message output.
    static constexpr bool _Trace = false;

    static bool AllPropulsionLinesDisabled();

    static HamJet::Comms::Network::NetworkPortReference AVXNetworkID();

    static HamJet::Comms::Network::NetworkPortReference _transfluidNetworkID;

    // Represents the Vessel Controllers (VCU) view of the control ownership. This is derived from the
    // RemoteController's InControlSetContext and is true when the AVX In-Control ControlSet is the XCIU Standard one
    static bool _transfluidControlSetInControl;

    // Represents the negotiated (with the Transfluid system) control ownership.
    // This controls the sending of the DrivetrainControl PG (and we must ensure that either TF _or_ HJ send this
    // message, never both). So, the _only_ time this may be set to true is when we have successfully negotiated
    // with TF to release control. In the event that messages are missing, we can not assume control.
    // PENDING:-TF: We may need to revisit this with the TF system being de-powered during backup
    static bool _hjInControl;

    static TransfluidSystemModelManager _transfluidModelManager;

    // Shorten some lines...
    static constexpr uint_fast8_t MaximumTransfluidPropulsionLines = HamJet::Models::System::Transfluid::SystemConstraints::MaximumHybridPropulsionLines;

    // We hold local copies of these as we send the same value in both `DrivetrainControlRequestHJ` and `DrivetrainControl`
    struct DrivetrainDemandSet
    {
        enum Location
        {
            Port = 0,
            Starboard,
        };

        HamJet::Models::SystemModels::AVX3::PropulsionLine* pAVX3PropulsionLine;
        HamJet::Types::TransfluidTypes::GearState Gear;
        HamJet::Types::TransfluidTypes::Percent Throttle;

        // Returns the Gear conditioned by the Warm-up state
        // i.e. When in Warm-up mode, the gear sent to the TF system is 'Neutral' for an Idle throttle
        //      and 'Forward' for a non Idle throttle
        // See http://hamctl/trac/ticket/8703
        HamJet::Types::TransfluidTypes::GearState GearForTF( bool inWarm )
        {
            return inWarm ? ( ( Throttle > ForwardGearThrottleThreshold )
                                     ? HamJet::Types::TransfluidTypes::GearState::Forward
                                     : HamJet::Types::TransfluidTypes::GearState::Neutral )
                          : Gear;
        }

        DrivetrainDemandSet() :
            pAVX3PropulsionLine( nullptr ),
            Gear( HamJet::Types::TransfluidTypes::GearState::Neutral ),
            Throttle( HamJet::Types::TransfluidTypes::Percent::Minimum )
        { }

        bool PropulsionLineModeIsBackupOrLocal()
        {
            return ( pAVX3PropulsionLine != nullptr ) &&
                   ( pAVX3PropulsionLine->Mode().Equals( HamJet::Types::AVX3Types::PropulsionLineMode::Backup ) ||
                     pAVX3PropulsionLine->Mode().Equals( HamJet::Types::AVX3Types::PropulsionLineMode::Local ) );
        }

        bool GearboxIsConfigured()
        {
            return ( pAVX3PropulsionLine != nullptr ) &&
                   ( pAVX3PropulsionLine->Gearbox() != nullptr );
        }

        // Returns true when the gearbox is in a neutral state - this is not the same as 'InNeutral' due to the
        // way Backflush is wired in a TF vessel, hence the IS Neutral naming:
        //     Backflush is unknown to the TF system - When AVX is in backflush the TF system will see 'Neutral' and AVX
        //     will be demanding Neutral from TF.
        // This method also considers both demands and feedback, so that we are safe around gear changes.
        bool GearboxIsNeutral()
        {
            if ( !GearboxIsConfigured() )
            {
                return false;
            }

            auto* pgearbox = pAVX3PropulsionLine->Gearbox();

            // Gear, here, is the TF demand, so we only equate with Neutral,
            bool demandIsNeutral = ( Gear == HamJet::Types::TransfluidTypes::GearState::Neutral );

            // whilst ControlGearboxFeedback() is the AVX Feedback, and we need to equate with Neutral and Backflush
            bool feedbackIsNeutral = pgearbox->ControlGearboxFeedback().Equals( HamJet::Types::HJTypes::GearboxState::Neutral ) ||
                                     pgearbox->ControlGearboxFeedback().Equals( HamJet::Types::HJTypes::GearboxState::Backflush );

            return demandIsNeutral && feedbackIsNeutral;
        }
    };
    // NOTE: Hard-coded to Twin-Jet ONLY (PortOuter + StarboardOuter)
    // Yes, I could just use a PropulsionLineSpecific<>, but as Transfluid is SO absolutely set for Twin-Jet only, this saves memory and
    // a little execution time when iterating. If Transfluid ever does go to more than Twin-Jet, this should indeed be replaced with
    // PropulsionLineSpecific<>.
    // The order of this array matches the private 'Location' enum.
    static DrivetrainDemandSet _drivetrainDemands[MaximumTransfluidPropulsionLines];

    struct AVXExternalHybridFeedbackSender
    {
        static constexpr auto PropulsionLineRPMChangeTolerance = HamJet::Types::HJTypes::RPM::FromConstant( 10 );

        AVXExternalHybridFeedbackSender() :
            // Availabilities = Default value for bool (= false)
            // PowerMode = Default value (= Invalid)
            PropulsionLineRPM( HamJet::Types::HJTypes::RPM::Values::Error, PropulsionLineRPMChangeTolerance, HamJet::Types::IsInRange )
        { }

        void Reset();

        HamJet::RTE::Utilities::ChangeDetector4<bool, bool, bool, bool> Availabilities;
        HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::AVX3Types::PropulsionLinePowerMode> PowerMode;
        HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::RPM> PropulsionLineRPM;
        RateLimitedSender RateLimiter;
    };
    // These are in a simple array rather than any fancy container as the ChangeDetectorWithTolerance<> is not copy-assignable ('cos it
    // has a `const` member). I don't see the point in incurring all the overhead of a Heap and Reference Vector just 'cos of that.
    // NOTE that these are NOT in 'Location' Order, the order of this array matches the order of the HybridPropulsionLines in the
    // Transfluid System Model.
    static AVXExternalHybridFeedbackSender _avxExternalHybridFeedbackSenders[MaximumTransfluidPropulsionLines];

};

}
// namespace AVX3
