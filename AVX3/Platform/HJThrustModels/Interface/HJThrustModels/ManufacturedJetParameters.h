/// Manufactured Jet Parameters
///
/// This file contains declarations for the JetParameters and the steering, reverse and throttle tables for each Hamilton-Manufactured Jet
/// This is meant to serve as a placeholder for these values, and may ultimately end up in XML, for use by the support tool, or some other format
///
/// @file ManufacturedJetParameters.h
/// @date 28/02/2018
///

// Usage example:
//      #include "HJThrustModels/ManufacturedJetParameters.h"
//      _213parameters  jetParameters213;
//      SteeringLookup steeringLookup;
//      ReverseLookup reverseLookup;
//      ThrottleLookup throttleLookup;
//
//      steeringLookup.Init(_213Steering, NUM_ENTRIES(_213Steering));
//      reverseLookup.Init(_213Reverse, NUM_ENTRIES(_213Reverse));
//      throttleLookup.Init(_ThrottleLookupDefault, NUM_ENTRIES(_ThrottleLookupDefault));
//
//      JetModel  model;
//      model.Init(jetParameters213, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians(-16.0f), steeringLookup, reverseLookup, throttleLookup)
//

#ifndef __MANUFACTUREDJETPARAMETERS_H__
#define __MANUFACTUREDJETPARAMETERS_H__

// Includes
#include "HamRTime/Math/Math.h"
#include "JetModel.h"


// Global data
const HamJet::RTE::Utilities::Point2D _ThrottleLookupDefault[] =
{
    // RPM, Throttle(0..1)
    {  500, 0.0f },
    { 1000, 0.1f },
    { 1500, 0.2f },
    { 2000, 0.3f },
    { 2500, 0.4f },
    { 3000, 0.5f },
    { 3500, 0.6f },
    { 4000, 0.7f },
    { 4500, 0.8f },
    { 5000, 0.9f },
    { 5500, 1.0f }
};

// Model 213 Data
const HamJet::RTE::Utilities::Point2D _213Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-23.5f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians(  0.0f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 22.4f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _213Reverse[] =
{
    {   6.00f,  1.00f },
    {  24.00f,  0.87f },
    {  39.00f,  0.75f },
    {  51.00f,  0.62f },
    {  62.00f,  0.49f },
    {  73.00f,  0.36f },
    {  83.00f,  0.24f },
    {  95.00f,  0.11f },
    { 106.20f,  0.00f },
    { 108.00f, -0.06f },
    { 123.00f, -0.53f },
    { 142.00f, -1.00f }
};

// _213ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _213ReverseOld[] =
{
    {   6, 1.0f },
    {  24, 0.9f },
    {  39, 0.8f },
    {  51, 0.7f },
    {  62, 0.6f },
    {  73, 0.5f },
    {  83, 0.4f },
    {  95, 0.3f },
    { 108, 0.2f },
    { 123, 0.1f },
    { 142, 0.0f }
};

const uint16_t _213ShaftSpeedMin = 750;
const uint16_t _213ShaftSpeedMax = 2200;

class _213parameters : public HamJet::Models::Control::JetParameters
{
public:
    _213parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.8f;                       // Fpmp
        InletEfficiency =                               0.7f;                       // Fi
        NozzleRadius =                                  109.0f / 2;                 // Dj/2
        WakeFactor =                                    0.03f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               261.7f;                     // SP
        BucketCylinderEndToBucketPivot =                188.7f;                     // RP
        BucketCylinderPivotToBucketPivot =              372.0f;                     // CP
        BucketPivotOffset =                             77.0f;                      // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(63.3f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(29.1f);    // CHI
        BucketPivotToNozzlePivotOffset =                109.5f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 260.0f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(22.0f);    // STRG_LIM
        MinimumBucketCylinderExtension =                6.0f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    53.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       106.2f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                142.0f;                     // STROKE_MAX
        SteeringSlope =                                 0.8f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -40.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          1.86f;                      // Imp Rate
    }
};


// Model 292 Data
const HamJet::RTE::Utilities::Point2D _292Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-22.57f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians(  0.00f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 22.80f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _292Reverse[] =
{
    {   3.00f,  1.00f },
    {   6.00f,  0.97f },
    {  25.00f,  0.83f },
    {  43.00f,  0.70f },
    {  62.00f,  0.58f },
    {  80.00f,  0.47f },
    {  99.00f,  0.35f },
    { 118.00f,  0.24f },
    { 138.00f,  0.12f },
    { 157.00f,  0.01f },
    { 158.20f,  0.00f },
    { 177.00f, -0.44f },
    { 193.00f, -0.84f },
    { 199.00f, -1.00f }
};

// _292ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _292ReverseOld[] =
{
    {   3, 1.000f },
    {   6, 0.979f },
    {  25, 0.864f },
    {  43, 0.760f },
    {  62, 0.665f },
    {  80, 0.575f },
    {  99, 0.487f },
    { 118, 0.396f },
    { 138, 0.304f },
    { 157, 0.211f },
    { 177, 0.115f },
    { 193, 0.032f },
    { 199, 0.000f }
};

const uint16_t _292ShaftSpeedMin = 460;
const uint16_t _292ShaftSpeedMax = 1600;

class _292parameters : public HamJet::Models::Control::JetParameters
{
public:
    _292parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.83f;                      // Fpmp
        InletEfficiency =                               0.75f;                      // Fi
        NozzleRadius =                                  150.0f / 2;                 // Dj/2
        WakeFactor =                                    0.05f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               428.5f;                     // SP
        BucketCylinderEndToBucketPivot =                324.7f;                     // RP
        BucketCylinderPivotToBucketPivot =              393.2f;                     // CP
        BucketPivotOffset =                             140.0f;                     // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(60.0f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(53.25f);   // CHI
        BucketPivotToNozzlePivotOffset =                228.0f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 151.9f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(22.0f);    // STRG_LIM
        MinimumBucketCylinderExtension =                3.0f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    82.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       158.2f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                199.0f;                     // STROKE_MAX
        SteeringSlope =                                 1.2f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -30.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          12.5f;                      // Imp Rate
    }
};


// Model 322 Data
const HamJet::RTE::Utilities::Point2D _322Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-23.49f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians  (0.00f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 22.02f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _322Reverse[] =
{
    {   3.00f,  1.00f },
    {   6.00f,  0.97f },
    {  25.00f,  0.82f },
    {  43.00f,  0.69f },
    {  62.00f,  0.56f },
    {  80.00f,  0.45f },
    {  99.00f,  0.33f },
    { 118.00f,  0.21f },
    { 138.00f,  0.10f },
    { 153.00f,  0.00f },
    { 157.00f, -0.08f },
    { 177.00f, -0.50f },
    { 193.00f, -0.86f },
    { 199.00f, -1.00f }
};

// _322ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _322ReverseOld[] =
{
    {   3, 1.000f },
    {   6, 0.979f },
    {  25, 0.864f },
    {  43, 0.760f },
    {  62, 0.665f },
    {  80, 0.575f },
    {  99, 0.487f },
    { 118, 0.396f },
    { 138, 0.304f },
    { 157, 0.211f },
    { 177, 0.115f },
    { 193, 0.032f },
    { 199, 0.000f }
};

const uint16_t _322ShaftSpeedMin = 400;
const uint16_t _322ShaftSpeedMax = 1500;

class _322parameters : public HamJet::Models::Control::JetParameters
{
public:
    _322parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.85f;                      // Fpmp
        InletEfficiency =                               0.75f;                      // Fi
        NozzleRadius =                                  170.0f / 2;                 // Dj/2
        WakeFactor =                                    0.05f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               475.3f;                     // SP
        BucketCylinderEndToBucketPivot =                296.2f;                     // RP
        BucketCylinderPivotToBucketPivot =              438.1f;                     // CP
        BucketPivotOffset =                             134.0f;                     // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(61.7f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(40.3f);    // CHI
        BucketPivotToNozzlePivotOffset =                197.0f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 254.8f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(22.0f);    // STRG_LIM
        MinimumBucketCylinderExtension =                3.0f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    83.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       153.0f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                199.0f;                     // STROKE_MAX
        SteeringSlope =                                 1.2f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -40.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          25.8f;                      // Imp Rate
    }
};


// Model 364 Data
const HamJet::RTE::Utilities::Point2D _364Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-22.15f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians(  0.00f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 23.15f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _364Reverse[] =
{
    {  24.73f,  1.00f },
    {  29.27f,  0.98f },
    {  34.85f,  0.96f },
    {  41.42f,  0.92f },
    {  48.67f,  0.86f },
    {  56.57f,  0.80f },
    {  64.95f,  0.72f },
    {  73.67f,  0.62f },
    {  82.65f,  0.50f },
    {  91.86f,  0.36f },
    { 101.19f,  0.20f },
    { 110.60f,  0.04f },
    { 112.90f,  0.00f },
    { 120.07f, -0.14f },
    { 129.51f, -0.30f },
    { 138.94f, -0.46f },
    { 148.30f, -0.62f },
    { 157.59f, -0.76f },
    { 166.77f, -0.88f },
    { 176.77f, -1.00f }
};

// _364ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _364ReverseOld[] =
{
    {  24.73f, 1.00f },
    {  29.27f, 0.99f },
    {  34.85f, 0.98f },
    {  41.42f, 0.96f },
    {  48.67f, 0.93f },
    {  56.57f, 0.90f },
    {  64.95f, 0.86f },
    {  73.67f, 0.81f },
    {  82.65f, 0.75f },
    {  91.86f, 0.68f },
    { 101.19f, 0.60f },
    { 110.60f, 0.52f },
    { 120.07f, 0.43f },
    { 129.51f, 0.35f },
    { 138.94f, 0.27f },
    { 148.30f, 0.19f },
    { 157.59f, 0.12f },
    { 166.77f, 0.06f },
    { 176.77f, 0.00f }
};

const uint16_t _364ShaftSpeedMin = 550;
const uint16_t _364ShaftSpeedMax = 2300;

class _364parameters : public HamJet::Models::Control::JetParameters
{
public:
    _364parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.85f;                      // Fpmp
        InletEfficiency =                               0.75f;                      // Fi
        NozzleRadius =                                  190.0f / 2;                 // Dj/2
        WakeFactor =                                    0.05f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               471.0f;                     // SP
        BucketCylinderEndToBucketPivot =                294.2f;                     // RP
        BucketCylinderPivotToBucketPivot =              402.3f;                     // CP
        BucketPivotOffset =                             135.0f;                     // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(68.3f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(45.3f);    // CHI
        BucketPivotToNozzlePivotOffset =                222.5f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 211.0f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(22.0f);    // STRG_LIM
        MinimumBucketCylinderExtension =                25.0f;                      // STROKE_MIN
        CutBucketCylinderExtension =                    33.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       112.9f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                177.0f;                     // STROKE_MAX
        SteeringSlope =                                 1.2f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -65.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          42.0f;                      // Imp Rate
    }
};


// Model 403 Data
const HamJet::RTE::Utilities::Point2D _403Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-22.15f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians(  0.00f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 23.15f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _403Reverse[] =
{
    {   8.30f,  1.00f },
    {  26.50f,  0.90f },
    {  44.80f,  0.77f },
    {  63.20f,  0.63f },
    {  82.00f,  0.46f },
    { 100.90f,  0.26f },
    { 119.90f,  0.06f },
    { 124.80f,  0.00f },
    { 139.00f, -0.26f },
    { 158.00f, -0.55f },
    { 176.80f, -0.85f },
    { 187.90f, -1.00f }
};

// _403ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _403ReverseOld[] =
{
    {   8.3f, 1.00f },
    {  26.5f, 0.94f },
    {  44.8f, 0.86f },
    {  63.2f, 0.78f },
    {  82.0f, 0.68f },
    { 100.9f, 0.56f },
    { 119.9f, 0.44f },
    { 139.0f, 0.30f },
    { 158.0f, 0.18f },
    { 176.8f, 0.06f },
    { 187.9f, 0.00f }
};

const uint16_t _403ShaftSpeedMin = 600;
const uint16_t _403ShaftSpeedMax = 2000;

class _403parameters : public HamJet::Models::Control::JetParameters
{
public:
    _403parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.86f;                      // Fpmp
        InletEfficiency =                               0.75f;                      // Fi
        NozzleRadius =                                  210.0f / 2;                 // Dj/2
        WakeFactor =                                    0.05f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               608.0f;                     // SP
        BucketCylinderEndToBucketPivot =                330.0f;                     // RP
        BucketCylinderPivotToBucketPivot =              452.0f;                     // CP
        BucketPivotOffset =                             168.0f;                     // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(69.1f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(45.6f);    // CHI
        BucketPivotToNozzlePivotOffset =                345.0f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 233.5f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(22.0f);    // STRG_LIM
        MinimumBucketCylinderExtension =                8.0f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    49.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       124.8f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                188.0f;                     // STROKE_MAX
        SteeringSlope =                                 1.5f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -50.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          61.0f;                      // Imp Rate
    }
};


// Model 422 Data
const HamJet::RTE::Utilities::Point2D _422Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-25.32f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians(  0.00f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 25.29f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _422Reverse[] =
{
    {   2.10f,  1.00f },
    {  28.60f,  0.90f },
    {  54.10f,  0.78f },
    {  77.70f,  0.63f },
    {  99.50f,  0.47f },
    { 119.60f,  0.29f },
    { 137.80f,  0.10f },
    { 147.00f,  0.00f },
    { 154.60f, -0.22f },
    { 170.30f, -0.63f },
    { 184.90f, -1.00f }
};

// _422ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _422ReverseOld[] =
{
    {   2.1f, 1.00f },
    {  28.6f, 0.93f },
    {  54.1f, 0.84f },
    {  77.7f, 0.73f },
    {  99.5f, 0.61f },
    { 119.6f, 0.48f },
    { 137.8f, 0.34f },
    { 154.6f, 0.21f },
    { 170.3f, 0.10f },
    { 184.9f, 0.00f }
};

const uint16_t _422ShaftSpeedMin = 600;
const uint16_t _422ShaftSpeedMax = 2000;

class _422parameters : public HamJet::Models::Control::JetParameters
{
public:
    _422parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.875f;                     // Fpmp
        InletEfficiency =                               0.78f;                      // Fi
        NozzleRadius =                                  230.0f / 2;                 // Dj/2
        WakeFactor =                                    0.05f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               610.0f;                     // SP
        BucketCylinderEndToBucketPivot =                252.5f;                     // RP
        BucketCylinderPivotToBucketPivot =              467.0f;                     // CP
        BucketPivotOffset =                             0.0f;                       // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(78.5f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(31.1f);    // CHI
        BucketPivotToNozzlePivotOffset =                335.6f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 314.0f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(24.0f);    // STRG_LIM
        MinimumBucketCylinderExtension =                7.6f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    88.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       147.0f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                188.7f;                     // STROKE_MAX
        SteeringSlope =                                 1.5f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -30.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          100.0f;                     // Imp Rate
    }
};


// Model 461 Data
const HamJet::RTE::Utilities::Point2D _461Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-25.35f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians(  0.00f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 25.37f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _461Reverse[] =
{
    {   8.70f,  1.00f },
    {  38.10f,  0.85f },
    {  67.70f,  0.69f },
    {  97.60f,  0.51f },
    { 127.60f,  0.33f },
    { 157.60f,  0.14f },
    { 181.15f,  0.00f },
    { 187.60f, -0.08f },
    { 217.30f, -0.42f },
    { 246.80f, -0.72f },
    { 275.80f, -1.00f }
};

// _461ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _461ReverseOld[] =
{
    {   8.7f, 1.00f },
    {  38.1f, 0.90f },
    {  67.7f, 0.79f },
    {  97.6f, 0.67f },
    { 127.6f, 0.55f },
    { 157.6f, 0.42f },
    { 187.6f, 0.30f },
    { 217.3f, 0.19f },
    { 246.8f, 0.09f },
    { 275.8f, 0.00f }
};

const uint16_t _461ShaftSpeedMin = 600;
const uint16_t _461ShaftSpeedMax = 2000;

class _461parameters : public HamJet::Models::Control::JetParameters
{
public:
    _461parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.878f;                     // Fpmp
        InletEfficiency =                               0.8f;                       // Fi
        NozzleRadius =                                  258.0f / 2;                 // Dj/2
        WakeFactor =                                    0.06f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               616.0f;                     // SP
        BucketCylinderEndToBucketPivot =                450.0f;                     // RP
        BucketCylinderPivotToBucketPivot =              696.0f;                     // CP
        BucketPivotOffset =                             175.0f;                     // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(70.0f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(37.7f);    // CHI
        BucketPivotToNozzlePivotOffset =                300.0f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 421.0f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(24.0f);    // STRG_LIM
        MinimumBucketCylinderExtension =                8.7f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    55.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       181.15f;                    // STROKE_ZS
        MaximumBucketCylinderExtension =                275.8f;                     // STROKE_MAX
        SteeringSlope =                                 1.5f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -80.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          175.0f;                     // Imp Rate
    }
};


// Model 521 Data
const HamJet::RTE::Utilities::Point2D _521Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians(-24.9f),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians(  0.0f),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( 25.9f), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _521Reverse[] =
{
    {   6.0f,  1.00f },
    {  32.0f,  0.86f },
    {  59.0f,  0.71f },
    {  85.0f,  0.57f },
    { 111.0f,  0.42f },
    { 138.0f,  0.27f },
    { 164.0f,  0.13f },
    { 189.0f,  0.00f },
    { 190.0f, -0.02f },
    { 216.0f, -0.53f },
    { 242.0f, -1.00f }
};

// _521ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _521ReverseOld[] =
{
    {   6.0f, 1.00f },
    {  32.0f, 0.885f },
    {  59.0f, 0.77f },
    {  85.0f, 0.651f },
    { 111.0f, 0.53f },
    { 138.0f, 0.411f },
    { 164.0f, 0.296f },
    { 190.0f, 0.189f },
    { 216.0f, 0.09f },
    { 242.0f, 0.00f }
};

const uint16_t _521ShaftSpeedMin = 355;
const uint16_t _521ShaftSpeedMax = 1255;

class _521parameters : public HamJet::Models::Control::JetParameters
{
public:
    _521parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.881f;                     // Fpmp
        InletEfficiency =                               0.8f;                       // Fi
        NozzleRadius =                                  290.0f / 2;                 // Dj/2
        WakeFactor =                                    0.06f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               860.0f;                     // SP
        BucketCylinderEndToBucketPivot =                440.0f;                     // RP
        BucketCylinderPivotToBucketPivot =              586.0f;                     // CP
        BucketPivotOffset =                             233.0f;                     // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians(65.0f);    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians(47.0f);    // CHI
        BucketPivotToNozzlePivotOffset =                518.0f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 297.0f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians(25.0f);    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians(33.0f);    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians(25.7f);    // STRG_LIM
        MinimumBucketCylinderExtension =                5.9f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    94.0f;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       189.0f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                242.0f;                     // STROKE_MAX
        SteeringSlope =                                 1.5f;                       // SLOPE_STRG
        BucketCylinderSlope =                           -60.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          330.0f;                     // Imp Rate
    }
};


// Model 651 Data
const HamJet::RTE::Utilities::Point2D _651Steering[] =
{
    { HamJet::RTE::Math::DegreesToRadians( 25.12f ),  1.0f },
    { HamJet::RTE::Math::DegreesToRadians( 0.0f ),  0.0f },
    { HamJet::RTE::Math::DegreesToRadians( -25.07f ), -1.0f }
};

const HamJet::RTE::Utilities::Point2D _651Reverse[] =
{
    {   9.0f,  1.00f },
    {  44.0f,  0.86f },
    {  79.0f,  0.72f },
    { 115.0f,  0.56f },
    { 151.0f,  0.39f },
    { 187.0f,  0.24f },
    { 222.0f,  0.10f },
    { 255.0f,  0.00f },
    { 257.0f, -0.04f },
    { 290.0f, -0.59f },
    { 323.0f, -1.00f }
};

// _651ReverseOld is the reverse table, as per CTL - it ranges 0..1, compared with -1..+1 with 0 being ZeroSpeed for the converted table above
const HamJet::RTE::Utilities::Point2D _651ReverseOld[] =
{
    {   9.0f, 1.00f },
    {  44.0f, 0.88f },
    {  79.0f, 0.76f },
    { 115.0f, 0.62f },
    { 151.0f, 0.48f },
    { 187.0f, 0.35f },
    { 222.0f, 0.23f },
    { 257.0f, 0.14f },
    { 290.0f, 0.06f },
    { 323.0f, 0.00f }
};

const uint16_t _651ShaftSpeedMin = 279;
const uint16_t _651ShaftSpeedMax = 987;

class _651parameters : public HamJet::Models::Control::JetParameters
{
public:
    _651parameters()
    {
        WaterDensity =                                  1024.0f;                    // Rho
        PumpEfficiency =                                0.8888f;                    // Fpmp
        InletEfficiency =                               0.8f;                       // Fi
        NozzleRadius =                                  360.0f / 2;                 // Dj/2
        WakeFactor =                                    0.07f;                      // Wf
        MaximumStreamToVesselVelocityRatio =            4.0f;                       // MaxK
        StaticReductionFactor =                         0.07f;                      // SRF

        HorizontalSplitterToBucketPivot =               918.0f;                     // SP
        BucketCylinderEndToBucketPivot =                524.0f;                     // RP
        BucketCylinderPivotToBucketPivot =              590.0f;                     // CP
        BucketPivotOffset =                             245.0f;                     // MP
        HorizontalSplitterToBucketCylinderEndAngle =    HamJet::RTE::Math::DegreesToRadians( 58.3f );    // EPSILON
        BucketCylinderPivotAngle =                      HamJet::RTE::Math::DegreesToRadians( 60.4f );    // CHI
        BucketPivotToNozzlePivotOffset =                446.0f;                     // RS
        MinimumBucketCylinderPivotToBucketCylinderEnd = 204.0f;                     // RCMin
        DuctOutletAngleInVertical =                     HamJet::RTE::Math::DegreesToRadians( 25.0f );    // DUCT_DELTA
        DuctOutletAngleInHorizontal =                   HamJet::RTE::Math::DegreesToRadians( 33.0f );    // DUCT_ALPHA
        DuctEfficiency =                                0.75f;                      // DUCT_EFF
        SteeringNozzleLimit =                           HamJet::RTE::Math::DegreesToRadians( 25.1f );    // STRG_LIM
        MinimumBucketCylinderExtension =                9.0f;                       // STROKE_MIN
        CutBucketCylinderExtension =                    126.0;                      // STROKE_CUT
        DefaultZeroSpeedBucketCylinderExtension =       255.0f;                     // STROKE_ZS
        MaximumBucketCylinderExtension =                322.8f;                     // STROKE_MAX
        SteeringSlope =                                 1.35f;                      // SLOPE_STRG
        BucketCylinderSlope =                           -80.0f;                     // SLOPE_REV
        ImpellerRatingAt1000 =                          1040.0f;                    // Imp Rate
    }
};


#endif // __MANUFACTUREDJETPARAMETERS_H__