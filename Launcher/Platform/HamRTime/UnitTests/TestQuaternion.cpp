/// Tests the Quaternion implementation.
///
/// @file   TestQuaternion.cpp
/// @date   18/07/2018
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Math/Math.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Math;

class TestQuaternion : public testing::Test
{
protected:
    float _Tolerance = 0.00001f;
};

TEST_F( TestQuaternion, TestMultiplicationIdentity )
{
    // Their product of identity and identity should also be identity
    Quaternion identity{ 1, 0, 0, 0};
    Quaternion q1 = identity * identity;

    ASSERT_EQ( q1, identity );
}

TEST_F( TestQuaternion, TestMultiplicationFullCircle )
{
    Quaternion identity{ 1, 0, 0, 0};
    Quaternion minusIdentity{ -1, 0, 0, 0};

    // q1 gives a 180 degree rotation about X
    // q1 * q1 gives -identity (because of the way quaternions work)
    // q1 * q1 * q1 * q1 gives identity
    Quaternion q1{ 0, 1, 0, 0};

    ASSERT_EQ( q1*q1, minusIdentity );
    ASSERT_EQ( q1*q1*q1*q1, identity );
}

TEST_F( TestQuaternion, TestMultiplicationGeneral )
{
    // Test multiplying together some sample quaternions.
    // The expected results were generated using the calculator
    // at https://www.vcalc.com/wiki/KurtHeckman/Quaternion+Calculator+Collection
    // with a few of the results manually verified.

    Quaternion q1{ 0.5, -0.5, 0.5, 0.5};
    Quaternion q2{ 0.5, 0.5, 0.5, -0.5};
    Quaternion q12Expected{ 0.5, -0.5, 0.5, -0.5};
    Quaternion q21Expected{ 0.5, 0.5, 0.5, 0.5};
    ASSERT_EQ( q1*q2, q12Expected );

    q1 = {0.7071f, 0.0f, 0.7071f, 0.0f};
    q2 = {0.0f, 0.0f, 0.0f, 1.0f};
    q12Expected = {0.0f, 0.7071f, 0.0f, 0.7071f};
    q21Expected = {0.0f, -0.7071f, 0.0f, 0.7071f};
    ASSERT_EQ( q1*q2, q12Expected );
    ASSERT_EQ( q2*q1, q21Expected );

    q1 = {0.0f, 0.7071f, 0.0f, 0.7071f};
    q2 = {0.7071f, 0.0f, 0.7071f, 0.0f};
    q12Expected = {0.0f, 0.0f, 0.0f, 0.999980748f };
    q21Expected = {0.0f, 0.999980748f, 0.0f,  0.0f };
    ASSERT_EQ( q1*q2, q12Expected );
    ASSERT_EQ( q2*q1, q21Expected );

    q1 = { 0.5f, 0.5f, 0.5f, -0.5f };
    q2 = { 0.0f, 0.0f, 0.0f, 1.0f};
    q12Expected = { 0.5f, 0.5, -0.5f, 0.5f };
    q21Expected = { 0.5f, -0.5f, 0.5f, 0.5f };
    ASSERT_EQ( q1*q2, q12Expected );
    ASSERT_EQ( q2*q1, q21Expected );

    q1 = { 0.5, 0.5f, 0.5f, -0.5f};
    q2 = {0.7071f, 0.0f, 0.7071f, 0.0f};
    q12Expected = { 0, 0.7071f, 0.7071f, 0 };
    q21Expected = { 0, 0, 0.7071f, -0.7071f };
    ASSERT_EQ( q1*q2, q12Expected );
    ASSERT_EQ( q2*q1, q21Expected );
}

TEST_F( TestQuaternion, TestInverse )
{
    Quaternion identity{ 1, 0, 0, 0};

    Quaternion q1{ 1, 2, 3, 4};
    Quaternion q1Inverse{ 1.0f/30, -2.0f/30, -3.0f/30, -4.0f/30};
    ASSERT_TRUE( Quaternion::Equals( q1.Inverse(), q1Inverse, _Tolerance ) );
    ASSERT_TRUE( Quaternion::Equals( q1.Inverse().Inverse(), q1, _Tolerance ) );

    ASSERT_TRUE( Quaternion::Equals( q1.Inverse() * q1, identity, _Tolerance ) );
    ASSERT_TRUE( Quaternion::Equals( q1 * q1.Inverse(), identity, _Tolerance ) );

    Quaternion q2{ 0.5, 0.5, -0.5, 0.5};
    Quaternion q2Inverse{ 0.5, -0.5, 0.5, -0.5};
    ASSERT_TRUE( Quaternion::Equals( q2.Inverse(), q2Inverse, _Tolerance ) );
    ASSERT_TRUE( Quaternion::Equals( q2.Inverse().Inverse(), q2, _Tolerance ) );

    ASSERT_TRUE( Quaternion::Equals( q2.Inverse() * q2, identity, _Tolerance ) );
    ASSERT_TRUE( Quaternion::Equals( q2 * q2.Inverse(), identity, _Tolerance ) );
}

