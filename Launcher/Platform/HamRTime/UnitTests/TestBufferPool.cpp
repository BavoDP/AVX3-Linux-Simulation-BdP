///
/// Test the Buffer Pool
///
/// @file   TestBufferPool.cpp
/// @date   11/09/2015
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/Buffer.h"
#include "HamRTime/Collections/BufferQueue.h"
#include "HamRTime/Collections/BufferPool.h"

#include <stdio.h>

using namespace HamJet::RTE::Collections;

class TestBufferPool : public testing::Test
{
public:
    void SetUp() override
    {
        _pitemPool = new TestItemPool();
        for ( uint32_t i = 0; i < ItemPoolCapacity; i++ )
        {
            _pitemPool->_pitems[i].Value = i + 1;
        }

        _pitemPoolN = new TestItemPoolN();
        for ( uint32_t i = 0; i < ItemPoolCapacity; i++ )
        {
            _pitemPoolN->_pitems[i].Value = i + 1;
        }
    }

protected:
    static const uint32_t ItemPoolCapacity = 10;

    struct TestItem : public Buffer
    {
        uint8_t Value;
    };

    class TestItemPool : public BufferPool<TestItem>
    {
    public:
        TestItemPool()
            : BufferPool<TestItem>( ItemPoolCapacity )
        {}
    };

    

    class TestItemPoolN : public BufferPoolN<TestItem, ItemPoolCapacity>
    {
    public:
        TestItemPoolN()
            : BufferPoolN<TestItem, ItemPoolCapacity>()
        {}
    };

    TestItemPool* _pitemPool;
    TestItemPoolN* _pitemPoolN;
};

TEST_F( TestBufferPool, TestBufferPoolConstruction )
{
    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 0 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 0 );
}

TEST_F( TestBufferPool, TestClaim )
{
    TestItem* item = _pitemPool->Claim();

    ASSERT_TRUE( item != nullptr );
    ASSERT_EQ( item->ReferenceCount(), 1 );
    ASSERT_EQ( item->Value, 1 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 1 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 1 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 1 );
}

TEST_F( TestBufferPool, TestClaimTwo )
{
    TestItem* item1 = _pitemPool->Claim();
    TestItem* item2 = _pitemPool->Claim();

    ASSERT_TRUE( item1 != nullptr );
    ASSERT_EQ( item1->ReferenceCount(), 1 );
    ASSERT_EQ( item1->Value, 1 );

    ASSERT_TRUE( item2 != nullptr );
    ASSERT_EQ( item2->ReferenceCount(), 1 );
    ASSERT_EQ( item2->Value, 2 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 2 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 2 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 2 );
}

TEST_F( TestBufferPool, TestClaimAll )
{
    TestItem* claimedItems[ItemPoolCapacity + 1];
    for ( uint32_t i = 0; i < ItemPoolCapacity; i++ )
    {
        claimedItems[i] = _pitemPool->Claim();
    }

    for ( uint32_t i = 0; i < ItemPoolCapacity; i++ )
    {
        ASSERT_TRUE( claimedItems[i] != nullptr );
        if ( claimedItems[i] != nullptr )
        {
            ASSERT_EQ( claimedItems[i]->ReferenceCount(), 1 );
            ASSERT_EQ( claimedItems[i]->Value, i + 1 );
        }
    }

    ASSERT_EQ( _pitemPool->Count(), 0 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), ItemPoolCapacity );
}

TEST_F( TestBufferPool, TestClaimMoreThanAll )
{
    TestItem* claimedItems[ItemPoolCapacity + 1];
    for ( uint32_t i = 0; i < ItemPoolCapacity; i++ )
    {
        claimedItems[i] = _pitemPool->Claim();
    }
    claimedItems[ItemPoolCapacity] = _pitemPool->Claim();

    for ( uint32_t i = 0; i < ItemPoolCapacity; i++ )
    {
        ASSERT_TRUE( claimedItems[i] != nullptr );
        if ( claimedItems[i] != nullptr )
        {
            ASSERT_EQ( claimedItems[i]->ReferenceCount(), 1 );
            ASSERT_EQ( claimedItems[i]->Value, i + 1 );
        }
    }
    ASSERT_EQ( claimedItems[ItemPoolCapacity], nullptr );

    ASSERT_EQ( _pitemPool->Count(), 0 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), ItemPoolCapacity );
}

TEST_F( TestBufferPool, TestReleaseClaim )
{
    TestItem* item = _pitemPool->Claim();

    item->ReleaseClaim();

    ASSERT_EQ( item->ReferenceCount(), 0 );
    ASSERT_EQ( item->Value, 1 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 0 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 1 );
}

TEST_F( TestBufferPool, TestReleaseClaimTwice )
{
    TestItem* item = _pitemPool->Claim();

    item->ReleaseClaim();
    item->ReleaseClaim();

    ASSERT_EQ( item->ReferenceCount(), 0 );
    ASSERT_EQ( item->Value, 1 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 0 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 1 );
}

TEST_F( TestBufferPool, TestClaimAndReleaseClaimSequence )
{
    TestItem* item = _pitemPool->Claim();

    item->ReleaseClaim();

    ASSERT_EQ( item->ReferenceCount(), 0 );
    ASSERT_EQ( item->Value, 1 );

    item = _pitemPool->Claim();

    item->ReleaseClaim();

    ASSERT_EQ( item->ReferenceCount(), 0 );
    ASSERT_EQ( item->Value, 2 );

    item = _pitemPool->Claim();

    item->ReleaseClaim();

    ASSERT_EQ( item->ReferenceCount(), 0 );
    ASSERT_EQ( item->Value, 3 );

    item = _pitemPool->Claim();

    item->ReleaseClaim();

    ASSERT_EQ( item->ReferenceCount(), 0 );
    ASSERT_EQ( item->Value, 4 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 0 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 1 );
}

TEST_F( TestBufferPool, TestClaimAndReleaseClaimSequenceWithCleanup )
{
    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity );

    TestItem* item1 = _pitemPool->Claim();
    TestItem* item2 = _pitemPool->Claim();

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 2 );

    item1->ReleaseClaim();

    ASSERT_EQ( item1->ReferenceCount(), 0 );
    ASSERT_EQ( item1->Value, 1 );
    ASSERT_EQ( item2->ReferenceCount(), 1 );
    ASSERT_EQ( item2->Value, 2 );

    item1 = _pitemPool->Claim();

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 2 );

    item2->ReleaseClaim();

    ASSERT_EQ( item1->ReferenceCount(), 1 );
    ASSERT_EQ( item1->Value, 3 );
    ASSERT_EQ( item2->ReferenceCount(), 0 );
    ASSERT_EQ( item2->Value, 2 );

    item1->RegisterClaim();

    TestItem* item3 = _pitemPool->Claim();

    item2 = _pitemPool->Claim();

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 3 );

    item2->RegisterClaim();

    ASSERT_EQ( item1->ReferenceCount(), 2 );
    ASSERT_EQ( item1->Value, 3 );
    ASSERT_EQ( item2->ReferenceCount(), 2 );
    ASSERT_EQ( item2->Value, 5 );
    ASSERT_EQ( item3->ReferenceCount(), 1 );
    ASSERT_EQ( item3->Value, 4 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 3 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 3 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 3 );

    item1->ReleaseClaim();

    TestItem* item4 = _pitemPool->Claim();

    ASSERT_EQ( item1->ReferenceCount(), 1 );
    ASSERT_EQ( item1->Value, 3 );
    ASSERT_EQ( item2->ReferenceCount(), 2 );
    ASSERT_EQ( item2->Value, 5 );
    ASSERT_EQ( item3->ReferenceCount(), 1 );
    ASSERT_EQ( item3->Value, 4 );
    ASSERT_EQ( item4->ReferenceCount(), 1 );
    ASSERT_EQ( item4->Value, 6 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 4 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 4 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 4 );

    item1->ReleaseClaim();
    item2->ReleaseClaim();
    item3->ReleaseClaim();

    ASSERT_EQ( item1->ReferenceCount(), 0 );
    ASSERT_EQ( item1->Value, 3 );
    ASSERT_EQ( item2->ReferenceCount(), 1 );
    ASSERT_EQ( item2->Value, 5 );
    ASSERT_EQ( item3->ReferenceCount(), 0 );
    ASSERT_EQ( item3->Value, 4 );
    ASSERT_EQ( item4->ReferenceCount(), 1 );
    ASSERT_EQ( item4->Value, 6 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 2 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 2 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 4 );

    item2->ReleaseClaim();
    item4->ReleaseClaim();

    item1 = _pitemPool->Claim();
    item2 = _pitemPool->Claim();
    item3 = _pitemPool->Claim();
    item4 = _pitemPool->Claim();

    ASSERT_EQ( item1->ReferenceCount(), 1 );
    ASSERT_EQ( item1->Value, 7 );
    ASSERT_EQ( item2->ReferenceCount(), 1 );
    ASSERT_EQ( item2->Value, 8 );
    ASSERT_EQ( item3->ReferenceCount(), 1 );
    ASSERT_EQ( item3->Value, 9 );
    ASSERT_EQ( item4->ReferenceCount(), 1 );
    ASSERT_EQ( item4->Value, 10 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity - 4 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 4 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 4 );

    item3->ReleaseClaim();

    item3 = _pitemPool->Claim();

    ASSERT_EQ( item3->ReferenceCount(), 1 );
    ASSERT_EQ( item3->Value, 1 );

    item1->ReleaseClaim();
    item2->ReleaseClaim();
    item3->ReleaseClaim();
    item4->ReleaseClaim();

    ASSERT_EQ( item1->ReferenceCount(), 0 );
    ASSERT_EQ( item1->Value, 7 );
    ASSERT_EQ( item2->ReferenceCount(), 0 );
    ASSERT_EQ( item2->Value, 8 );
    ASSERT_EQ( item3->ReferenceCount(), 0 );
    ASSERT_EQ( item3->Value, 1 );
    ASSERT_EQ( item4->ReferenceCount(), 0 );
    ASSERT_EQ( item4->Value, 10 );

    ASSERT_EQ( _pitemPool->Count(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 0 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 4 );

}

TEST_F( TestBufferPool, TestReorderedClaimAndReleaseClaimSequenceWithCleanup )
{
    TestItem* item1 = _pitemPool->Claim();
    TestItem* item2 = _pitemPool->Claim();
    TestItem* item3 = _pitemPool->Claim();
    TestItem* item4 = _pitemPool->Claim();
    TestItem* item5 = _pitemPool->Claim();
    TestItem* item6 = _pitemPool->Claim();
    TestItem* item7 = _pitemPool->Claim();
    TestItem* item8 = _pitemPool->Claim();
    TestItem* item9 = _pitemPool->Claim();
    TestItem* item10 = _pitemPool->Claim();
    TestItem* item11 = _pitemPool->Claim();

    ASSERT_EQ( item1->Value, 1 );
    ASSERT_EQ( item2->Value, 2 );
    ASSERT_EQ( item3->Value, 3 );
    ASSERT_EQ( item4->Value, 4 );
    ASSERT_EQ( item5->Value, 5 );
    ASSERT_EQ( item6->Value, 6 );
    ASSERT_EQ( item7->Value, 7 );
    ASSERT_EQ( item8->Value, 8 );
    ASSERT_EQ( item9->Value, 9 );
    ASSERT_EQ( item10->Value, 10 );
    ASSERT_EQ( item11, nullptr );

    item3->ReleaseClaim();

    item5->ReleaseClaim();

    item4->ReleaseClaim();
    item1->ReleaseClaim();

    item2->ReleaseClaim();

    ASSERT_EQ( _pitemPool->Count(), 5 );
    ASSERT_EQ( _pitemPool->ClaimedCount(), 5 );
    ASSERT_EQ( _pitemPool->MaxClaimedCount(), 10 );

    item1 = _pitemPool->Claim();
    item2 = _pitemPool->Claim();
    item3 = _pitemPool->Claim();
    item4 = _pitemPool->Claim();
    item5 = _pitemPool->Claim();

    ASSERT_EQ( item1->Value, 3 );
    ASSERT_EQ( item2->Value, 5 );
    ASSERT_EQ( item3->Value, 4 );
    ASSERT_EQ( item4->Value, 1 );
    ASSERT_EQ( item5->Value, 2 );
    ASSERT_EQ( item6->Value, 6 );
    ASSERT_EQ( item7->Value, 7 );
    ASSERT_EQ( item8->Value, 8 );
    ASSERT_EQ( item9->Value, 9 );
    ASSERT_EQ( item10->Value, 10 );
}

TEST_F( TestBufferPool, TestBufferPoolN )
{
    ASSERT_EQ( _pitemPoolN->Count(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPoolN->ClaimedCount(), 0 );
    ASSERT_EQ( _pitemPoolN->MaxClaimedCount(), 0 );

    TestItem* item = _pitemPoolN->Claim();

    ASSERT_TRUE( item != nullptr );
    ASSERT_EQ( item->ReferenceCount(), 1 );
    ASSERT_EQ( item->Value, 1 );

    ASSERT_EQ( _pitemPoolN->Count(), ItemPoolCapacity - 1 );
    ASSERT_EQ( _pitemPoolN->ClaimedCount(), 1 );
    ASSERT_EQ( _pitemPoolN->MaxClaimedCount(), 1 );

    item->ReleaseClaim();

    ASSERT_EQ( item->ReferenceCount(), 0 );
    ASSERT_EQ( item->Value, 1 );

    ASSERT_EQ( _pitemPoolN->Count(), ItemPoolCapacity );
    ASSERT_EQ( _pitemPoolN->ClaimedCount(), 0 );
    ASSERT_EQ( _pitemPoolN->MaxClaimedCount(), 1 );
}