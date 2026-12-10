/// Test the Manoeuvring Input
///
///

// Includes
#include "gtest/gtest.h"
#include "ManoeuvringInput.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using HamJet::RTE::Math::IsFinite;
using HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet;
using HamJet::Models::SystemModels::AVX3::NavigationControlSet;
using HamJet::Models::SystemModels::AVX3::SourceEvents;
using HamJet::Models::SystemModels::AVX3::GroupedAutoSource;

class TestManoeuvringInput : public testing::Test
{
public:
    void SetUp() override
    {
        SetMouseboatPosition( 0.0f, 0.0f, 0.0f );
        SetNavigationPosition( 0.0f, 0.0f );
    }

protected:
    ThreeAxisControlSet _mockMouseboat;
    NavigationControlSet _mockNavigation;

    void SetMouseboatPosition( float surge, float sway, float yaw )
    {
        SourceEvents dummy;
        // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
       auto* pautoSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &_mockMouseboat.SurgeInput() );
       pautoSource->Update( Convert::FloatTo<SignalBipolar>( surge ), 0, dummy );
       pautoSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &_mockMouseboat.SwayInput() );
       pautoSource->Update( Convert::FloatTo<SignalBipolar>( sway ), 0, dummy );
       pautoSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &_mockMouseboat.YawInput() );
       pautoSource->Update( Convert::FloatTo<SignalBipolar>( yaw ), 0, dummy );
    }

    void SetNavigationPosition( float velocity, float heading )
    {
        SourceEvents dummy;
        // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
        auto& modeSource = static_cast<GroupedAutoSource<ControlMode>&>( _mockNavigation.ControlModeInput() );
        modeSource.Update( ControlMode::HeadingAndVelocity, 0, dummy );

        auto& headingSource = static_cast<GroupedAutoSource<AngleDegrees>&>( _mockNavigation.HeadingInput() );
        headingSource.Update( Convert::FloatTo<AngleDegrees>( heading ), 0, dummy );
        auto& velocitySource = static_cast<GroupedAutoSource<VelocityBipolar>&>( _mockNavigation.VelocityInput() );
        velocitySource.Update( Convert::FloatTo<VelocityBipolar>( velocity ), 0, dummy );

        auto& rotSource = static_cast<GroupedAutoSource<AngularVelocity>&>( _mockNavigation.RateOfTurnLimitInput() );
        rotSource.Update( Convert::FloatTo<AngularVelocity>( 0.0f ), 0, dummy );

        auto* pthrustSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &_mockNavigation.SurgeThrustInput() );
        pthrustSource->Update( SignalBipolar::NotFitted, 0, dummy );
        pthrustSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &_mockNavigation.YawThrustInput() );
        pthrustSource->Update( SignalBipolar::NotFitted, 0, dummy );
    }
};


TEST_F( TestManoeuvringInput, TestInitialState )
{
    ManoeuvringInput input;

    EXPECT_EQ( false, input.IsValid() );
    EXPECT_FALSE( IsFinite( input.Surge() ) );
    EXPECT_FALSE( IsFinite( input.Sway() ) );
    EXPECT_FALSE( IsFinite( input.Yaw() ) );
    EXPECT_EQ( AngleDegrees::NotFitted, input.Heading() );
}

TEST_F( TestManoeuvringInput, TestUpdate )
{
    ManoeuvringInput input;
    input.Update( &_mockMouseboat );

    EXPECT_EQ( true, input.IsValid() );
    EXPECT_EQ( 0.0f, input.Surge() );
    EXPECT_EQ( 0.0f, input.Sway() );
    EXPECT_EQ( 0.0f, input.Yaw() );
    EXPECT_EQ( AngleDegrees::NotFitted, input.Heading() );
}

TEST_F( TestManoeuvringInput, TestUpdateFromNavigation )
{
    ManoeuvringInput input;
    input.Update( &_mockNavigation, ControlMode::HeadingAndVelocity );

    EXPECT_EQ( true, input.IsValid() );
    EXPECT_EQ( 0.0f, input.Surge() );
    EXPECT_EQ( 0.0f, input.Sway() );
    EXPECT_EQ( 0.0f, input.Yaw() );
    EXPECT_EQ( AngleDegrees::NominalMinimum, input.Heading() );
}

TEST_F( TestManoeuvringInput, TestHold )
{
    ManoeuvringInput input;
    SetMouseboatPosition( 100.0f, 100.0f, 100.0f );
    input.Update( &_mockMouseboat );

    EXPECT_EQ( true, input.IsValid() );
    EXPECT_EQ( 1.0f, input.Surge() );
    EXPECT_EQ( 1.0f, input.Sway() );
    EXPECT_EQ( 1.0f, input.Yaw() );

    input.SetHold( true );

    SetMouseboatPosition( 0.0f, 0.0f, 0.0f );
    input.Update( &_mockMouseboat );

    EXPECT_EQ( true, input.IsValid() );
    EXPECT_EQ( 1.0f, input.Surge() );
    EXPECT_EQ( 1.0f, input.Sway() );
    EXPECT_EQ( 1.0f, input.Yaw() );
}

TEST_F( TestManoeuvringInput, TestInvalid )
{
    ManoeuvringInput input;
    SetMouseboatPosition( 1000, -1000, 5 );
    input.Update( &_mockMouseboat );

    EXPECT_EQ( false, input.IsValid() );
    EXPECT_FALSE( IsFinite( input.Surge() ) );
    EXPECT_FALSE( IsFinite( input.Sway() ) );
    EXPECT_FALSE( IsFinite( input.Yaw() ) );
    EXPECT_EQ( AngleDegrees::NotFitted, input.Heading() );

    input.SetHold( true );
    input.Update( &_mockMouseboat );

    EXPECT_EQ( false, input.IsValid() );
    EXPECT_FALSE( IsFinite( input.Surge() ) );
    EXPECT_FALSE( IsFinite( input.Sway() ) );
    EXPECT_FALSE( IsFinite( input.Yaw() ) );

    // Holds to the first valid values
    SetMouseboatPosition( 100.0f, 100.0f, 100.0f );
    input.Update( &_mockMouseboat );

    EXPECT_EQ( true, input.IsValid() );
    EXPECT_EQ( 1.0f, input.Surge() );
    EXPECT_EQ( 1.0f, input.Sway() );
    EXPECT_EQ( 1.0f, input.Yaw() );
}
