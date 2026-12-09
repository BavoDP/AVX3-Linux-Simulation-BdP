/// Manages the indicators on and around the Take Control button.
/// Its purpose is to show the system control state information relevant to the Unit in question (CIU, MBU, xJU, etc) to the operator.
/// Namely In-Control, Lock, and Button Availability.
///
/// Consists of three Indicators (usually dimmable).
///

#pragma once

// Includes
#include <stdint.h>

#include "Indicator.h"
#include "OperatingConditionSTM.h"
#include "AVX3SystemModel/Layout/RemoteController.h"


// Defines

// Types

namespace AVX3
{
class ControlLamp
{
public:
    using IndicatorsEnabledFunction = bool();

    /// Initialise the ControlLamp with pointers to the Indicators that it will use.
    /// If the 'eyebrowEnabled' function pointer is supplied, all Eyebrow Indicators will be set to Off when DISABLED (the function returns 'false').
    /// This EXCLUDES the Take Control Button Indicator, which can not be disabled in this way.
    ///
    static void Init( Indicator& ctrlIndicator,
                      Indicator& lockIndicator,
                      Indicator& btnIndicator,
                      IndicatorsEnabledFunction* peyebrowEnabled = nullptr );

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlTransferLockedUpdated, Function)
    ///
    static void HandleControlTransferLockedUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(TakeControlAvailableUpdated, Function)
    ///
    static void HandleTakeControlAvailableUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                         OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

    /// Set the local context. This is used to determine whether the local node is in control.
    /// In the case of CIUs, this may be populated with a pointer to an ExtendedControlSetContext,
    /// but the assumption is made that the Helm units are never Shared, and that only Helm units
    /// have a Control Lamp fitted.
    ///
    static void SetLocalContext( const HamJet::Models::SystemModels::AVX3::ControlSetContext* plocalContext );

private:
    // private constructor as this is a static class
    ControlLamp();

    static Indicator* _pctrl;
    static Indicator* _plock;
    static Indicator* _pbtn;
    static IndicatorsEnabledFunction* _peyebrowEnabled;

    static bool _ctrlState;
    static bool _lockState;
    static bool _btnState;

    /// Handle Active and Inactive Indicator states
    static void TickBinary();

    static const HamJet::Models::SystemModels::AVX3::ControlSetContext* _plocalContext;
};

}
