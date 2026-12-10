/// Test the Propulsion Control utility classes
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "JetMechanics.h"
#include "Dummies/MockPropulsionControlParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace AVX3;

class TestJetMechanics : public testing::Test
{
public:
    struct ThrottleOutputToShaftRPM
    {
        constexpr ThrottleOutputToShaftRPM( uint32_t output ) :
            ThrottleOutput( Convert::ConstantTo<PercentageUnipolar>( output ) ),
            ShaftRPM( RPM::Error )
        {}

        constexpr ThrottleOutputToShaftRPM( uint32_t output, uint32_t rpm ) :
            ThrottleOutput( Convert::ConstantTo<PercentageUnipolar>( output ) ),
            ShaftRPM( Convert::ConstantTo<RPM>( rpm ) )
        {}

        LinearThrottle ThrottleOutput;
        JetShaftRPM ShaftRPM;
    };

    static inline const ThrottleOutputToShaftRPM AllErrors[]
    {
        { 0 }, { 5 }, { 10 }, { 15 }, { 20 },
        { 25 }, { 30 }, { 35 }, { 40 }, { 45 },
        { 50 }, { 55 }, { 60 }, { 65 }, { 70 },
        { 75 }, { 80 }, { 85 }, { 90 }, { 95 },
        { 100 }
    };
};

TEST_F( TestJetMechanics, TestTorqueAtRPM )
{
    MockParameters::ImpellerRatingAt1000Param = HamJet::Data::Utilities::Convert::ConstantTo<PowerTremendouslyHighLong>( 35000 );
    EXPECT_EQ( 0, JetMechanics::JetShaftTorqueAtRPM( JetShaftRPM{ Convert::ConstantTo<RPM>( 0 ) } ) );
    EXPECT_EQ( 209, JetMechanics::JetShaftTorqueAtRPM( JetShaftRPM{ Convert::ConstantTo<RPM>( 790 ) } ) );
    EXPECT_EQ( 1337, JetMechanics::JetShaftTorqueAtRPM( JetShaftRPM{ Convert::ConstantTo<RPM>( 2000 ) }  ) );
}

TEST_F( TestJetMechanics, TestIsAtIdle )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    const auto tolerance = JetShaftRPM{ Convert::ConstantTo<RPM>( 10 ) };
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 0 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 499 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 500 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 510 ) }, tolerance ) );

    EXPECT_FALSE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 511 ) }, tolerance ) );
    EXPECT_FALSE( JetMechanics::IsAtIdle( JetShaftRPM{ RPM::NominalMaximum }, tolerance ) );
    EXPECT_FALSE( JetMechanics::IsAtIdle( JetShaftRPM{ RPM::Error }, tolerance ) );
    EXPECT_FALSE( JetMechanics::IsAtIdle( JetShaftRPM{ RPM::NotFitted }, tolerance ) );

    MockParameters::IdleRPMParam = RPM::NotFitted;
}

TEST_F( TestJetMechanics, TestIsAtIdleInvalidParameter )
{
    MockParameters::IdleRPMParam = RPM::NotFitted;
    const auto tolerance = JetShaftRPM{ Convert::ConstantTo<RPM>( 10 ) };
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 0 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 499 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 500 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 510 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ Convert::ConstantTo<RPM>( 511 ) }, tolerance ) );
    EXPECT_TRUE( JetMechanics::IsAtIdle( JetShaftRPM{ RPM::NominalMaximum }, tolerance ) );

    EXPECT_FALSE( JetMechanics::IsAtIdle( JetShaftRPM{ RPM::Error }, tolerance ) );
    EXPECT_FALSE( JetMechanics::IsAtIdle( JetShaftRPM{ RPM::NotFitted }, tolerance ) );
}

TEST_F( TestJetMechanics, TestMaximumElectricThrottlePercentage )
{
    // Happy path: 1000 is 20% of the way between 500 and 3000
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 20 ), JetMechanics::MaximumElectricThrottlePercentage().Value );
}

TEST_F( TestJetMechanics, TestMaximumElectricThrottlePercentageNoIdle )
{
    // No Idle
    MockParameters::IdleRPMParam = RPM::NotFitted;
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::MaximumElectricThrottlePercentage().Value );

}

TEST_F( TestJetMechanics, TestMaximumElectricThrottlePercentageNoMaximumElectric )
{
    // No Maximum Electric, allows full RPM
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = RPM::NotFitted;
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 100 ), JetMechanics::MaximumElectricThrottlePercentage().Value );
}

TEST_F( TestJetMechanics, TestMaximumElectricThrottlePercentageNoMaximumRPM )
{
    // No Maximum RPM
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = RPM::NotFitted;
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::MaximumElectricThrottlePercentage().Value );
}

TEST_F( TestJetMechanics, TestMaximumElectricThrottlePercentageMaximumElectricGreaterThanMaximumRPM )
{
    // Maximum Electric greater than Maximum RPM
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 3001 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::MaximumElectricThrottlePercentage().Value );
}

TEST_F( TestJetMechanics, TestMaximumElectricThrottlePercentageMaximumElectricLessThanIdleRPM )
{
    // Maximum Electric less than Idle RPM
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 499 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 2000 );
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::MaximumElectricThrottlePercentage().Value );
}

TEST_F( TestJetMechanics, TestMaximumElectricThrottlePercentageMaximumRPMLessThanIdleRPM )
{
    // Maximum RPM less than Idle RPM
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 2000 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 500 );
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::MaximumElectricThrottlePercentage().Value );
}


TEST_F( TestJetMechanics, TestDieselShaftRPM )
{
    // Happy Path:
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );

    constexpr ThrottleOutputToShaftRPM testCases[]
    {
        {  0,   500 },
        {  5,   625 },
        {  10,  750 },
        {  15,  875 },
        {  20, 1000 },
        {  25, 1125 },
        {  30, 1250 },
        {  35, 1375 },
        {  40, 1500 },
        {  45, 1625 },
        {  50, 1750 },
        {  55, 1875 },
        {  60, 2000 },
        {  65, 2125 },
        {  70, 2250 },
        {  75, 2375 },
        {  80, 2500 },
        {  85, 2625 },
        {  90, 2750 },
        {  95, 2875 },
        { 100, 3000 }
    };

    for ( const auto testCase : testCases )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToShaftRPMLinear( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestDieselShaftRPMNoIdleRPM )
{
    MockParameters::IdleRPMParam = RPM::NotFitted;
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );

    for ( const auto testCase : AllErrors )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToShaftRPMLinear( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestDieselShaftRPMNoMaximumRPM )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumRPMParam = RPM::NotFitted;

    for ( const auto testCase : AllErrors )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToShaftRPMLinear( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestDieselShaftRPMIdleGreaterThanMaximum )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 500 );

    for ( const auto testCase : AllErrors )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToShaftRPMLinear( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestThrottleOutputToElectricShaftRPM )
{
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );

    constexpr ThrottleOutputToShaftRPM testCases[]
    {
        {  0,   200 },
        {  5,   475 },
        {  10,  750 },
        {  15,  875 },
        {  20, 1000 },
        {  25, 1000 },
        {  30, 1000 },
        {  35, 1000 },
        {  40, 1000 },
        {  45, 1000 },
        {  50, 1000 },
        {  55, 1000 },
        {  60, 1000 },
        {  65, 1000 },
        {  70, 1000 },
        {  75, 1000 },
        {  80, 1000 },
        {  85, 1000 },
        {  90, 1000 },
        {  95, 1000 },
        { 100, 1000 }
    };

    for ( const auto testCase : testCases )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToElectricModeShaftRPM( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestThrottleOutputToElectricShaftRPMIdenticalDieselRPMAfterMaximumRPM )
{
    // Where the ThrottleForIdenticalDieselAndElectricRPM is after the Maximum Electric Throttle Percentage,
    // the Electric Throttle will use the Maximum Electric Throttle Percentage as the convergence point,
    // IE the same as NoDieselElectricMatch.
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 30 );

    constexpr ThrottleOutputToShaftRPM testCases[]
    {
        {  0,   200 },
        {  5,   400 },
        {  10,  600 },
        {  15,  800 },
        {  20, 1000 },
        {  25, 1000 },
        {  30, 1000 },
        {  35, 1000 },
        {  40, 1000 },
        {  45, 1000 },
        {  50, 1000 },
        {  55, 1000 },
        {  60, 1000 },
        {  65, 1000 },
        {  70, 1000 },
        {  75, 1000 },
        {  80, 1000 },
        {  85, 1000 },
        {  90, 1000 },
        {  95, 1000 },
        { 100, 1000 }
    };

    for ( const auto testCase : testCases )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToElectricModeShaftRPM( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestThrottleOutputToElectricShaftRPMNoDieselElectricMatch )
{
    // This is OK, the Maximum Electric RPM will be used.
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = PercentageUnipolar::NotFitted;

    constexpr ThrottleOutputToShaftRPM testCases[]
    {
        {  0,   200 },
        {  5,   400 },
        {  10,  600 },
        {  15,  800 },
        {  20, 1000 },
        {  25, 1000 },
        {  30, 1000 },
        {  35, 1000 },
        {  40, 1000 },
        {  45, 1000 },
        {  50, 1000 },
        {  55, 1000 },
        {  60, 1000 },
        {  65, 1000 },
        {  70, 1000 },
        {  75, 1000 },
        {  80, 1000 },
        {  85, 1000 },
        {  90, 1000 },
        {  95, 1000 },
        { 100, 1000 }
    };

    for ( const auto testCase : testCases )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToElectricModeShaftRPM( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestThrottleOutputToElectricShaftRPMNoIdleElectricRPM )
{
    // This is OK, the Standard Idle RPM will be used
    MockParameters::IdleElectricRPMParam = RPM::NotFitted;
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );

    constexpr ThrottleOutputToShaftRPM testCases[]
    {
        {  0,   500 },
        {  5,   625 },
        {  10,  750 },
        {  15,  875 },
        {  20, 1000 },
        {  25, 1000 },
        {  30, 1000 },
        {  35, 1000 },
        {  40, 1000 },
        {  45, 1000 },
        {  50, 1000 },
        {  55, 1000 },
        {  60, 1000 },
        {  65, 1000 },
        {  70, 1000 },
        {  75, 1000 },
        {  80, 1000 },
        {  85, 1000 },
        {  90, 1000 },
        {  95, 1000 },
        { 100, 1000 }
    };

    for ( const auto testCase : testCases )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToElectricModeShaftRPM( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestThrottleOutputToElectricShaftRPMNoIdleRPM )
{
    // This is not OK, with no Idle RPM we don't know what our MaximumElectricThrottlePercentage is.
    MockParameters::IdleElectricRPMParam = RPM::NotFitted;
    MockParameters::IdleRPMParam = RPM::NotFitted;
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );

    for ( const auto testCase : AllErrors )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToElectricModeShaftRPM( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestThrottleOutputToElectricShaftRPMNoMaximumElectricOnlyRPM )
{
    // This is OK, with no Maximum Electric Only RPM it will default to the MaximumRPM and treat it as though it has
    // diesel-electric parity
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = RPM::NotFitted;
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );

    constexpr ThrottleOutputToShaftRPM testCases[]
    {
        {  0,   200 },
        {  5,   475 },
        {  10,  750 },
        {  15,  875 },
        {  20, 1000 },
        {  25, 1125 },
        {  30, 1250 },
        {  35, 1375 },
        {  40, 1500 },
        {  45, 1625 },
        {  50, 1750 },
        {  55, 1875 },
        {  60, 2000 },
        {  65, 2125 },
        {  70, 2250 },
        {  75, 2375 },
        {  80, 2500 },
        {  85, 2625 },
        {  90, 2750 },
        {  95, 2875 },
        { 100, 3000 }
    };

    for ( const auto testCase : testCases )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToElectricModeShaftRPM( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestThrottleOutputToElectricShaftRPMNoMaximumRPM )
{
    // This is not OK, with no Maximum RPM we don't know what our MaximumElectricThrottlePercentage is.
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = RPM::NotFitted;
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );

    for ( const auto testCase : AllErrors )
    {
        EXPECT_EQ( testCase.ShaftRPM, JetMechanics::ThrottleOutputToElectricModeShaftRPM( testCase.ThrottleOutput ) );
    }
}

TEST_F( TestJetMechanics, TestLimitToDieselOnlyRPM )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumDieselOnlyRPMParam = Convert::ConstantTo<RPM>( 2000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );

    EXPECT_EQ( MockParameters::IdleRPMParam,
               JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{MockParameters::IdleRPMParam } ).Value );
    EXPECT_EQ( MockParameters::MaximumDieselOnlyRPMParam,
               JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ MockParameters::MaximumDieselOnlyRPMParam } ).Value );
    EXPECT_EQ( MockParameters::MaximumDieselOnlyRPMParam,
               JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ MockParameters::MaximumRPMParam } ).Value );

    // OOR Passthrough:
    EXPECT_EQ( RPM::Error, JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ RPM::Error } ).Value );
    EXPECT_EQ( RPM::NotFitted, JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ RPM::NotFitted } ).Value );
    EXPECT_EQ( RPM::Stopped, JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ RPM::Stopped } ).Value );
    EXPECT_EQ( RPM::Running, JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ RPM::Running } ).Value );

    // No Maximum Diesel RPM means no Limit:
    MockParameters::MaximumDieselOnlyRPMParam = RPM::NotFitted;

    EXPECT_EQ( MockParameters::IdleRPMParam,
               JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ MockParameters::IdleRPMParam } ).Value );
    EXPECT_EQ( Convert::ConstantTo<RPM>( 2000 ),
               JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ Convert::ConstantTo<RPM>( 2000 ) } ).Value );
    EXPECT_EQ( MockParameters::MaximumRPMParam,
               JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM{ MockParameters::MaximumRPMParam }  ).Value );
}

TEST_F( TestJetMechanics, TestShaftRPMToLinearDieselOnlyThrottle )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumDieselOnlyRPMParam = Convert::ConstantTo<RPM>( 2000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );

    // Below Idle:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 0.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ RPM::FromConstant( 30 ) } ).Value );

    // Idle:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 0.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ MockParameters::IdleRPMParam } ).Value );
    // Halfway:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 50.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ RPM::FromConstant( 1250 )  } ).Value );

    // Maximum Diesel:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 100.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ MockParameters::MaximumDieselOnlyRPMParam } ).Value );

    // Over Maximum Diesel:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 100.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ MockParameters::MaximumRPMParam } ).Value );

    // OOR Fails:
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ RPM::Error } ).Value );
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ RPM::NotFitted } ).Value );
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ RPM::Stopped } ).Value );
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ RPM::Running } ).Value );

    // No Maximum Diesel RPM means the maximum Diesel is the overall Maximum RPM:
    MockParameters::MaximumDieselOnlyRPMParam = RPM::NotFitted;

    EXPECT_EQ( PercentageUnipolar::FromConstant( 0.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ MockParameters::IdleRPMParam } ).Value );
    // 2000RPM is 60% between 500 and 3000
    EXPECT_EQ( PercentageUnipolar::FromConstant( 60.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ Convert::ConstantTo<RPM>( 2000 ) } ).Value );
    EXPECT_EQ( PercentageUnipolar::FromConstant( 100.0 ),
               JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM{ MockParameters::MaximumRPMParam } ).Value );
}

TEST_F( TestJetMechanics, TestDieselOnlyToThrottleOutputDiesel )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumDieselOnlyRPMParam = Convert::ConstantTo<RPM>( 2000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::PropulsionTypeParam = VesselPropulsionType::ParallelHybrid;

    // Idle:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 0.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 0.0 ) } ).Value );
    // Halfway to max Diesel is 1250 RPM, which is 30% of full range:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 30.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 50.0 ) } ).Value );

    // Maximum Diesel is 60% of the full range:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 60.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 100.0 ) } ).Value );

    // OOR Preserves:
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::Error } ).Value );
    EXPECT_EQ( PercentageUnipolar::NotFitted, JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::NotFitted } ).Value );

    // No Maximum Diesel RPM means the maximum Diesel is the overall Maximum RPM:
    MockParameters::MaximumDieselOnlyRPMParam = RPM::NotFitted;

    EXPECT_EQ( PercentageUnipolar::FromConstant( 0.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 0.0 ) } ).Value );
    EXPECT_EQ( PercentageUnipolar::FromConstant( 60.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 60.0 ) } ).Value );
    EXPECT_EQ( PercentageUnipolar::FromConstant( 100.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 100.0 ) } ).Value );

    MockParameters::PropulsionTypeParam = VesselPropulsionType::InternalCombustion;
    // For non-Hybrids should just plain type conversion giving the same value
    EXPECT_EQ( PercentageUnipolar::FromConstant( 30.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 30.0 ) } ).Value );
    EXPECT_EQ( PercentageUnipolar::FromConstant( 60.0 ),
               JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle{ PercentageUnipolar::FromConstant( 60.0 ) } ).Value );
}

TEST_F( TestJetMechanics, TestLinearThrottleToDieselOnlyThrottleOutput )
{
    // Scale a Throttle Output in terms of Idle->Maximum RPM to one in terms of Diesel Idle->Diesel Only
    // Maximum RPM. Note that any LinearThrottle above the Diesel Only Maximum RPM will be clamped,
    // and therefore lost in a conversion back to a plain Linear Throttle.
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumDieselOnlyRPMParam = Convert::ConstantTo<RPM>( 2000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::PropulsionTypeParam = VesselPropulsionType::ParallelHybrid;

    // Idle:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 0.0 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 0.0 ) } ).Value );
    // Halfway to the overall Maximum RPM is 1750RPM, which is 83.333... to Maximum Diesel RPM.
    // Percentage Unipolar has 5 milli% resolution, and this happens to round up while FromConstant would round down with 83.333:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 83.335 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 50.0 ) } ).Value );

    // Maximum Diesel RPM is 60% of the overall Maximum:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 100.0 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 60.0 ) } ).Value );

    // Over Maximum Diesel saturates to 100:
    EXPECT_EQ( PercentageUnipolar::FromConstant( 100.0 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 90.0 ) } ).Value );

    // Preserve OOR:
    EXPECT_EQ( PercentageUnipolar::Error, JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::Error } ).Value );
    EXPECT_EQ( PercentageUnipolar::NotFitted, JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::NotFitted } ).Value );

    // No Maximum Diesel RPM means the maximum Diesel is the overall Maximum RPM:
    MockParameters::MaximumDieselOnlyRPMParam = RPM::NotFitted;

    EXPECT_EQ( PercentageUnipolar::FromConstant( 0.0 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 0.0 ) } ).Value );
    EXPECT_EQ( PercentageUnipolar::FromConstant( 60.0 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 60.0 ) } ).Value );
    EXPECT_EQ( PercentageUnipolar::FromConstant( 100.0 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 100.0 ) } ).Value );

    MockParameters::PropulsionTypeParam = VesselPropulsionType::InternalCombustion;
    // For non-Hybrids should just plain type conversion giving the same value
    EXPECT_EQ( PercentageUnipolar::FromConstant( 83.335 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 83.335 ) } ).Value );
    EXPECT_EQ( PercentageUnipolar::FromConstant( 90.0 ),
               JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle{ PercentageUnipolar::FromConstant( 90.0 ) } ).Value );
}

TEST_F( TestJetMechanics, TestShaftRPMToDieselFeedback )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 1750 );

    EXPECT_EQ( Convert::ConstantTo<Signal>( 0 ),
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 50 ),
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 100 ),
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToDieselFeedbackNoIdleRPM )
{
    MockParameters::IdleRPMParam = RPM::NotFitted;
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 1750 );

    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToDieselFeedbackNoMaximumRPM )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumRPMParam = RPM::NotFitted;
    constexpr auto halfway = Convert::ConstantTo<RPM>( 1750 );

    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToDieselFeedbackIdleHigherThanMaximum )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 3000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 500 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 1750 );

    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToDieselFeedbackOutOfRange )
{
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ RPM::Error } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ RPM::NotFitted } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToDieselFeedbackClamping )
{
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );

    EXPECT_EQ( Convert::ConstantTo<Signal>( 0 ),
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ Convert::ConstantTo<RPM>( 200 ) } ) );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 100 ),
               JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ Convert::ConstantTo<RPM>( 3200 ) } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedback )
{
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 600 );
    const auto maximumElectricFeedback = Convert::TypeTo<Signal>( JetMechanics::MaximumElectricThrottlePercentage().Value );

    EXPECT_EQ( Convert::ConstantTo<Signal>( 0 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::IdleElectricRPMParam } ) );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 7.275 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ halfway } ) );

    // Must be identical to Diesel at Maximum Electric RPM
    // (really any point after the Throttle is past the ThrottleForIdenticalDieselAndElectricRPM)
    EXPECT_EQ( JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM{ MockParameters::MaximumElectricOnlyRPMParam } ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumElectricOnlyRPMParam } ) );

    EXPECT_EQ( maximumElectricFeedback,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumElectricOnlyRPMParam } ) );

    // Even if the shaft RPM exceeds the Electric Maximum, it will show at most the Maximum Electric Throttle Percentage
    EXPECT_EQ( maximumElectricFeedback,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedbackNoElectricIdle )
{
    // Shouldn't care, it will just fall back to IdleRPM
    MockParameters::IdleElectricRPMParam = RPM::NotFitted;
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 750 );
    const auto maximumElectricFeedback = Convert::TypeTo<Signal>( JetMechanics::MaximumElectricThrottlePercentage().Value );

    EXPECT_EQ( Convert::ConstantTo<Signal>( 0 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 10 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 20 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumElectricOnlyRPMParam } ) );
    EXPECT_EQ( maximumElectricFeedback,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedbackNoIdleRPM )
{
    // Must have Idle RPM to determine MaximumElectricThrottlePercentage, even if there is an IdleElectricRPM
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = RPM::NotFitted;
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 600 );

    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedbackNoMaximumRPM )
{
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = RPM::NotFitted;
    constexpr auto halfway = Convert::ConstantTo<RPM>( 1750 );

    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedbackNoMaximumElectricOnlyRPM )
{
    // Shouldn't care, uses the MaximumRPM
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );
    MockParameters::MaximumElectricOnlyRPMParam = RPM::NotFitted;
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 1750 );
    const auto maximumElectricFeedback = Convert::TypeTo<Signal>( JetMechanics::MaximumElectricThrottlePercentage().Value );

    EXPECT_EQ( Convert::ConstantTo<Signal>( 0 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::IdleElectricRPMParam } ) );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 50 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( maximumElectricFeedback,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedbackIdleHigherThanMaximum )
{
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 1200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 500 );
    constexpr auto halfway = Convert::ConstantTo<RPM>( 600 );

    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::IdleRPMParam } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ halfway } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ MockParameters::MaximumRPMParam } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedbackOutOfRange )
{
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ RPM::Error } ) );
    EXPECT_EQ( Signal::Error,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ RPM::NotFitted } ) );
}

TEST_F( TestJetMechanics, TestShaftRPMToElectricOnlyFeedbackClamping )
{
    MockParameters::IdleElectricRPMParam = Convert::ConstantTo<RPM>( 200 );
    MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 500 );
    MockParameters::ThrottleForIdenticalDieselAndElectricRPMParam = Convert::ConstantTo<PercentageUnipolar>( 10 );
    MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1000 );
    MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 3000 );
    const auto maximumElectricFeedback = Convert::TypeTo<Signal>( JetMechanics::MaximumElectricThrottlePercentage().Value );

    EXPECT_EQ( Convert::ConstantTo<Signal>( 0 ),
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ Convert::ConstantTo<RPM>( 100 ) } ) );
    EXPECT_EQ( maximumElectricFeedback,
               JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM{ Convert::ConstantTo<RPM>( 3200 ) } ) );
}
