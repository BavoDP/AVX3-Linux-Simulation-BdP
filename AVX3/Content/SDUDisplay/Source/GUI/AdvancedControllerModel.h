/// Class that helps the GUI to model the Advanced Controller
/// Gets the data we want for the ViewModel out of the System Model.
///

#pragma once

// Includes
#include "AVX3SystemModel/SystemModel.h"
#include "HJTypes/Types.h"
// Defines

// Types

namespace AVX3 {

class AdvancedControllerModel
{
public:
    static HamJet::Types::HJTypes::PositionFixStatus FixStatus( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    static HamJet::Types::HJTypes::DistanceLowBipolar SurgeError( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    static HamJet::Types::HJTypes::DistanceLowBipolar SwayError( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    static HamJet::Types::HJTypes::AngleDegreesBipolarShortish YawError( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    static HamJet::Types::HJTypes::AngleDegreesBipolarShortish YawDelta( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    static HamJet::Types::HJTypes::AngleDegreesShortish Heading( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    static HamJet::Types::HJTypes::VelocityBipolar Velocity( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    static HamJet::Types::HJTypes::PercentageShort DetermineGain( HamJet::Types::HJTypes::PercentageShort fallback );

    /// @attribute Handler(InControlSetUpdated, Function)
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    /// Returns a pointer to the Advanced Controller
    ///
    static HamJet::Models::SystemModels::AVX3::AdvancedController* GetAdvancedController(
                                                                                    HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    // PENDING:(WLF:) This pattern is used A LOT - I mean a helluva LOT. I reckon it should be wrapped into the System Model.
    // In fact, I think we can get away with making the RemoteController::RemoteControlSetInControl()/ControlStationInControl() functions 'static'
    // (with 'static' values for `_pcontrolStationInControl` and `_pcontrolSetInControl`) as these are only ever updated by the Latched Leader!
    static HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* _pthreeAxisInControlSet;
};
}
