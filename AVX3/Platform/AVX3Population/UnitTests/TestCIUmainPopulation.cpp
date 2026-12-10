/// Basic CIUmainPopulation test
///
/// @file   TestCIUmainPopulation.cpp
/// @date   22/06/2016
///

// Includes
#include "gtest/gtest.h"

#include "AVX3Population/CIUmainPopulation.h"
#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Types::HJTypes;


class TestCIUmainPopulation : public testing::Test
{
};

TEST_F( TestCIUmainPopulation, TestWin32Defaults )
{
    // NB - this has to all be in one test, because the CIUmainPopulation is
    // static so once Initialised cannot go back to unintialised, and there is no
    // guarantee about the order in which the test run.

    // Should be uinitialised initially
    ASSERT_EQ( CIUmainPopulation::Status, ErrorNotInitialised );

    // Check get error values when accessing fields before initialisation
    ASSERT_EQ( CIUmainPopulation::MLX1Fitted, false );
    ASSERT_EQ( CIUmainPopulation::MLX2Fitted, false );
    ASSERT_EQ( CIUmainPopulation::BTN1Fitted, false );
    ASSERT_EQ( CIUmainPopulation::BTN2Fitted, false );
    ASSERT_EQ( CIUmainPopulation::BTN3Fitted, false );
    ASSERT_EQ( CIUmainPopulation::LEDDriverFitted, false );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON48VRHigh, ResistanceHigh::Error );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON48VRLow, ResistanceHigh::Error );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VRHigh, ResistanceHigh::Error );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VRLow, ResistanceHigh::Error );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VSRHigh, ResistanceHigh::Error );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VSRLow, ResistanceHigh::Error );

    // Do initialise
    CIUmainPopulation::Init();

    // Should be OK now
    ASSERT_EQ( CIUmainPopulation::Status, ErrorOK );

    ResistanceHigh simMON48VRHigh = 47000 * ResistanceHigh::ScaleMul / ResistanceHigh::ScaleDiv;
    ResistanceHigh simMON48VRLow = 2400 * ResistanceHigh::ScaleMul / ResistanceHigh::ScaleDiv;
    ResistanceHigh simMON5VRHigh = 10000 * ResistanceHigh::ScaleMul / ResistanceHigh::ScaleDiv;
    ResistanceHigh simMON5VRLow = 10000 * ResistanceHigh::ScaleMul / ResistanceHigh::ScaleDiv;
    ResistanceHigh simMON5VSRHigh = 10000 * ResistanceHigh::ScaleMul / ResistanceHigh::ScaleDiv;
    ResistanceHigh simMON5VSRLow = 10000 * ResistanceHigh::ScaleMul / ResistanceHigh::ScaleDiv;

    // Check can access calibration values and get expected simulation defaults
    ASSERT_EQ( CIUmainPopulation::MLX1Fitted, true );
    ASSERT_EQ( CIUmainPopulation::MLX2Fitted, false );
    ASSERT_EQ( CIUmainPopulation::BTN1Fitted, false );
    ASSERT_EQ( CIUmainPopulation::BTN2Fitted, false );
    ASSERT_EQ( CIUmainPopulation::BTN3Fitted, true );
    ASSERT_EQ( CIUmainPopulation::LEDDriverFitted, true );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON48VRHigh, simMON48VRHigh );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON48VRLow, simMON48VRLow );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VRHigh, simMON5VRHigh );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VRLow, simMON5VRLow );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VSRHigh, simMON5VSRHigh );
    ASSERT_EQ( (ResistanceHigh)CIUmainPopulation::MON5VSRLow, simMON5VSRLow );

}
