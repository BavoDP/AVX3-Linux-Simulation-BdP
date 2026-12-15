/// Test the Source class.
///

// Includes
#include "gtest/gtest.h"
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Physical/Units/BackupInputUnit.h"
#include "AVX3Types/Types.h"

#include "AVX3SystemModel/Layout/Source/ManualSource.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


// Local Functions
class TestSource : public testing::Test
{
public:
    static const uint32_t Timeout = 3000;
    using BoolAutoSource = AutoSource<bool>;
    using BoolManualSource = ManualSource<bool>;
    using DiscreteAutoSource = AutoSource<Discrete>;
};


// Unit Tests

TEST_F( TestSource, TestConstruction )
{
    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout, Timeout / 10 );
    BoolManualSource testManualSource( AVX3Types::DiagnosticCode::None, Timeout );

    EXPECT_FALSE( testSource.Latched().has_value() );
    EXPECT_EQ( testSource.ID(), HJTypes::DiagnosticCode::None );
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverFunctional );
    EXPECT_EQ( testSource.Failure(), HJTypes::FailureCode::NeverFunctionalFailure );
    EXPECT_TRUE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    EXPECT_FALSE( testManualSource.Latched().has_value() );
    EXPECT_EQ( testManualSource.ID(), HJTypes::DiagnosticCode::None );
    EXPECT_EQ( testManualSource.Status(), SourceStatus::NeverFunctional );
    EXPECT_EQ( testManualSource.Failure(), FailureCode::NeverFunctionalFailure );
    EXPECT_TRUE( testManualSource.IsDysfunctional() );
    EXPECT_FALSE( testManualSource.LostRedundancy() );
    EXPECT_FALSE( testManualSource.LostFunctionality() );
}

TEST_F( TestSource, TestUpdate )
{
    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout, Timeout / 10 );

    SourceEvents eventFlags;

    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    // Update from source 1, this will cause it to latch to 0
    // DON'T use identifier 0 as this is the 'LocalIdentifier'
    testSource.Update( true, 1, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from source 2, this will cause it to assign 1 as deputy
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 2, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::OK );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from 2 again, this will cause it to update deputy
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 2, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    // Update from 1 again, this will cause it to update latched
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 1, eventFlags );
    EXPECT_FALSE( testSource.Latched().value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );

    // Only support 2 sources (presently)
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 3, eventFlags );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
}

TEST_F( TestSource, TestExpiry )
{
    // We repeat this full set of test 5 times as that reliably exposed a bug in the initialisation of Potential Sources
    for ( uint32_t i = 0; i < 5; i++ )
    {
        BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout );

        SourceEvents eventFlags;
        // Call this before Update to ensure that the Update is always associated with
        // the current Tick (not the next Tick), as otherwise test results depend on the tick count
        // and thus the test order.
        // See http://hamctl-reviewboard/reviews/r/4627
        AVX3PotentialSourceData::RecordTimeOfModelTick();
        testSource.Update( true, 1, eventFlags );

        {
            const auto latched = testSource.Latched();
            ASSERT_TRUE( latched.has_value() );
            EXPECT_TRUE( latched.value() );
        }

        EXPECT_TRUE( eventFlags.DeputySourceExpired );
        EXPECT_FALSE( eventFlags.DeputySourceUpdated );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
        EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
        EXPECT_FALSE( testSource.IsDysfunctional() );
        EXPECT_FALSE( testSource.LostRedundancy() );
        EXPECT_FALSE( testSource.LostFunctionality() );

        // The first tick won't expire the Latched Potential Source as no time has passed
        // There is no Deputy so it will be "expired"
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );

        EXPECT_TRUE( eventFlags.DeputySourceExpired );
        EXPECT_FALSE( eventFlags.DeputySourceUpdated );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

        const uint32_t expiryTicks = 3000 / ModelTickPeriod - 1;
        for ( uint32_t i = 0; i < expiryTicks; i++ )
        {
            eventFlags = SourceEvents();
            testSource.Tick( eventFlags );
            EXPECT_FALSE( eventFlags.LatchedSourceExpired );
            EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
        }
        // once more!
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_TRUE( eventFlags.LatchedSourceExpired );
        EXPECT_EQ( testSource.Status(), SourceStatus::LostFunctionality );
        EXPECT_TRUE( testSource.IsDysfunctional() );
        EXPECT_FALSE( testSource.LostRedundancy() );
        EXPECT_TRUE( testSource.LostFunctionality() );

        // source 2 to the rescue
        eventFlags = SourceEvents();
        AVX3PotentialSourceData::RecordTimeOfModelTick();
        testSource.Update( true, 2, eventFlags );

        {
            const auto latched = testSource.Latched();
            ASSERT_TRUE( latched.has_value() );
            EXPECT_TRUE( latched.value() );
        }

        EXPECT_TRUE( eventFlags.DeputySourceExpired );
        EXPECT_FALSE( eventFlags.DeputySourceUpdated );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
        EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );

        /// Some time passes then source 1 comes back!
        testSource.Tick( eventFlags );
        testSource.Tick( eventFlags );
        eventFlags = SourceEvents();
        AVX3PotentialSourceData::RecordTimeOfModelTick();
        testSource.Update( false, 1, eventFlags );

        {
            const auto latched = testSource.Latched();
            ASSERT_TRUE( latched.has_value() );
            EXPECT_TRUE( latched.value() );
        }

        EXPECT_FALSE( eventFlags.DeputySourceExpired );
        EXPECT_TRUE( eventFlags.DeputySourceUpdated );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
        EXPECT_EQ( testSource.Status(), SourceStatus::OK );
        EXPECT_FALSE( testSource.IsDysfunctional() );
        EXPECT_FALSE( testSource.LostRedundancy() );
        EXPECT_FALSE( testSource.LostFunctionality() );

        for ( uint32_t i = 0; i < expiryTicks - 1; i++ )
        {
            eventFlags = SourceEvents();
            testSource.Tick( eventFlags );
            EXPECT_FALSE( eventFlags.LatchedSourceExpired );
            {
                const auto latched = testSource.Latched();
                ASSERT_TRUE( latched.has_value() );
                EXPECT_TRUE( latched.value() );
            }
            EXPECT_EQ( testSource.Status(), SourceStatus::OK );
        }
        // Once more and we'll switch back to source 0!
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        {
            const auto latched = testSource.Latched();
            ASSERT_TRUE( latched.has_value() );
            EXPECT_FALSE( latched.value() );
        }
        EXPECT_EQ( testSource.Status(), SourceStatus::LostRedundancy );
        EXPECT_FALSE( testSource.IsDysfunctional() );
        EXPECT_TRUE( testSource.LostRedundancy() );
        EXPECT_FALSE( testSource.LostFunctionality() );

        // Twice more and we'll lose our source altogether!
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_EQ( testSource.Status(), SourceStatus::LostRedundancy );

        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_TRUE( eventFlags.LatchedSourceExpired );
        EXPECT_EQ( testSource.Status(), SourceStatus::LostFunctionality );
        EXPECT_TRUE( testSource.IsDysfunctional() );
        EXPECT_FALSE( testSource.LostRedundancy() );
        EXPECT_TRUE( testSource.LostFunctionality() );
    }
}

TEST_F( TestSource, TestDeputyExpiry )
{
    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout, Timeout / 10 );

    SourceEvents eventFlags;
    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 1, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 2, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    // The first tick won't expire it as no time has passed
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    const uint32_t expiryTicks = 3000 / ModelTickPeriod - 1;
    for ( uint32_t i = 0; i < expiryTicks; i++ )
    {
        // Continuously update source 1 so it won't expire
        SourceEvents eventFlags;
        AVX3PotentialSourceData::RecordTimeOfModelTick();
        testSource.Update( true, 1, eventFlags );
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_FALSE( eventFlags.DeputySourceExpired );
    }
    // once more!
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceExpired );
}

TEST_F( TestSource, TestSimultaneousExpiry )
{
    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout );

    SourceEvents eventFlags;
    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 1, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 2, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    // The first tick won't expire it as no time has passed
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    const uint32_t expiryTicks = 3000 / ModelTickPeriod - 1;
    for ( uint32_t i = 0; i < expiryTicks; i++ )
    {
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_FALSE( eventFlags.DeputySourceExpired );
    }
    // once more!
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    EXPECT_TRUE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceExpired );
}

TEST_F( TestSource, TestInvalidUpdates )
{
    DiscreteAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout );

    // Initial value Invalid ( -> Latched)
    SourceEvents eventFlags;
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( Discrete::Error, 1, eventFlags );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_TRUE( eventFlags.LatchedSourceInvalidated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( testSource.Latched().has_value() );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostFunctionality );
}

TEST_F( TestSource, TestDisableEnable )
{
    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout );

    // Create a Latched value
    SourceEvents eventFlags;
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 1, eventFlags );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_TRUE( testSource.Latched().value() );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );

    // Create a Deputy value
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 2, eventFlags );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_TRUE( testSource.Latched().value() );

    // The first tick won't expire it as no time has passed
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    // Disable our source
    testSource.SetEnabled( false );
    EXPECT_EQ( testSource.Status(), SourceStatus::Disabled );

    // Try an update
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 1, eventFlags );
    // Nothing should have updated
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    // Still Disabled?
    EXPECT_EQ( testSource.Status(), SourceStatus::Disabled );

    // Re-enable our source
    testSource.SetEnabled( true );

    // Re-enabled sources should be 'NeverFuctional'
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverFunctional );

    // Try an update
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 2, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );
}

TEST_F( TestSource, TestUpdateMuxAware )
{
    // This test used the 'Mux Aware' version of Update() to ensure there are no regressions
    // from the non-MuxAware version

    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout, Timeout / 10 );

    SourceEvents eventFlags;

    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    // Update from source 1, this will cause it to latch to 0
    // DON'T use identifier 0 as this is the 'LocalIdentifier'
    testSource.Update( true, 1, false, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from source 2, this will cause it to assign 1 as deputy
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 2, false, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::OK );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from 2 again, this will cause it to update deputy
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 2, false, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    // Update from 1 again, this will cause it to update latched
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 1, true, eventFlags );
    EXPECT_FALSE( testSource.Latched().value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );

    // Only support 2 sources (presently)
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 3, false, eventFlags );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
}

TEST_F( TestSource, TestExpiryMuxAware )
{
    // This test used the 'Mux Aware' version of Update() to ensure there are no regressions
    // from the non-MuxAware version

    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout );

    SourceEvents eventFlags;
    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 1, true, eventFlags );

    {
        const auto latched = testSource.Latched();
        ASSERT_TRUE( latched.has_value() );
        EXPECT_TRUE( latched.value() );
    }

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // The first tick won't expire the Latched Potential Source as no time has passed
    // There is no Deputy so it will be "expired"
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    const uint32_t expiryTicks = 3000 / ModelTickPeriod - 1;
    for ( uint32_t i = 0; i < expiryTicks; i++ )
    {
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
    }
    // once more!
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    EXPECT_TRUE( eventFlags.LatchedSourceExpired );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostFunctionality );
    EXPECT_TRUE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_TRUE( testSource.LostFunctionality() );

    // source 2 to the rescue
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 2, false, eventFlags );

    {
        const auto latched = testSource.Latched();
        ASSERT_TRUE( latched.has_value() );
        EXPECT_TRUE( latched.value() );
    }

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );

    /// Some time passes then source 1 comes back!
    testSource.Tick( eventFlags );
    testSource.Tick( eventFlags );
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 1, true, eventFlags );

    {
        const auto latched = testSource.Latched();
        ASSERT_TRUE( latched.has_value() );
        EXPECT_TRUE( latched.value() );
    }

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::OK );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    for ( uint32_t i = 0; i < expiryTicks - 1; i++ )
    {
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        {
            const auto latched = testSource.Latched();
            ASSERT_TRUE( latched.has_value() );
            EXPECT_TRUE( latched.value() );
        }
        EXPECT_EQ( testSource.Status(), SourceStatus::OK );
    }
    // Once more and we'll switch back to source 0!
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    {
        const auto latched = testSource.Latched();
        ASSERT_TRUE( latched.has_value() );
        EXPECT_FALSE( latched.value() );
    }
    EXPECT_EQ( testSource.Status(), SourceStatus::LostRedundancy );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_TRUE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Twice more and we'll lose our source altogether!
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostRedundancy );

    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    EXPECT_TRUE( eventFlags.LatchedSourceExpired );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostFunctionality );
    EXPECT_TRUE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_TRUE( testSource.LostFunctionality() );

}

TEST_F( TestSource, TestDeputyExpiryMuxAware )
{
    // This test used the 'Mux Aware' version of Update() to ensure there are no regressions
    // from the non-MuxAware version

    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout, Timeout / 10 );

    SourceEvents eventFlags;
    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 1, true, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 2, false, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    // The first tick won't expire it as no time has passed
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    const uint32_t expiryTicks = 3000 / ModelTickPeriod - 1;
    for ( uint32_t i = 0; i < expiryTicks; i++ )
    {
        // Continuously update source 1 so it won't expire
        SourceEvents eventFlags;
        AVX3PotentialSourceData::RecordTimeOfModelTick();
        testSource.Update( true, 1, true, eventFlags );
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_FALSE( eventFlags.DeputySourceExpired );
    }
    // once more!
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceExpired );
}

TEST_F( TestSource, TestSimultaneousExpiryMuxAware )
{
    // This test used the 'Mux Aware' version of Update() to ensure there are no regressions
    // from the non-MuxAware version

    BoolAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout );

    SourceEvents eventFlags;
    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( true, 1, true, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( false, 2, false, eventFlags );
    EXPECT_TRUE( testSource.Latched().value() );

    // The first tick won't expire it as no time has passed
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );

    const uint32_t expiryTicks = 3000 / ModelTickPeriod - 1;
    for ( uint32_t i = 0; i < expiryTicks; i++ )
    {
        eventFlags = SourceEvents();
        testSource.Tick( eventFlags );
        EXPECT_FALSE( eventFlags.LatchedSourceExpired );
        EXPECT_FALSE( eventFlags.DeputySourceExpired );
    }
    // once more!
    eventFlags = SourceEvents();
    testSource.Tick( eventFlags );
    EXPECT_TRUE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceExpired );
}

TEST_F( TestSource, TestInvalidUpdatesMuxAware )
{
    // This test used the 'Mux Aware' version of Update() to ensure there are no regressions
    // from the non-MuxAware version

    DiscreteAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout );

    // Initial value Invalid ( -> Latched)
    SourceEvents eventFlags;
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( Discrete::Error, 1, true, eventFlags );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_TRUE( eventFlags.LatchedSourceInvalidated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( testSource.Latched().has_value() );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostFunctionality );
}

TEST_F( TestSource, TestMuxFollowing )
{
    // This test used the 'Mux Aware' version of Update() to test the latch source follows
    // the Mux as much as possible (i.e. only uses the non-mux holding value when the
    // mux-holding value is invalid)
    //
    // Test that latched source follows the mux when both networks values are valid

    DiscreteAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout, Timeout / 10 );

    SourceEvents eventFlags;

    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    // Update from source 1, mux holder
    testSource.Update( Discrete::On, 1, true, eventFlags );
    EXPECT_EQ( testSource.Latched().value(), Discrete::On );

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from source 2, mux non-holder
    eventFlags = SourceEvents();
    testSource.Update( Discrete::Off, 2, false, eventFlags );
    EXPECT_EQ( testSource.Latched().value(), Discrete::On );
    EXPECT_EQ( testSource.Deputy().value(), Discrete::Off );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::OK );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from source 2, new mux holder
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( Discrete::Off, 2, true, eventFlags );
    EXPECT_EQ( testSource.Latched().value(), Discrete::Off );
    EXPECT_EQ( testSource.Deputy().value(), Discrete::On );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::OK );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from 2 again, lost mux
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( Discrete::Off, 2, false, eventFlags );
    EXPECT_EQ( testSource.Latched().value(), Discrete::On );
    EXPECT_EQ( testSource.Deputy().value(), Discrete::Off );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
}

TEST_F( TestSource, TestMuxNonFollowing )
{
    // This test used the 'Mux Aware' version of Update() to test the latch source follows
    // the Mux as much as possible (i.e. only uses the non-mux holding value when the
    // mux-holding value is invalid)
    //
    // Test that latched source _doesn't_ follow the mux when the mux holder's value
    // goes Invalid(Error) whilst the non-mux-holder's value is value:

    DiscreteAutoSource testSource( AVX3Types::DiagnosticCode::None, Timeout, Timeout / 10 );

    SourceEvents eventFlags;

    // Call this before Update to ensure that the Update is always associated with
    // the current Tick (not the next Tick), as otherwise test results depend on the tick count
    // and thus the test order.
    // See http://hamctl-reviewboard/reviews/r/4627
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    // Update from source 1, mux holder
    testSource.Update( Discrete::On, 1, true, eventFlags );
    EXPECT_EQ( testSource.Latched().value(), Discrete::On );

    EXPECT_TRUE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::NeverRedundant );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from source 2, mux non-holder
    eventFlags = SourceEvents();
    testSource.Update( Discrete::Off, 2, false, eventFlags );
    EXPECT_EQ( testSource.Latched().value(), Discrete::On );
    EXPECT_EQ( testSource.Deputy().value(), Discrete::Off );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_FALSE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::OK );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from source 1, mux holder, but invalid (Switch latched and deputy)
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( Discrete::Error, 1, true, eventFlags );
    EXPECT_EQ( testSource.Latched().value(), Discrete::Off );
    EXPECT_FALSE( testSource.Deputy().has_value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostRedundancy );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_TRUE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );

    // Update from source 2, not the mux holder, but also invalid (LostFunctionality)
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( Discrete::Error, 2, false, eventFlags );
    EXPECT_FALSE( testSource.Latched().has_value() );
    EXPECT_FALSE( testSource.Deputy().has_value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_FALSE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostFunctionality );
    EXPECT_TRUE( testSource.IsDysfunctional() );
    EXPECT_FALSE( testSource.LostRedundancy() );
    EXPECT_TRUE( testSource.LostFunctionality() );

    // Update from source 1, not the mux holder, but should latch
    eventFlags = SourceEvents();
    AVX3PotentialSourceData::RecordTimeOfModelTick();
    testSource.Update( Discrete::On, 1, false, eventFlags );
    EXPECT_TRUE( testSource.Latched().has_value() );
    EXPECT_EQ( testSource.Latched().value(), Discrete::On );
    EXPECT_FALSE( testSource.Deputy().has_value() );

    EXPECT_FALSE( eventFlags.DeputySourceExpired );
    EXPECT_TRUE( eventFlags.DeputySourceUpdated );
    EXPECT_FALSE( eventFlags.LatchedSourceExpired );
    EXPECT_TRUE( eventFlags.LatchedSourceUpdated );
    EXPECT_EQ( testSource.Status(), SourceStatus::LostRedundancy );
    EXPECT_FALSE( testSource.IsDysfunctional() );
    EXPECT_TRUE( testSource.LostRedundancy() );
    EXPECT_FALSE( testSource.LostFunctionality() );
}
