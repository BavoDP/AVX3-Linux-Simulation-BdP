/// Test the Cumulative Registration Update Data
///

// Includes
#include "gtest/gtest.h"

#include "AVX3NodeDataStore/CumulativeRegistrationUpdateData.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Repositories::System::AVX3Node;

class TestCumulativeRegistrationUpdateData : public testing::Test
{
};

TEST_F( TestCumulativeRegistrationUpdateData, TestCreate )
{
    CumulativeRegistrationUpdateData crud;

    ASSERT_EQ( crud.RemovedUnitsCount(), 0 );
    ASSERT_EQ( crud.RemovedUnits()[0], GUID28::None );
    ASSERT_EQ( crud.RemovedUnits()[CumulativeRegistrationUpdateData::Capacity - 1], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 0 );
    ASSERT_EQ( crud.AddedUnits()[0], GUID28::None );
    ASSERT_EQ( crud.AddedUnits()[CumulativeRegistrationUpdateData::Capacity - 1], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestSingleReplace )
{
    CumulativeRegistrationUpdateData crud;

    bool result = crud.Merge( 1, 2 );

    ASSERT_EQ( result, true );

    ASSERT_EQ( crud.RemovedUnitsCount(), 1 );
    ASSERT_EQ( crud.RemovedUnits()[0], 1 );
    ASSERT_EQ( crud.RemovedUnits()[1], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 1 );
    ASSERT_EQ( crud.AddedUnits()[0], 2 );
    ASSERT_EQ( crud.AddedUnits()[1], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestDuplicateReplace )
{
    CumulativeRegistrationUpdateData crud;

    bool result = crud.Merge( 1, 2 );

    ASSERT_EQ( result, true );

    result &= crud.Merge( 1, 2 );

    ASSERT_EQ( result, false );

    ASSERT_EQ( crud.RemovedUnitsCount(), 1 );
    ASSERT_EQ( crud.RemovedUnits()[0], 1 );
    ASSERT_EQ( crud.RemovedUnits()[1], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 1 );
    ASSERT_EQ( crud.AddedUnits()[0], 2 );
    ASSERT_EQ( crud.AddedUnits()[1], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestMergeConflict )
{
    CumulativeRegistrationUpdateData crud;

    bool result = crud.Merge( 1, 2 );

    ASSERT_EQ( result, true );

    result &= crud.Merge( 1, 4 );

    ASSERT_EQ( result, false );

    result = crud.Merge( 3, 2 );

    ASSERT_EQ( result, false );

    ASSERT_EQ( crud.RemovedUnitsCount(), 1 );
    ASSERT_EQ( crud.RemovedUnits()[0], 1 );
    ASSERT_EQ( crud.RemovedUnits()[1], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 1 );
    ASSERT_EQ( crud.AddedUnits()[0], 2 );
    ASSERT_EQ( crud.AddedUnits()[1], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestMultipleReplacements )
{
    CumulativeRegistrationUpdateData crud;

    bool result = crud.Merge( 1, 2 );
    result &= crud.Merge( 3, 4 );
    result &= crud.Merge( 5, 6 );
    result &= crud.Merge( 7, 8 );

    ASSERT_EQ( result, true );

    ASSERT_EQ( crud.RemovedUnitsCount(), 4 );
    ASSERT_EQ( crud.RemovedUnits()[0], 1 );
    ASSERT_EQ( crud.RemovedUnits()[1], 3 );
    ASSERT_EQ( crud.RemovedUnits()[2], 5 );
    ASSERT_EQ( crud.RemovedUnits()[3], 7 );
    ASSERT_EQ( crud.RemovedUnits()[4], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 4 );
    ASSERT_EQ( crud.AddedUnits()[0], 2 );
    ASSERT_EQ( crud.AddedUnits()[1], 4 );
    ASSERT_EQ( crud.AddedUnits()[2], 6 );
    ASSERT_EQ( crud.AddedUnits()[3], 8 );
    ASSERT_EQ( crud.AddedUnits()[4], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestOverflow )
{
    CumulativeRegistrationUpdateData crud;

    // Fill up to capacity

    bool result = crud.Merge( 1, 2 );
    result &= crud.Merge( 3, 4 );
    result &= crud.Merge( 5, 6 );
    result &= crud.Merge( 7, 8 );
    result &= crud.Merge( 9, 10 );
    result &= crud.Merge( 11, 12 );
    result &= crud.Merge( 13, 14 );
    result &= crud.Merge( 15, 16 );
    result &= crud.Merge( 17, 18 );
    result &= crud.Merge( 19, 20 );
    result &= crud.Merge( 21, 22 );
    result &= crud.Merge( 23, 24 );
    result &= crud.Merge( 25, 26 );
    result &= crud.Merge( 27, 28 );
    result &= crud.Merge( 29, 30 );
    result &= crud.Merge( 31, 32 );
    result &= crud.Merge( 33, 34 );
    result &= crud.Merge( 35, 36 );
    result &= crud.Merge( 37, 38 );
    result &= crud.Merge( 39, 40 );

    ASSERT_EQ( result, true );

    ASSERT_EQ( crud.RemovedUnitsCount(), 20 );
    ASSERT_EQ( crud.AddedUnitsCount(), 20 );
    ASSERT_EQ( crud.CapacityOverflowed(), false );

    // Following update(s) should fail and set the overflowed flag

    result &= crud.Merge( 41, 42 );

    ASSERT_EQ( result, false );
    ASSERT_EQ( crud.RemovedUnitsCount(), 20 );
    ASSERT_EQ( crud.AddedUnitsCount(), 20 );
    ASSERT_EQ( crud.CapacityOverflowed(), true );

    result = crud.Merge( 43, 44 );

    ASSERT_EQ( result, false );
    ASSERT_EQ( crud.RemovedUnitsCount(), 20 );
    ASSERT_EQ( crud.AddedUnitsCount(), 20 );
    ASSERT_EQ( crud.CapacityOverflowed(), true );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestPreviouslyRemovedReplacedPreviouslyAdded )
{
    CumulativeRegistrationUpdateData crud;

    // Setup with some data

    bool result = crud.Merge( 1, 2 );
    result &= crud.Merge( 3, 4 );
    result &= crud.Merge( 5, 6 );
    result &= crud.Merge( 7, 8 );

    ASSERT_EQ( result, true );

    // Replace previously added unit with a previously removed unit
    // (intentionally testing mixed unit pairs and mid and last in the list)

    result &= crud.Merge( 4, 7 );

    ASSERT_EQ( result, true );

    ASSERT_EQ( crud.RemovedUnitsCount(), 3 );
    ASSERT_EQ( crud.RemovedUnits()[0], 1 );
    ASSERT_EQ( crud.RemovedUnits()[1], 3 );
    ASSERT_EQ( crud.RemovedUnits()[2], 5 );
    ASSERT_EQ( crud.RemovedUnits()[3], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 3 );
    ASSERT_EQ( crud.AddedUnits()[0], 2 );
    ASSERT_EQ( crud.AddedUnits()[1], 6 );
    ASSERT_EQ( crud.AddedUnits()[2], 8 );
    ASSERT_EQ( crud.AddedUnits()[3], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestAddPreviouslyRemoved )
{
    CumulativeRegistrationUpdateData crud;

    // Setup with some data

    bool result = crud.Merge( 1, 2 );
    result &= crud.Merge( 3, 4 );
    result &= crud.Merge( 5, 6 );
    result &= crud.Merge( 7, 8 );

    ASSERT_EQ( result, true );

    // Replace new unit with a previously removed unit

    result &= crud.Merge( 9, 5 );

    ASSERT_EQ( result, true );

    ASSERT_EQ( crud.RemovedUnitsCount(), 4 );
    ASSERT_EQ( crud.RemovedUnits()[0], 1 );
    ASSERT_EQ( crud.RemovedUnits()[1], 3 );
    ASSERT_EQ( crud.RemovedUnits()[2], 9 );
    ASSERT_EQ( crud.RemovedUnits()[3], 7 );
    ASSERT_EQ( crud.RemovedUnits()[4], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 4 );
    ASSERT_EQ( crud.AddedUnits()[0], 2 );
    ASSERT_EQ( crud.AddedUnits()[1], 4 );
    ASSERT_EQ( crud.AddedUnits()[2], 6 );
    ASSERT_EQ( crud.AddedUnits()[3], 8 );
    ASSERT_EQ( crud.AddedUnits()[4], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestRemovePreviouslyAdded )
{
    CumulativeRegistrationUpdateData crud;

    // Setup with some data

    bool result = crud.Merge( 1, 2 );
    result &= crud.Merge( 3, 4 );
    result &= crud.Merge( 5, 6 );
    result &= crud.Merge( 7, 8 );

    ASSERT_EQ( result, true );

    // Replace previously added unit with a new unit

    result &= crud.Merge( 6, 10 );

    ASSERT_EQ( result, true );

    ASSERT_EQ( crud.RemovedUnitsCount(), 4 );
    ASSERT_EQ( crud.RemovedUnits()[0], 1 );
    ASSERT_EQ( crud.RemovedUnits()[1], 3 );
    ASSERT_EQ( crud.RemovedUnits()[2], 5 );
    ASSERT_EQ( crud.RemovedUnits()[3], 7 );
    ASSERT_EQ( crud.RemovedUnits()[4], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 4 );
    ASSERT_EQ( crud.AddedUnits()[0], 2 );
    ASSERT_EQ( crud.AddedUnits()[1], 4 );
    ASSERT_EQ( crud.AddedUnits()[2], 10 );
    ASSERT_EQ( crud.AddedUnits()[3], 8 );
    ASSERT_EQ( crud.AddedUnits()[4], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}

TEST_F( TestCumulativeRegistrationUpdateData, TestRoundTrip )
{
    // Combination of Single Replace + Add Previously Removed + Previously Removed Replaced Previously Added

    CumulativeRegistrationUpdateData crud;

    bool result = crud.Merge( 1, 3 );
    result &= crud.Merge( 2, 1 );
    result &= crud.Merge( 3, 2 );

    ASSERT_EQ( result, true );

    ASSERT_EQ( crud.RemovedUnitsCount(), 0 );
    ASSERT_EQ( crud.RemovedUnits()[0], GUID28::None );

    ASSERT_EQ( crud.AddedUnitsCount(), 0 );
    ASSERT_EQ( crud.AddedUnits()[0], GUID28::None );

    ASSERT_EQ( crud.CapacityOverflowed(), false );
}
