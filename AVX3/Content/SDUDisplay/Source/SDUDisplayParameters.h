/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"
#include "AVX3Types/Types.h"

// Defines

// Types
namespace AVX3
{
    class SDUDisplayParameters
    {
    public:
        static void Init();

        static HamJet::Types::HJTypes::LanguageCode Language();

        static HamJet::Types::HJTypes::FourDigitPIN SupportPin();

        /// Local Configuration
        static bool ReverseIsInverted();
        static bool VesselDisplayOrientationIsInverted();

        /// Parameters
        static bool ReverseAndThrottleAreSwapped();
        static bool AdjustmentsMenuIsEnabled();

        /// Vessel Configuration
        static bool IsLockable();
        static HamJet::Types::HJTypes::VesselPropulsionType PropulsionType();
        static bool HybridBoostModeIsFitted();
        static bool HybridGenerationModeIsFitted();
        static bool HybridAutomaticModeIsFitted();
        static bool ElectricalSystemFaultClearingIsFitted();
        static bool ElectricalSystemSwitchboardStartIsFitted();
        static bool ElectricalSystemGensetStartIsFitted();
        static bool ElectricalSystemStopIsFitted();
        static bool GensetWarmUpIsFitted();

        static bool SDUBackupIsFitted();
        static bool ShowRPMFeedback();
        static bool FFSIsFittedToAnyPropulsionLine();

        /// Will return the Ratio for the Propulsion Line with the given Location, with the Default of NotFitted for locations that
        /// aren't bound, or in the case of an invalid node record.
        /// Invalid Locations will return Error.
        ///
        static HamJet::Types::HJTypes::RatioHigh GearboxDriveRatio( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::HJTypes::RatioHigh GearboxDriveHighRatio( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::HJTypes::RatioHigh GearboxBackflushRatio( HamJet::Types::HJTypes::PropulsionLineLocation location );

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<HamJet::Types::HJTypes::LanguageCode> _language;
        static DataItem<HamJet::Types::HJTypes::FourDigitPIN> _supportPIN;
        static DataItem<bool> _reverseFeedbackIsInverted;
        static DataItem<bool> _reverseAndThrottleAreSwapped;
        static DataItem<bool> _vesselDisplayOrientationIsInverted;
        static DataItem<bool> _adjustmentsMenuIsEnabled;
        static DataItem<bool> _isLockable;
        static DataItem<HamJet::Types::HJTypes::VesselPropulsionType> _propulsionType;
        static DataItem<bool> _hybridBoostModeIsFitted;
        static DataItem<bool> _hybridGenerationModeIsFitted;
        static DataItem<bool> _hybridAutomaticModeIsFitted;
        static DataItem<bool> _electricalSystemFaultClearingIsFitted;
        static DataItem<bool> _electricalSystemSwitchboardStartIsFitted;
        static DataItem<bool> _electricalSystemGensetStartIsFitted;
        static DataItem<bool> _electricalSystemStopIsFitted;
        static DataItem<bool> _gensetWarmUpIsFitted;
        static DataItem<bool> _sduBackupIsFitted;
        static DataItem<bool> _showRPMFeedback;
        static DataItem<bool> _ffsIsFittedToAnyPropulsionLine;

        static inline PropulsionLineSpecificDataItem<HamJet::Types::HJTypes::RatioHigh> _gearboxDriveRatio{ HamJet::Types::HJTypes::RatioHigh::NotFitted };
        static inline PropulsionLineSpecificDataItem<HamJet::Types::HJTypes::RatioHigh> _gearboxDriveHighRatio{ HamJet::Types::HJTypes::RatioHigh::NotFitted };
        static inline PropulsionLineSpecificDataItem<HamJet::Types::HJTypes::RatioHigh> _gearboxBackflushRatio{ HamJet::Types::HJTypes::RatioHigh::NotFitted };
    };

}
