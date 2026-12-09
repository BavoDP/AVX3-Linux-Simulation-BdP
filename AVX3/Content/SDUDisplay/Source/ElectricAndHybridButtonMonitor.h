/// Electric And Hybrid Button Monitor
/// Monitors and sends state of buttons related to Electric and Hybrid
/// Note that for SDU Display, all of these are "virtual" buttons triggered by selecting menu items
///

#pragma once

#include "RateLimitedSender.h"
#include "VirtualButton.h"
#include "DisplayButtonManager.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "AVX3SystemModel/Layout/DisplayController.h"
#include "HamRTime/Collections/EnumMap.h"
#include "HybridSettingsModel.h"
#include "AVX3SystemModel/SystemConstraints.h"


namespace AVX3
{
class ElectricAndHybridButtonMonitor
{
public:

    enum class VesselFunction
    {
        VesselPowerModeAutomatic,
        VesselPowerModeElectric,
        VesselPowerModeDiesel,
        VesselPowerModeGeneration,
        VesselPowerModeBoost,
        VesselPowerModeGensetNominal,
        VesselPowerModeGensetMaximum,

        ShoreChargingStart,
        ShoreChargingStop,

        // None is not included in the Count (in a map indexed by Function, there will be no "None" item)
        None,
        Count = None,
    };

    enum class ElectricalSystemFunction
    {
        ClearElectricalSystemFaults,
        ElectricalSystemSwitchboardStart,
        ElectricalSystemGensetStart,
        ElectricalSystemStop,
        BeginGensetWarmUp,
        CancelGensetWarmUp,

        // None is not included in the Count (in a map indexed by Function, there will be no "None" item)
        None,
        Count = None,

    };

    /// Handle the System Model being updated by an attempt to load a NodeRecord
    /// @attribute Handler(SystemModelUpdated, Function)
    static void HandleSystemModelUpdated();

    /// Configure the set of the virtual PowerMode buttons according to the fitted Power Modes.
    ///
    static void ConfigureVesselPowerModeButtons( HamJet::RTE::Collections::Span< const SettingsModel::VesselPowerModeSetting*> fittedPowerModes );

    /// Configure whether the Shore Charging buttons are fitted or not
    ///
    static void ConfigureShoreChargingButtons( bool shoreChargingIsFitted );

    /// Sets the state of the virtual Electrical System buttons according to the target scope.
    ///
    static void PressClearElectricalSystemFaultsButton( HamJet::Types::HJTypes::ElectricalSystemScope scope );

    static void HandleShoreChargingStartPressed();
    static void HandleShoreChargingStopPressed();

    /// Sets the state of the virtual PowerMode buttons according to the target PowerModeSetting.
    ///
    static void PressVesselPowerModeButton( SettingsModel::VesselPowerModeSetting powerMode );

    /// Sets the state of the virtual Electrical System buttons according to the target selection and scope.
    ///
    static void PressElectricalSystemButton( SettingsModel::ElectricalSystemOperationSelection selection,
                                             HamJet::Types::HJTypes::ElectricalSystemScope scope );

    /// Tick all the buttons and send if needed
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();


private:

    /// Private constructor as this is a static class
    ///
    ElectricAndHybridButtonMonitor() = delete;

    /// Both HandleSystemModelUpdated and ConfigureVesselPowerModeButtons can both result in requiring a change to
    /// the cached _anyButtonIsFitted. However the latter is called in turn from another class' HandleSystemModelUpdated,
    /// so we can't just set the variable based on local reasoning in each function, as that introduces a dependency on code-gen
    /// FunctionTrigger ordering. Instead, refresh the cache based on the actual state of _buttons each time.
    ///
    static void RefreshAnyButtonIsFitted();

    using VesselButtons = HamJet::RTE::Collections::EnumMap<VesselFunction, DiscreteVirtualButton, VesselFunction::Count>;
    using ElectricalSystemButtons = HamJet::RTE::Collections::EnumMap<ElectricalSystemFunction, DiscreteVirtualButton, ElectricalSystemFunction::Count>;

    static inline VesselButtons _vesselButtons;
    static constexpr uint32_t _ElectricalSystemCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems;
    static inline ElectricalSystemButtons _electricalSystemButtons[_ElectricalSystemCount];

    static inline RateLimitedSender _sender;

    static inline bool _anyButtonIsFitted = false;
};
}
