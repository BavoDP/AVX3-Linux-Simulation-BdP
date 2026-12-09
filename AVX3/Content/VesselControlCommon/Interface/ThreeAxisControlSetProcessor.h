/// A ThreeAxisControlSet Processor converts a set of Inputs from a ThreeAxisControlSet into a set of Demands for a Propulsion-Line,
/// applying the required dead-bands, filtering, Sway Compensation etc.
///


#pragma once

// Includes
#include "ControlSetProcessorData.h"
#include "HamRTime/Utilities/CheckedFixed.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "HJTypes/Types.h"
#include "ButtonReceiver.h"


// Defines

// Types
class TestThreeAxisControlSetProcessor;

namespace AVX3
{

class ThreeAxisControlSetProcessor
{
public:
    /// Starts update of Remote Propulsion Demand message for a given Propulsion-Line from a three-axis control set.
    /// Will return false and not update the message if bad arguments are given. Does not handle Ramping or Gearboxes at all,
    /// it only populates RequestingRemote. Will call UpdateThreeAxisDemandMessage or UpdateGatedSwayDemandMessage based on P-Line count.
    static bool UpdateDemandMessage( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                     const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                     const ControlSetProcessorData::ThreeAxisControlSet& controlSet,
                                     HamJet::Types::HJTypes::SignalBipolar netReverseMoment, bool isSingleJetSystem );

    /// @attribute Handler(ThreeAxisButtonInputsUpdated, Function)
    ///
    static void HandleThreeAxisButtonInputsUpdated( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Get the current Minimum Throttle.
    static HamJet::RTE::Utilities::CheckedFixed32 MinimumThrottle( bool isUtilized, HamJet::Types::HJTypes::PercentageShort additionalIdleLift );

    /// Get the current Minimum Throttle without adding the Idle Lift or applying the gain
    static HamJet::RTE::Utilities::CheckedFixed32 MinimumThrottleExcludingGainAndIdleLift();

    /// Get the current Maximum Throttle.
    static HamJet::RTE::Utilities::CheckedFixed32 MaximumThrottle();

private:
    /// Update a Remote Propulsion Demand message for a given Propulsion-Line from a three-axis control set.
    /// Will return false and not update the message if bad arguments are given. Does not handle Ramping or Gearboxes at all,
    /// it populates Steering, Reverse and Throttle.
    /// It requires the net reverse moment, which is the difference between starboard and port reverse feedback, scaled to SignalBipolar.
    /// A positive net reverse moment means that starboard has higher reverse feedback than port, which means it is more
    /// forward, which means that the moment is counter-clockwise (and requires clockwise (i.e. positive) SwayHeadingCompensation).
    /// This is used to determine the amount of extra steering to compensate.
    ///
    /// @return     whether the message was updated successfully.
    ///
    static bool UpdateThreeAxisDemandMessage( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                              HamJet::Types::HJTypes::InputTarget target,
                                              const ControlSetProcessorData::ThreeAxisControlSet& controlSet,
                                              HamJet::Types::HJTypes::SignalBipolar netReverseMoment );

    /// Update a Remote Propulsion Demand message for the Centre Propulsion line only, from a three-axis control set.
    /// Will return false and not update the message if bad arguments are given. Does not handle Ramping or Gearboxes at all,
    /// it populates Steering, Reverse and Throttle, and does not apply Sway or Sway Compensation.
    ///
    /// @return     whether the message was updated successfully.
    ///
    static bool UpdateGatedSwayDemandMessage( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                              HamJet::Types::HJTypes::InputTarget target,
                                              const ControlSetProcessorData::ThreeAxisControlSet& controlSet,
                                              HamJet::Types::HJTypes::SignalBipolar netReverseMoment );

    /// Computes the intersection between a line from the point (x, y) to the
    /// origin and a line that runs from (bx, 0) to (0, by), which is given by (ix, iy) Used to find the
    /// corresponding Reverse/Throttle boundary point.
    ///
    static void FindIntersection( const HamJet::RTE::Utilities::CheckedFixed32& x, const HamJet::RTE::Utilities::CheckedFixed32& y,
                                  const HamJet::RTE::Utilities::CheckedFixed32& bx, const HamJet::RTE::Utilities::CheckedFixed32& by,
                                  HamJet::RTE::Utilities::CheckedFixed32& ix, HamJet::RTE::Utilities::CheckedFixed32& iy );

    /// PENDING: Think of a better interface than DemandBipolar.
    /// Approximate the angle and magnitude of a vector with the given co-ordinates.
    /// Both x and y must be positive.
    /// Angle is given from the +ve x axis.
    /// The units for the angle are % of 90 degrees
    static void ConvertToPolarCoordinates( const HamJet::RTE::Utilities::CheckedFixed32& x, const HamJet::RTE::Utilities::CheckedFixed32& y,
                                           HamJet::RTE::Utilities::CheckedFixed32& angle, HamJet::RTE::Utilities::CheckedFixed32& magnitude );

    static void ProcessDemandMessageUpdate( HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                            HamJet::Types::HJTypes::InputTarget target,
                                            HamJet::Types::HJTypes::SignalBipolar netReverseMoment, bool swayIsRelevant );

    static void TransformStick( bool isAhead,
                                const HamJet::RTE::Utilities::CheckedFixed32& absSway,
                                const HamJet::RTE::Utilities::CheckedFixed32& absSurge,
                                HamJet::RTE::Utilities::CheckedFixed32& inputAngle,
                                HamJet::RTE::Utilities::CheckedFixed32& throttleMagnitude,
                                HamJet::RTE::Utilities::CheckedFixed32& reverseMagnitude );

    static void ComputeZAxis( bool isClockwise,
                              const HamJet::RTE::Utilities::CheckedFixed32& throttleMagnitude,
                              const HamJet::RTE::Utilities::CheckedFixed32& absYaw,
                              HamJet::RTE::Utilities::CheckedFixed32& zSteering,
                              HamJet::RTE::Utilities::CheckedFixed32& zThrottle );

    static HamJet::Types::HJTypes::PercentageBipolar ComputeReverse( bool isAhead,
                                                                     bool isToPort,
                                                                     const HamJet::RTE::Utilities::CheckedFixed32& inputAngle,
                                                                     const HamJet::RTE::Utilities::CheckedFixed32& reverseMagnitude,
                                                                     HamJet::Types::HJTypes::InputTarget target );

    static HamJet::Types::HJTypes::PercentageUnipolar ComputeThrottle( bool isAhead,
                                                                       const HamJet::RTE::Utilities::CheckedFixed32& inputAngle,
                                                                       const HamJet::RTE::Utilities::CheckedFixed32& throttleMagnitude,
                                                                       const HamJet::RTE::Utilities::CheckedFixed32& zThrottle,
                                                                       const HamJet::RTE::Utilities::CheckedFixed32& idleThrottle,
                                                                       const HamJet::RTE::Utilities::CheckedFixed32& fullThrottle,
                                                                       bool swayIsRelevant );

    static HamJet::Types::HJTypes::PercentageBipolar ComputeSteering( const HamJet::RTE::Utilities::CheckedFixed32& zSteering,
                                                                      HamJet::Types::HJTypes::SignalBipolar netReverseMoment,
                                                                      bool swayIsRelevant );


    static HamJet::Types::HJTypes::PercentageBipolar _swayInput;
    static HamJet::Types::HJTypes::PercentageBipolar _surgeInput;
    static HamJet::Types::HJTypes::PercentageBipolar _yawInput;

    static LockableButtonStateReceiver _gainDecrementButton;
    static LockableButtonStateReceiver _gainIncrementButton;

    /// True to turn debug messages on
    static const bool _Trace = false;

    /// Boundary between the reverse and throttle zones in the x (sway)
    /// direction expressed as a percentage of FSD. Higher number means
    /// more of the deflection is used for reverse control and less for
    /// throttle.
    static const int32_t _AsideBoundary = 33;
    /// Boundary between the reverse and throttle zones in the +ve y (surge)
    /// direction expressed as a percentage of FSD. Higher number means
    /// more of the deflection is used for reverse control and less for
    /// throttle.
    static const int32_t _AheadBoundary = 66;
    /// Boundary between the reverse and throttle zones in the -ve y (surge)
    /// direction expressed as a percentage of FSD. Higher number means
    /// more of the deflection is used for reverse control and less for
    /// throttle.
    static const int32_t _AsternBoundary = 66;
    /// Maximum lock helm expressed in 1/100 of a degree.
    /// = 26.0 deg
    static const int32_t _MaxHelmCompensation = 2600;
    /// Maximum stroke feedback with buckets at 50% opposition.
    /// = (0.61 + 1.0) * [Signal Span] / 2
    static const int32_t _JetFeedbackMaxSpan = 805;
    static_assert( _JetFeedbackMaxSpan > 0, "Must be greater than zero!" );
    /// The reverse demand for the reverse ducts when moving fully
    /// astern expressed as a percentage of FSD.
    static const int32_t _FullReverseDemand = -100;
    /// Portion of the Z axis which is used for helm when the MouseBoat is
    /// centred. Range: 0.10 to 1.0
    static const int32_t _ZHelmCentredBoundary = 50;
    /// Portion of the Z axis which is used for helm when the MouseBoat is
    /// fully in one direction. Range: 0.10 to 1.0
    static const int32_t _ZHelmOverBoundary = 110;

    // Required so that unit tests can change Parameters
    friend class ::TestThreeAxisControlSetProcessor;

};

}
