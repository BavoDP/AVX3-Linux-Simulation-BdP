/// Jet Model
///
/// The JetModel class calculates the Steering, Reverse and Throttle required to generate a specified thrust for a single Jet.
/// A secondary function of the JetModel class is to calculate the resulting thrusts given Steering, Reverse and Throttle values.
///
/// Steering, Reverse and Throttle are represented as either real-world values (radians, mm of reverse bucket cylinder or jet shaft speed in RPM)
/// or as UnityScalar values (+/-1 for Steering and Reverse and 0..1 for Throttle).
///
/// Thrusts are typically represented as X and Y components (signed values in Newtons) or, in polar form with a magnitude (in Newtons)
/// and an azimuth (radians clockwise from X axis).
///
/// This file also contains the definition for the JetParameters struct, which is used to characterise the 'as designed' parameters of each
/// Hamilton Model.
///
/// Useful documentation:
///     for the DeadAhead thrust calculations:
///             Predica / Savitsky / http://hamctl/trac/wiki/CwfhJetThrustModel
///
///     for the calculation of splitter locations, duct geometery, steering efficiency and
///     resulting flow components
///             "Model of Jet Thrust for Manoeuvring", Nov 2002, Dick Borrett
///             \\hamtech\tech_common\Controls\DPI Project\Analysis\Model of Jet Thrust for Manoeuvring.doc
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"
#include "HJDataUtilities/Lookup.h"
#include "JetThrustEnvelope.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Utilities/Point2D.h"

namespace HamJet::Models::Control
{

// Defines & Macros

// Constants
    // Note that this has been kept at 15 to support either modelling (or modelling for) legacy systems, where linearisation is handled
    // inside the Jet Model, or new-style systems where linearisation is handled inside the Jet Controller,
    // where the Lookup Tables are only of size 3.
    constexpr uint32_t LookupTableCapacity = 15;

// Types

    // Structure that holds a set of State Variables for one jet
    struct JetVariables
    {
        // NozzleAngle in radians - positive for port side steering (anti-clockwise wheel)
        float NozzleAngle;

        // The reverse bucket cylinder stroke in millimeters
        float BucketCylinderStroke;

        // The jet shaft speed in RPM
        float ShaftSpeed;

        HamJet::Types::HJTypes::AngleDegreesBipolar NozzleAngleInDegrees() const;

        HamJet::Types::HJTypes::LengthLow ReverseExtensionInMeters() const;
    };

    // Structure that holds a set of Steering, Reverse, and Throttle Variables for one jet.
    // These are scaled to provide dimensionless +/-100% (except for ShaftSpeed)
    struct JetSurfaceVariables
    {
        // Steering ranges +/-100% (-100% for full port, 0 dead ahead, +100% for full starboard)
        HamJet::Types::HJTypes::PercentageBipolar Steering;

        // Reverse ranges +/- 100% (-100% for full reverse, 0 for the Bucket zero-speed setting, and +100% for full ahead)
        HamJet::Types::HJTypes::PercentageBipolar Reverse;

        // The jet shaft speed in RPM
        HamJet::Types::HJTypes::RPM ShaftSpeed;
    };

    // Thrust in Newtons
    // Simultaneously handles Cartesian and Polar formats,
    // keeping both formats consistent and only performing the conversion as required.
    struct JetThrustInNewtons
    {
    public:
        JetThrustInNewtons()
        {
            ResetCartesian();
            ResetPolar();
        }

        // Cartesian
        // X is the surge (ahead/astern) component of the force in Newtons
        // Y is the sway (athwartship) component of the force in Newtons
        struct Cartesian
        {
            float x;
            float y;
        };

        JetThrustInNewtons( Cartesian thrust )
        {
            X( thrust.x );
            Y( thrust.y );
        }

        float X() { return HamJet::RTE::Math::IsFinite( _cartesian.x ) ? _cartesian.x
                                                                       : ConvertToCartesian() ? _cartesian.x
                                                                                              : NAN; }
        void X( float x ) { _cartesian.x = x; ResetPolar(); }

        float Y() { return HamJet::RTE::Math::IsFinite( _cartesian.y ) ? _cartesian.y
                                                                       : ConvertToCartesian() ? _cartesian.y
                                                                                              : NAN; }
        void Y( float y ) { _cartesian.y = y; ResetPolar(); }
        
        // Polar
        // Azimuth is the direction of the thrust from -PI to +PI with 0 being dead ahead and positive to starboard
        // Magnitude is the force in Newtons
        struct Polar
        {
            float azimuth;
            float magnitude;
        };

        JetThrustInNewtons( Polar thrust )
        {
            Azimuth( thrust.azimuth );
            Magnitude( thrust.magnitude );
        }

        float Azimuth() { return HamJet::RTE::Math::IsFinite( _polar.azimuth ) ? _polar.azimuth
                                                                               : ConvertToPolar() ? _polar.azimuth
                                                                                                  : NAN; }
        void Azimuth( float azimuth ) { _polar.azimuth = azimuth; ResetCartesian(); }

        float Magnitude() { return HamJet::RTE::Math::IsFinite( _polar.magnitude ) ? _polar.magnitude
                                                                                   : ConvertToPolar() ? _polar.magnitude
                                                                                                      : NAN; }
        void Magnitude( float magnitude ) { _polar.magnitude = magnitude; ResetCartesian(); }

    private:
        Cartesian _cartesian;
        Polar _polar;

        void ResetCartesian() { _cartesian.x = _cartesian.y = NAN; }
        void ResetPolar() { _polar.azimuth = _polar.magnitude = NAN; }

        bool ConvertToCartesian()
        {
            if ( HamJet::RTE::Math::IsFinite( _polar.azimuth ) &&
                 HamJet::RTE::Math::IsFinite( _polar.magnitude ) )
            {
                _cartesian.x = _polar.magnitude * HamJet::RTE::Math::Cos( _polar.azimuth );
                _cartesian.y = _polar.magnitude * HamJet::RTE::Math::Sin( _polar.azimuth );
            }
            return HamJet::RTE::Math::IsFinite( _cartesian.x ) &&
                   HamJet::RTE::Math::IsFinite( _cartesian.y );
        };

        bool ConvertToPolar()
        {
            if ( HamJet::RTE::Math::IsFinite( _cartesian.x ) &&
                 HamJet::RTE::Math::IsFinite( _cartesian.y ) )
            {
                _polar.azimuth = HamJet::RTE::Math::ATan2( _cartesian.y, _cartesian.x );
                _polar.magnitude = HamJet::RTE::Math::Magnitude( _cartesian.x, _cartesian.y );
            }
            return HamJet::RTE::Math::IsFinite( _polar.azimuth ) &&
                   HamJet::RTE::Math::IsFinite( _polar.magnitude );
        };
    };

    // Thrust from -1.0 to +1.0
    // X is in the surge direction, while Y is in the sway direction.
    struct UnityScalarJetThrust
    {
        float X;
        float Y;
    };

    // Result types are used rather than out variables because
    // a) it's a nicer style (imo)
    // b) it plays nicer with C# SWIG
    template<typename T>
    struct Result
    {
        ErrorNo Status;
        T Value;
    };

    using FloatResult = Result<float>;
    using JetThrustEnvelopeResult = Result<JetThrustEnvelope>;

    using JetVariablesResult = Result<JetVariables>;
    using JetSurfaceVariablesResult = Result<JetSurfaceVariables>;

    using JetThrustInNewtonsResult = Result<JetThrustInNewtons>;
    using UnityScalarJetThrustResult = Result<UnityScalarJetThrust>;

// The Axis system used here is either Jet referenced or Vessel referenced as follows:
//
// Jet Referenced:
// |--------------------------------------------------------------------------------------|
// | Axis  | Description                          |      Direction        | Vessel Motion |
// |-------|--------------------------------------|-----------------------|---------------|
// |   x   | Along the jet centerline, coincident |   Positive Forward    |     Surge     |
// |       | with the Jet Shaft                   |                       |               |
// |-------|--------------------------------------|-----------------------|---------------|
// |   z   | Normal to x, and normal to the       |   Positive Downward   |     Heave     |
// |       | Bucket Pivot centerline              |                       |               |
// |-------|--------------------------------------|-----------------------|---------------|
// |   y   | Normal to x and z                    | Positive to Starboard |     Sway      |
// |--------------------------------------------------------------------------------------|
//
// Vessel Referenced:
// |---------------------------------------------------------------------------------------|
// | Axis  | Description                           |      Direction        | Vessel Motion |
// |-------|---------------------------------------|-----------------------|---------------|
// |   x   | Along the vessel centerline, parallel |   Positive Forward    |     Surge     |
// |       | to the waterjet longitudinal axis     |                       |               |
// |-------|---------------------------------------|-----------------------|---------------|
// |   z   | Normal to x                           |   Positive Downward   |     Heave     |
// |-------|---------------------------------------|-----------------------|---------------|
// |   y   | Normal to x and z                     | Positive to Starboard |     Sway      |
// |---------------------------------------------------------------------------------------|
//
// For the purposes of this model, the difference between Jet and Vessel referenced coordinates is
// generally the Deadrise, as most calculations are concerned with directional vectors rather than
// positional vectors. Internal calculations are typically Jet Referenced and then deadrise is applied
// to create Vessel Referenced values for the public interface.


    // The JetParameters struct refers to the as-manufactured parameters of a Jet. Most of these parameters are taken from Mechanical
    // Engineering drawings, whilst a few are derived from Hydrodynamic testing or mathematical modelling.
    struct JetParameters
    {
        // Thrust Parameters

        // WaterDensity is measured in kg/m^3. Previous documents and source code called this Rho and used a constant
        // value of 1024.0 (which is the approximate density of Sea Water)
        float WaterDensity;

        // Pump Efficiency is dimensionless and ranges 0..1. Previous documents and source code called this Fpmp or Eta_p
        float PumpEfficiency;

        // Inlet Efficency is dimensionless and ranges 0..1. Previous documents and souce code called this Fi or Eta_i
        float InletEfficiency;

        // NozzleRadius - Internal Nozzle Radius (in mm). This will also be the Stream radius when calculating Stream/Nozzle
        // areas and Stream volumes and velocities
        // Previous documents and source code refer to this as 'NR'. Previous documents and source code also refer to 'Dj' as Nozzle
        // Diameter - the references to diameter have been eliminated by calculating from NozzleRadius
        float NozzleRadius;

        // The wake factor compensates for the change in fluid velocity across the boundary layer at the intake. This
        // boundary layer between the high speed water right up against the hull and the zero speed free water further
        // away increases the average speed of the water into the intake and diminishes the total thrust.
        // Wake Factor is dimensionless and ranges 0..1. Typically it is around 0.03 .. 0.05
        // Previous source code called this Wf
        float WakeFactor;

        // MaximumStreamToVesselVelocityRatio is the ratio, at maximum speed, of the Water Jet Stream Velocity to the Vessel Velocity.
        // Previous source code called this MaxK. The K factor is a measure of how much the jet model accelerates the water.
        // MaximumStreamToVesselVelocityRatio is dimensionless and is typically 4.0.
        // StreamToVesselVelocityRatio = K factor = StreamVelocity / VesselVelocity
        // when StreamToVesselVelocityRatio > MaximumStreamToVesselVelocityRatio a derating equation is applied to the thrust calculated.
        float MaximumStreamToVesselVelocityRatio;

        // StaticReductionFactor is the Low speed (static) thrust derating factor.
        // At high JetToVesselVelocityRatio such as high power at low speed the static reduction factor comes in.
        // The StaticReductionFactor is a CWF specific value used to make the jet model match bollard pull test results.
        // StaticReductionFactor is dimensionless and is typically 0.07
        float StaticReductionFactor;

        // Jet Geometry

        // The terminology used here:
        // Jet                  - is used here to refer to the whole mechanical Jet Unit assembly
        // JetCenterline        - Refers to the centerline of the JetShaft, and also to the centerline of the Nozzle in its neutral
        //                        (zero steering) position
        // Stream               - refers to the water exiting the Nozzle. Other Hamilton documentation sometimes referred to this as
        //                        Jet Stream or Jet, however 'Jet' is also used to colloqually refer to the whole mechanical Jet Unit
        //                        assembly - so stream is used here.
        // Bucket               - refers to the whole mechanical assembly that is responsible for turning the Stream under
        //                        the vessel and creating reverse thrust. The main elements of the Reverse Bucket are the port
        //                        and starboard Reverse Ducts. The Bucket is raised and lowered by the BucketCylinder.
        // Duct                 - refers to either the port or starboard Reverse Ducts in the Reverse Bucket
        // HorizontalSplitter   - refers to the Horizontal Splitter in the Reverse Bucket. The position of the Horizontal Splitter
        //                        in the Stream determines the proportion of Stream which exits to the aft of the vessel (below the
        //                        Horizontal Splitter) or enters the Reverse Ducts (above the Horizontal Splitter). Hamilton Models
        //                        and prior source code refer to this as 'S'
        // VerticalSplitter     - refers to the Vertical Splitter in the Reverse Bucket. The Vertical and
        //                        Horizontal Splitters consituite the entrance to the Reverse Duct. The position of the Vertical
        //                        Splitter in the Stream determines the proportion of the Stream that is directed into the port and
        //                        starboard side Ducts.
        // SplitterIntersection - refers to the point where the HorizontalSplitter intersects the VerticalSplitter
        // BucketPivot          - This is the pin which the Bucket rotates around. It is parallel to the y axis. Some Hamilton
        //                        documentation refers to this as the Reverse Duct Pivot. Hamilton Models and prior source code
        //                        refer to this as 'P'
        // BucketCylinder       - refers to the Hydraulic Cylinder, which raises and lowers the Bucket.
        // BucketCylinderEnd    - refers to the attachment point between the Hydraulic Cylinder and the Bucket.
        // BucketCylinderPivot  - refers to the pivot point where the Hydraulic Cylinder is anchored (roughly speaking, this
        //                        is the transom).
        //
        // Nozzle             - refers to the rotatable exit from the Jet. The Nozzle is used to direct the Stream in order to provide
        //                      steerage.
        // NozzleCenter       - refers to the point, where the NozzlePivot intersects with the JetCenterline
        // NozzlePivot        - refers to the centerline that the Nozzle rotates around. It is parallel to the Z axis.

        // Measurement and angles always reference the centerline of any rotating joint, and the term offset refers to a centerline
        // to centerline measurement. These measurements are taken from a side elevation view of the Jet (i.e. looking at the x-z
        // plan)

        // HorizontalSplitterToBucketPivot - Distance (in mm) between HorizontalSplitter and BucketPivot.
        // Previous documents and source code refer to this as 'SP'.
        float HorizontalSplitterToBucketPivot;

        // BucketCylinderEndToBucketPivot - Distance (in mm) between the BucketCylinderEnd and the BucketPivot
        // Hamilton Models and prior source code refer to this as 'RP'.
        float BucketCylinderEndToBucketPivot;

        // BucketCylinderPivotToBucketPivot - Distance (in mm) between the CylinderPivot and the BucketPivot
        // Previous documents and source code refer to this as 'CP'.
        float BucketCylinderPivotToBucketPivot;

        // BucketPivotOffset - Offset (in mm) of BucketPivot below the Nozzle/Jet centerline. This is a centerline to
        // centerline offset.
        // Previous documents and source code refer to this as 'MP'.
        float BucketPivotOffset;

        // HorizontalSplitterToBucketCylinderEndAngle - Angle (in radians) between the HorizontalSplitter and the BucketCylinderEnd at the BucketPivot
        // Previous documents and source code refer to this as 'Epsilon'.
        float HorizontalSplitterToBucketCylinderEndAngle;

        // BucketCylinderPivotAngle - Angle (in radians) between the horizontal and the BucketCylinderPivot at the BucketPivot
        // Previous documents and source code refer to this as 'Chi'.
        float BucketCylinderPivotAngle;

        // BucketPivotToNozzlePivotOffset - Offset (in mm) of the BucketPivot centerline to the NozzlePivot centerline
        // Previous documents and source code refer to this as 'RS'.
        float BucketPivotToNozzlePivotOffset;

        // MinimumBucketCylinderPivotToBucketCylinderEnd - Minimum BucketCylinder Extension (in mm) when measured between the
        // BucketCylinderPivot and BucketCylinderEnd. This is the distance between BucketCylinderPivot and BucketCylinderEnd
        // when the BucketCylinder is at its smallest possible stroke.
        // Previous documents and source code refer to this as 'RCMin'.
        float MinimumBucketCylinderPivotToBucketCylinderEnd;

        // DuctOutletAngleInVertical (in radians) is the angle, in the (xz) vertical plane, between the Jet (x) axis and the reverse
        // duct outlet axis, when the Bucket is fully down. It is typically 25 degrees.
        // Previous documents and source code refer to this as 'DuctDelta'.
        float DuctOutletAngleInVertical;

        // DuctOutletAngleInHorizontal (in radians) is the angle, in the (xy) horizontal plane, between the Jet (x) axis and the reverse
        // duct outlet axis, when the Bucket is fully down. It is typically 33 degrees
        // Previous documents and source code refer to this as 'DuctAlpha'.
        float DuctOutletAngleInHorizontal;

        // DuctEfficiency is dimensionless and ranges 0..1. It is typically around 0.75 and is based upon Bollard Pull measurements
        // Previous documents and source code refer to this as 'DuctEff'.
        float DuctEfficiency;

        // SteeringNozzleLimit (in radians) is the maximum steering angle the Jet is capable of.
        // Valid range is 0 to 90 degrees. It is typically around 22 to 24 degrees.
        // Previous documents and source code refer to this as 'StrgLim'.
        float SteeringNozzleLimit;

        // MinimumBucketCylinderExtension (in mm) is the minimum valid BucketCylinder Extension. Typically values are 3..25 mm
        // It is necessary that MinimumBucketCylinderExtension < CutBucketCylinderExtension < DefaultZeroSpeedBucketCylinderExtension < MaximumBucketCylinderExtension
        // Previous documents and source code refer to this as 'StrokeMin'.
        float MinimumBucketCylinderExtension;

        // CutBucketCylinderExtension (in mm) is the BucketCylinder Extension where the HorizontalSplitter will begin to cut the Stream
        // It is necessary that MinimumBucketCylinderExtension < CutBucketCylinderExtension < DefaultZeroSpeedBucketCylinderExtension < MaximumBucketCylinderExtension
        // Previous documents and source code refer to this as 'StrokeCut'.
        float CutBucketCylinderExtension;

        // DefaultZeroSpeedBucketCylinderExtension (in mm) is the Cylinder Extension which _should_ result in no forward or reverse surge thrust.
        // It is necessary that MinimumBucketCylinderExtension < CutBucketCylinderExtension < DefaultZeroSpeedBucketCylinderExtension < MaximumBucketCylinderExtension
        // Previous documents and source code refer to this as zero-speed stroke or 'StrokeZsDefault'.
        float DefaultZeroSpeedBucketCylinderExtension;

        // MaximumBucketCylinderExtension (in mm) is the maximum valid Cylinder Extension.
        // It is necessary that MinimumBucketCylinderExtension < CutBucketCylinderExtension < DefaultZeroSpeedBucketCylinderExtension < MaximumBucketCylinderExtension
        // Previous documents and source code refer to this as 'StrokeMax'.
        float MaximumBucketCylinderExtension;

        // SteeringSlope (in radians/sway) is an estimated/modeled slope of the radians of steering required to generate a
        // sway - the sway being normalised to -1..+1. As sway in this context is dimensionless, the true units are just
        // radians. SteeringSlope is used to generate an initial estimate for iteration, and then to estimate a step size
        // for the next iteration based on the current iteration error.
        // Previous documents and source code refer to this as 'SlopeStrg'.
        float SteeringSlope;

        // BucketCylinderSlope (in mm/surge) is an estimated/modeled slope of the mm of BucketCylinder extension required to
        // generate a surge - the surge being normalised to -1..+1. As surge in this context is dimensionless, the true
        // units are just mm. BucketCylinderSlope is used to generate an initial estimate for iteration, and then to estimate
        // a step size for the next iteration based on the current iteration error.
        // Previous documents and source code refer to this as 'SlopeRev'.
        float BucketCylinderSlope;

        // ImpellerRatingAt1000 (in kW) is the Power consumed by the Impeller at 1000 RPM
        // Previous documents and source code refer to this as 'ImpellerRating'.
        float ImpellerRatingAt1000;
    };

    // Note that these reflect the Bipolar demand, rather than a Unipolar Output.
    // So -100% needs to be at the Port soft endstop, +100% at the Stbd soft endstop, and 0% is always Dead-Ahead.
    using SteeringLookup = HamJet::Data::Utilities::BidirectionalLookup<
        HamJet::Types::HJTypes::AngleDegreesBipolar,
        HamJet::Types::HJTypes::PercentageBipolar,
        LookupTableCapacity>;

    // Similarly for Reverse, -100% is fully down (at the low soft endstop), +100% is fully up (at the high soft endstop, or at the cut),
    // and 0% is always Zero-Speed.
    using ReverseLookup = HamJet::Data::Utilities::BidirectionalLookup<
        HamJet::Types::HJTypes::LengthLow,
        HamJet::Types::HJTypes::PercentageBipolar,
        LookupTableCapacity>;

    // SWIG really struggles with generating interfaces to Lookups.
    // So create wrappers here it can handle, and allow the JetModel to be Initialised with them if required.
    // Note that these wrappers involve extra conversions and copying so should only be used with SWIG.
    // Also note that these points will be treated as float representations of AngleDegreesBipolar (Steering),
    // LengthLow (Reverse) and Percentage Bipolar (Demand), which is not the same as the former Point2D interface,
    // for which data is still floating around.
    struct SWIGLookupData
    {
    public:
        SWIGLookupData( const HamJet::RTE::Utilities::Point2D* ppoints, uint32_t count )
        {
            Count = HamJet::RTE::Math::Min( count, LookupTableCapacity );
            for ( uint32_t i = 0; i < Count; i++ )
            {
                Points[i] = ppoints[i];
            }
        }

        uint32_t Count;
        HamJet::RTE::Utilities::Point2D Points[LookupTableCapacity];
    };

    class JetModel
    {
    public:
        /// Default constructor, which leaves _initialised == false
        /// Call Init() before using other methods on this class
        ///
        JetModel() = default;
        ~JetModel() = default;

        /// Initialise the JetModel class
        ///
        /// @param jetParameters    The JetParameters for this Manufactured Model of Jet
        /// @param shaftSpeedMin    The minimum allowable ShaftSpeed (often referred to as idle RPM)
        /// @param shaftSpeedMax    The maximum allowable ShaftSpeed (in RPM)
        /// @param deadrise         is Deadrise angle in radians. Positive for Port, negative for Starboard (+/- PI/4)
        /// @param steeringLookup   is the lookup table to convert steering angle to a steering Demand
        /// @param reverseLookup    is the lookup table to convert reverse bucket cylinder stroke to reverse Demand
        ///
        void Init( const JetParameters& jetParameters,
                   uint16_t shaftSpeedMin,
                   uint16_t shaftSpeedMax,
                   float deadrise,
                   const SteeringLookup& steeringLookup,
                   const ReverseLookup& reverseLookup );

        /// Initialise the JetModel class with more SWIG friendly data.
        ///
        /// @param jetParameters        The JetParameters for this Manufactured Model of Jet
        /// @param shaftSpeedMin        The minimum allowable ShaftSpeed (often referred to as idle RPM)
        /// @param shaftSpeedMax        The maximum allowable ShaftSpeed (in RPM)
        /// @param deadrise             is Deadrise angle in radians. Positive for Port, negative for Starboard (+/- PI/4)
        /// @param steeringLookupData   is the lookup table to convert steering angle to a steering Demand (as floats)
        /// @param reverseLookupData    is the lookup table to convert reverse bucket cylinder stroke to reverse Demand (as floats)
        ///
        void SWIGInit( const JetParameters& jetParameters,
                       uint16_t shaftSpeedMin,
                       uint16_t shaftSpeedMax,
                       float deadrise,
                       const SWIGLookupData& steeringLookupData,
                       const SWIGLookupData& reverseLookup );

        bool IsInitialised() const { return _initialised; }

        /// Reset the JetModel class
        ///
        /// Further calls to the JetModel will fail until re-initialised.
        ///
        void Reset();

        /// Return the maximum achievable thrust envelope for the jet.
        ///
        /// @return the Envelope, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Envelope will be default-constructed.
        ///
        JetThrustEnvelopeResult GetThrustEnvelope() const;

        /// Calculate the jet and engine variables required to achieve a given thrust.
        /// Requires a full initialisation (including Throttle Calibration).
        ///
        /// @param thrust           the required thrust (in Newtons)
        /// @param vesselSpeed      the current boat speed in m/s
        ///
        /// @return the Jet Variables, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Jet Variables will be default-constructed.
        ///
        JetSurfaceVariablesResult CalculateJetSurfaceVariables( JetThrustInNewtons thrust, float vesselSpeed ) const;

        /// Calculate the predicted X & Y thrusts from given steering, reverse and throttle values
        /// Requires a full initialisation (including Throttle Calibration).
        ///
        /// @param feedback                 the steering (+/-1), bucket (+/-1) and shaft rpm (0..MAX) state variables
        /// @param vesselSpeed              the current boat speed in m/s
        ///
        /// @return the Jet Thrust In Newtons, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Thrust will be default-constructed.
        ///
        JetThrustInNewtonsResult CalculateThrusts( const JetSurfaceVariables& feedback, float vesselSpeed ) const;

        // The below methods deal with the variables in radians, mm and RPM space

        /// Calculate the predicted X & Y thrusts from given steering, reverse and jet shaft speed values
        /// Only intended for use with SWIG. Should be populated from PercentageBipolar values.
        ///
        /// @param steering                 Steering ranges +/-100% (-100 for full port, 0 dead ahead, +100 for full starboard)
        /// @param reverse                  Reverse ranges +/- 100% (-100 for full reverse, 0 for the Bucket zero-speed setting,
        ///                                 and +100 for full ahead)
        /// @param shaftSpeed               Jet shaft speed in RPM
        /// @param vesselSpeed              the current boat speed in m/s
        ///
        /// @return the Jet Thrust In Newtons, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Thrust will be default-constructed.
        ///
        JetThrustInNewtonsResult SWIGCalculateThrusts( float steering, float reverse, uint16_t  shaftSpeed, float vesselSpeed ) const;

        /// Calculate the predicted X & Y thrusts from given steering, reverse and throttle values
        /// Requires a full initialisation (including Throttle Calibration).
        ///
        /// @param variables                the steering (radians), bucket stroke (mm) and jet shaft speed (RPM)
        /// @param vesselSpeed              the current boat speed in m/s
        ///
        /// @return the Jet Thrust In Newtons, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Thrust will be default-constructed.
        ///
        JetThrustInNewtonsResult CalculateThrusts( const JetVariables& variables, float vesselSpeed ) const;

        // The below methods, CalculateJetVariables(thrust, azimuth, ...), CalculateDeadAheadThrust(), CalculateFlowProportions() and CalculateShaftSpeed()
        // could be private, but have been left public for modelling purposes

        /// Calculate the jet and engine variables to achieve a given thrust.
        /// Requires a full initialisation (including Throttle Calibration).
        ///
        /// @param thrust           the required thrust in Newtons (N)
        /// @param vesselSpeed      the current boat speed in m/s
        ///
        /// @return the Jet Variables, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Variables will be default-constructed.
        ///
        JetVariablesResult CalculateJetVariables( JetThrustInNewtons thrust, float vesselSpeed ) const;

        /// Calculate the developed thrust when dead ahead as per
        /// Predica / Savitsky / http://hamctl/trac/wiki/CwfhJetThrustModel.
        /// Does not require Throttle Calibration
        ///
        /// @param shaftSpeed       the jet shaft speed in RPM
        /// @param vesselSpeed      the current boat speed in m/s
        ///
        /// @return the Thrust in Newtons, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Thrust will be default-constructed.
        ///
        FloatResult CalculateDeadAheadThrust( float shaftSpeed, float vesselSpeed ) const;

        /// Calculate the flow of water through the steering and reverse
        /// for a given position and hence the percentage X and Y thrust.
        /// Does not require Throttle Calibration
        ///
        /// @param steering                 the steering deflection in radians, positive to port
        /// @param bucketCylinderStroke     the reverse cylinder stroke in mm
        ///
        /// @return the Thrust in scale from -1.0 to +1.0, or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Thrust will be default-constructed.
        ///
        UnityScalarJetThrustResult CalculateFlowProportions( float steering, float bucketCylinderStroke ) const;

        /// Calculate the ShaftSpeed required to generate the requested Dead-ahead thrust
        /// Requires a full initialisation (including Throttle Calibration).
        ///
        /// @param requestedThrust      the target thrust in N
        /// @param vesselSpeed          the current boat speed in m/s
        ///
        /// @return the jet shaft speed (in RPM), or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the jet shaft speed will be default-constructed.
        ///
        FloatResult CalculateShaftSpeed( float requestedThrust, float vesselSpeed ) const;

        /// Calculate the power at a given jet shaft speed
        ///
        /// @param shaftSpeed           the jet shaft speed in RPM
        ///
        /// @return the Power (in W), or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Power will be default-constructed.
        ///
        FloatResult CalculatePower( float shaftSpeed ) const;

        /// Calculate the torque at a given jet shaft speed
        ///
        /// @param shaftSpeed           the jet shaft speed in RPM
        ///
        /// @return the Torque (in N.m), or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the Torque will be default-constructed.
        ///
        FloatResult CalculateTorque( float shaftSpeed ) const;

        /// Calculate the jet shaft speed at a given torque
        ///
        /// @param torque               the torque in Nm
        ///
        /// @return the jet shaft speed (in RPM), or a Result with Status=ErrorNotInitialised if not initialised.
        ///         In this case, the jet shaft speed will be default-constructed.
        ///
        FloatResult CalculateShaftSpeed( float torque ) const;

        /// Re-calculate the minimum jet shaft speed according to a desired Minimum Shaft Speed.
        /// Can never fail.
        ///
        /// @param minimumShaftSpeed    the desired minimum jet shaft speed as RPM
        ///
        void SetMinimumShaftSpeed( float minimumShaftSpeed );

    private:
        JetModel(const JetModel&) = delete;
        JetModel& operator=(const JetModel&) = delete;
        JetModel(const JetModel&&) = delete;
        JetModel& operator=(const JetModel&&) = delete;

        float CalculateBucketAngle(float bucketCylinderStroke) const;

        void CalculateSplitterLocation(float steering,
                                       float bucketCylinderStroke,
                                       float& normalisedY,
                                       float& normalisedZ,
                                       float& bucketAngle) const;

        ErrorNo Update();

        void CalculateSteeringReverseAndProportions(float requestX,
                                                    float requestY,
                                                    float slope,
                                                    bool onSurge,
                                                    float& proportionX,
                                                    float& proportionY,
                                                    float& steering,
                                                    float& reverse) const;

        static float ChordArea(float apothem);
        static float AreaK(float y, float z);

        bool _initialised = false;
        JetParameters _parameters;
        uint16_t _minimumShaftSpeed;
        uint16_t _maximumShaftSpeed;
        float _deadrise;

        // Lookup tables
        // ( X=Steering Nozzle Angle   Y=Steering Percentage )
        SteeringLookup _steeringLookup;
        // ( X=Reverse Cylinder Stroke Y=Reverse Percentage )
        ReverseLookup _reverseLookup;

        // _idleThrust is stationary thrust, at minimal ShaftSpeed
        float _idleThrust;

        // Thrust Envelope - see Update() for discussion of the _azimuths
        JetThrustEnvelope _thrustEnvelope;
        float _azimuthPortAhead;
        float _azimuthPortAstern;
        float _azimuthStarboardAhead;
        float _azimuthStarboardAstern;
    };

// Global data

// Functions

}
