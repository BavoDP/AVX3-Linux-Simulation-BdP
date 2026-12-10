/// Remote Source Tracker
///
/// Static class to report Source Functionality to the RemoteNotificationController.
///
#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Collections/BitArray.h"
#include "AVX3SystemModel/Layout/Checks/RemoteControlSetCheck.h"
#include "AVX3SystemModel/Layout/Checks/OperatorHMICheck.h"
#include "AVX3SystemModel/Layout/Checks/FireFightingControlSetCheck.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/EnergyStorageSystem.h"


namespace AVX3
{

class RemoteSourceTracker
{
public:
    /// Handlers:

    /// @attribute Handler(AdvancedControlInputUpdated, Function)
    ///
    static void HandleAdvancedControlsInputUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Check the Surge Input Functionality
    /// @see CheckFunctionality
    ///
    static bool CheckRemoteAdvancedControlSurgeInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex );

    /// Check the Sway Input Functionality
    /// @see CheckFunctionality
    ///
    static bool CheckRemoteAdvancedControlSwayInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex );

    /// Check the Yaw Input Functionality
    /// @see CheckFunctionality
    ///
    static bool CheckRemoteAdvancedControlYawInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex );

    /// Source IsDysfunctional Checks:

    /// Get a Check on the Take Control Input Functionality
    /// Should be called with controlSetIndex=0 and controlSetType=Standard on the first instance.
    /// Successive calls will iterate through all Remote Control Sets (of all Types).
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck RemoteTakeControlInputIsDysfunctional( uint32_t& controlSetIndex,
                                                                                                            HamJet::Types::HJTypes::ControlSetType& controlSetType );

    /// Get a Check on the Steering Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Standard Control Sets.
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck RemoteSteeringInputIsDysfunctional( uint32_t& controlSetIndex );

    /// Get a Check on the Reverse Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Standard Control Sets.
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck RemoteReverseInputIsDysfunctional( uint32_t& controlSetIndex );

    /// Get a Check on the Throttle Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Standard Control Sets.
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck RemoteThrottleInputIsDysfunctional( uint32_t& controlSetIndex );

    /// Get a Check on the Combined Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Standard Control Sets.
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck RemoteCombinedInputIsDysfunctional( uint32_t& controlSetIndex );

    /// Get a Check on the Virtual Anchor Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Three Axis Control Sets.
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck RemoteVirtualAnchorInputIsDysfunctional( uint32_t& controlSetIndex );

    /// Get a Check on the Station Keeping Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Three Axis Control Sets.
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck RemoteStationKeepingInputIsDysfunctional( uint32_t& controlSetIndex );

    /// Get a Check on the MouseBoat Handle Buttons Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Three Axis Control Sets.
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSetCheck MouseboatHandleButtonsInputIsDysfunctional( uint32_t& controlSetIndex );

    /// Get a Check on the Operator HMI Gearbox Buttons Input Functionality
    /// Should be called with operatorHMIIndex=0 on the first instance.
    /// Successive calls will iterate through all OperatorHMIs, but only checks those that are Primary or External.
    ///
    static HamJet::Models::SystemModels::AVX3::OperatorHMICheck RemoteGearboxButtonsInputIsDysfunctional( uint32_t& operatorHMIIndex );

    /// Get a Check on the FFCU OnOff Button Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Fire Fighting Control sets
    ///
    static HamJet::Models::SystemModels::AVX3::FireFightingControlSetCheck RemoteJETfighterOnOffInputIsDysfunctional( uint32_t controlStationIndex, uint32_t& fificontrolSetIndex );

    /// Get a Check on the FFCU Throttle Idle Button Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Fire Fighting Control sets
    ///
    static HamJet::Models::SystemModels::AVX3::FireFightingControlSetCheck RemoteJETfighterThrottleIdleInputIsDysfunctional( uint32_t controlStationIndex, uint32_t& fificontrolSetIndex );

    /// Get a Check on the FFCU Throttle Control Input Functionality
    /// Should be called with controlSetIndex=0 on the first instance.
    /// Successive calls will iterate through all Fire Fighting Control sets
    ///
    static HamJet::Models::SystemModels::AVX3::FireFightingControlSetCheck RemoteJETfighterThrottleInputIsDysfunctional( uint32_t controlStationIndex, uint32_t& fificontrolSetIndex );

    /// Get a Check on the Operator HMI Electric and Hybrid Buttons Input Functionality
    /// Should be called with operatorHMIIndex=0 on the first instance.
    /// Successive calls will iterate through all OperatorHMIs, but only checks those that are External or External Associated.
    ///
    static HamJet::Models::SystemModels::AVX3::OperatorHMICheck ExternalElectricAndHybridInputIsDysfunctional( uint32_t& operatorHMIIndex );

private:
    // Private constructor as static class
    RemoteSourceTracker() = delete;

    /// A special check for Buttons: We count Dysfunctional Buttons as well as Functional but Unknown buttons as Dysfunctional
    ///
    static bool ButtonIsDysfunctional( const HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::ButtonState>& source );

    /// Check a bit array for Functionality.
    /// The functionalityLost flag will be set corresponding to the state of the bit array for the given index.
    ///
    /// @return: whether there is more to check
    ///
    static bool CheckFunctionality( bool& isDysfunctional, uint32_t& index, HamJet::RTE::Collections::BitArray8& bitArray );

    // Advanced Control Input Functionality bit-sets:
    static HamJet::RTE::Collections::BitArray8 _advancedControlSurgeIsDysfunctional;
    static HamJet::RTE::Collections::BitArray8 _advancedControlSwayIsDysfunctional;
    static HamJet::RTE::Collections::BitArray8 _advancedControlYawIsDysfunctional;
};

}
// namespace AVX3
