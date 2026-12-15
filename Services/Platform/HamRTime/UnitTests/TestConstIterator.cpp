///
/// Test ConstIterator
///
/// @file   TestConstIterator.cpp
/// @date   19/12/2016
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/ConstIterator.h"

using HamJet::RTE::Collections::ConstIterator;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

// Unit test class
class TestConstIterator : public testing::Test
{
public:
};

//==================================================================
// Verify ConstIterator with const data
//==================================================================
class ConstCollection
{
public:
    struct Map {
        char ch;
        int n;
    };

    static constexpr Map TestVector[] = {
        { 'a', 1 },
        { 'b', 2 },
        { 'c', 3 }
    };


    // Iterator support
    struct IteratorContext
    {
        uint32_t _index;
        uint32_t _end;
        ConstCollection * pcontainer;
    };

    template <typename ContextType>
    static void Begin(ContextType& context);

    template <typename ContextType, typename DataType>
    static const DataType& Get(ContextType& context);

    template <typename ContextType>
    static void Next(ContextType& context);

    template <typename ContextType>
    static bool AtEnd(const ContextType& context);
};
constexpr ConstCollection::Map ConstCollection::TestVector[];

// Specialisation of the iterator functions
template <>
void ConstCollection::Begin(ConstCollection::IteratorContext& context)
{
    context._index = 0;
    context._end = sizeof(TestVector) / sizeof(TestVector[0]);
}

template <>
const ConstCollection::Map& ConstCollection::Get(ConstCollection::IteratorContext& context)
{
    // PENDING: ASSERTs don't seem to work in Iterator Gets
    //ASSERT_TRUE(context._index < context._end);
    return context.pcontainer->TestVector[context._index];
}

template <>
void ConstCollection::Next(ConstCollection::IteratorContext& context)
{
    ASSERT_TRUE(context._index < context._end);
    context._index++;
}

template <>
bool ConstCollection::AtEnd(const ConstCollection::IteratorContext& context)
{
    return context._index == context._end;
}

TEST_F( TestConstIterator, TestConstCollection )
{
    ConstCollection uut;
    HamJet::RTE::Collections::ConstIterator<ConstCollection, ConstCollection::IteratorContext, ConstCollection::Map> pvector;

    // Iterate through collection
    pvector.Begin(uut);

    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(pvector->ch, 'a');
    ASSERT_EQ(pvector->n, 1);
    pvector++;

    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(pvector->ch, 'b');
    ASSERT_EQ(pvector->n, 2);
    ++pvector;

    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(pvector->ch, 'c');
    ASSERT_EQ(pvector->n, 3);
    ++pvector;

    // Verify we are at the end of the collection
    ASSERT_TRUE(pvector == nullptr);

}
