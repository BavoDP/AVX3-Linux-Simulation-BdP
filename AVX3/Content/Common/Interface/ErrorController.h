/// Generic Error Controller
///
/// Requires an implementation of IErrorControllerData to be defined elsewhere to make this a specific Error Controller.
///

#pragma once

// Includes
#include "ErrorSubCode.h"
#include "SystemModelManager.h"
#include "OperatingConditionManager.h"
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/StaticMap.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Collections/Flags.h"
#include "HamRTime/ErrorNo.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"


// Defines & Macros

// Types

namespace AVX3
{
    class IErrorControllerData;

    class ErrorController
    {
    public:
        static constexpr uint32_t ErrorControllerDataCapacity = 2;
        using DataVector = HamJet::RTE::Collections::ReferenceVector<IErrorControllerData, ErrorControllerDataCapacity>;

        static void Init( DataVector data );

        static constexpr uint32_t ErrorControllerPollIntervalInMs = 100;
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Poll();

        /// @attribute Handler(SystemNetwork0Established, Function)
        ///
        static void HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(SystemNetwork1Established, Function)
        ///
        static void HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(SystemNetworkEstablished, Function)
        ///
        static void HandleSystemNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Handle HandleOperatingConditionSTMStateChanged
        ///
        /// @param psignallingSTM  Pointer to the STM calling the trigger
        /// @param previous        The previous state of the STM
        /// @param current         The current state of the STM
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

        static ErrorNo Status;

    private:
        ErrorController() = delete;

        static void RestartErrorGraceTimer();

        static void ResetAllPrevailingErrors();

        static bool StartUpGraceTimeHasExpired()
        {
            return _graceTimer.IsExpired();
        }

        static void SendPrevailingErrors( IErrorControllerData& data,
                                          HamJet::RTE::Timing::ExpiryTimer& resendExpiryTimer,
                                          bool changed = false );

        static constexpr uint32_t _ResendTimeout = 1000;
        static HamJet::RTE::Timing::ExpiryTimer _resendExpiryTimers[ErrorControllerDataCapacity];

        static DataVector _errorControllerData;

        static constexpr uint32_t _StartupGraceTime = 4000;
        static HamJet::RTE::Timing::ExpiryTimer _graceTimer;
        static HamJet::Comms::Network::NetworkPortReference _networkReference;
    };

}
// namespace AVX3
