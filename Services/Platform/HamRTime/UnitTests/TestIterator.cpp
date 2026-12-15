///
/// Test Iterator
///
/// @file   TestIterator.cpp
/// @date   19/12/2016
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/Iterator.h"

using HamJet::RTE::Collections::Iterator;
//using HamJet::RTE::Patterns;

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
class TestIterator : public testing::Test
{
};

//==================================================================
// Verify Iterator for basic data type
//==================================================================
class BasicDataCollection
{
public:
    BasicDataCollection();

    // Iterator support
    struct IteratorContext
    {
        uint32_t _index;
        uint32_t _end;
        BasicDataCollection * pcontainer;
    };

    template <typename ContextType>
    void Begin(ContextType& context);

    template <typename ContextType, typename DataType>
    DataType& Get(ContextType& context);

    template <typename ContextType>
    void Next(ContextType& context);

    template <typename ContextType>
    bool AtEnd(const ContextType& context) const;

private:
    static const unsigned TestVectorCount = 3;
    char TestVector[TestVectorCount];
};

BasicDataCollection::BasicDataCollection()
{
    char _testVector[TestVectorCount] = {'a', 'b', 'c'};

    memcpy(TestVector, _testVector, sizeof(_testVector));
}

// Specialisation of the iterator functions
template <>
void BasicDataCollection::Begin(BasicDataCollection::IteratorContext& context)
{
    context._index = 0;
    context._end = TestVectorCount;
}

template <>
char& BasicDataCollection::Get(BasicDataCollection::IteratorContext& context)
{
    // PENDING: ASSERTs don't seem to work in Iterator Gets
    //ASSERT_TRUE(context._index < context._end);
    return context.pcontainer->TestVector[context._index];
}

template <>
void BasicDataCollection::Next(BasicDataCollection::IteratorContext& context)
{
    ASSERT_TRUE(context._index < context._end);
    context._index++;
}

template <>
bool BasicDataCollection::AtEnd(const BasicDataCollection::IteratorContext& context) const
{
    return context._index == context._end;
}

TEST_F( TestIterator, TestBasicData )
{
    BasicDataCollection uut;
     HamJet::RTE::Collections::Iterator<BasicDataCollection, BasicDataCollection::IteratorContext, char> pvector;

    // Start iterating at the beginning of the collection
    pvector.Begin(uut);

    // Verify implicit type casting
    ASSERT_TRUE(pvector == true);
    ASSERT_TRUE(pvector != nullptr);

    // Iterate through collection
    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(*pvector, 'a');
    pvector++;

    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(*pvector, 'b');
    ++pvector;

    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(*pvector, 'c');
    ++pvector;

    // Verify we are at the end of the collection
    ASSERT_TRUE(pvector == nullptr);
}


//==================================================================
// Verify Iterator for complex data type
//==================================================================
class ComplexDataCollection
{
public:
    struct Map {
        char ch;
        int n;
    };

    // Iterator support
    struct IteratorContext
    {
        uint32_t _index;
        uint32_t _end;
        ComplexDataCollection * pcontainer;
    };

    // Different specialisations (such as this one to remove duplicates)
    // can be done by creating a new context
    struct IteratorContextNoDuplicates : IteratorContext
    {
    };

    template <typename ContextType>
    void Begin(ContextType& context);

    template <typename ContextType, typename DataType>
    DataType& Get(ContextType& context);

    template <typename ContextType>
    void Next(ContextType& context);

    template <typename ContextType>
    bool AtEnd(const ContextType& context) const;
    
private:    
    static const unsigned TestVectorCount = 5;
    static Map TestVector[TestVectorCount];
};

ComplexDataCollection::Map ComplexDataCollection::TestVector[] = {
    { 'a', 1 },
    { 'b', 2 },
    { 'b', 3 },
    { 'c', 4 },
    { 'c', 5 }
};


// Specialisation of the iterator functions
template <>
void ComplexDataCollection::Begin(ComplexDataCollection::IteratorContext& context)
{
    context._index = 0;
    context._end = sizeof(TestVector) / sizeof(TestVector[0]);
}

template <>
ComplexDataCollection::Map& ComplexDataCollection::Get(ComplexDataCollection::IteratorContext& context)
{
    // PENDING: ASSERTs don't seem to work in Iterator Gets
    //ASSERT_TRUE(context._index < context._end);
    return context.pcontainer->TestVector[context._index];
}

template <>
void ComplexDataCollection::Next(ComplexDataCollection::IteratorContext& context)
{
    ASSERT_TRUE(context._index < context._end);
    context._index++;
}

template <>
bool ComplexDataCollection::AtEnd(const ComplexDataCollection::IteratorContext& context) const
{
    return context._index == context._end;
}

// Iterate over vector, but skip duplicate characters
template <>
void ComplexDataCollection::Begin(ComplexDataCollection::IteratorContextNoDuplicates& context)
{
    context._index = 0;
    context._end = sizeof(TestVector) / sizeof(TestVector[0]);
}

template <>
ComplexDataCollection::Map& ComplexDataCollection::Get(ComplexDataCollection::IteratorContextNoDuplicates& context)
{
    //ASSERT_TRUE(context._index < context._end);
    return context.pcontainer->TestVector[context._index];
}

template <>
void ComplexDataCollection::Next(ComplexDataCollection::IteratorContextNoDuplicates& context)
{
    ASSERT_TRUE(context._index < context._end);
    
    // skip duplicate characters
    //template <typename ContextType, typename DataType>
    const ComplexDataCollection::Map* testVector = context.pcontainer->TestVector;
    char prevChar = testVector[context._index].ch;

    while ((testVector[context._index].ch == prevChar) && (context._index < context._end))
    {
        context._index++;
    }
}

template <>
bool ComplexDataCollection::AtEnd(const ComplexDataCollection::IteratorContextNoDuplicates& context) const
{
    return context._index == context._end;
}

TEST_F( TestIterator, TestComplexType )
{
    ComplexDataCollection uut;
    HamJet::RTE::Collections::Iterator<ComplexDataCollection, ComplexDataCollection::IteratorContext, ComplexDataCollection::Map> pvector;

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
    ASSERT_EQ(pvector->ch, 'b');
    ASSERT_EQ(pvector->n, 3);
    ++pvector;

    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(pvector->ch, 'c');
    ASSERT_EQ(pvector->n, 4);
    ++pvector;

    ASSERT_TRUE(pvector != nullptr);
    ASSERT_EQ(pvector->ch, 'c');
    ASSERT_EQ(pvector->n, 5);
    ++pvector;

    // Verify we are at the end of the collection
    ASSERT_TRUE(pvector == nullptr);
}

TEST_F( TestIterator, TestComplexTypeNoDuplicates )
{
    ComplexDataCollection uut;
    HamJet::RTE::Collections::Iterator<ComplexDataCollection, ComplexDataCollection::IteratorContextNoDuplicates, ComplexDataCollection::Map> pvector;
    
    // Iterate through the collection without duplicates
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
    ASSERT_EQ(pvector->n, 4);
    ++pvector;

    // Verify we are at the end of the collection
    ASSERT_TRUE(pvector == nullptr);
}

//==================================================================
// Verify Iterator for pointer to complex data types
//==================================================================
class ComplexDataPointerCollection
{
public:
    struct Map {
        char ch;
        int n;
    };

    ComplexDataPointerCollection();

    // Iterator support
    struct IteratorContext
    {
        uint32_t _index;
        uint32_t _end;
        ComplexDataPointerCollection * pcontainer;
    };

    template <typename ContextType>
    void Begin(ContextType& context);

    template <typename ContextType, typename DataType>
    DataType& Get(ContextType& context);

    template <typename ContextType>
    void Next(ContextType& context);

    template <typename ContextType>
    bool AtEnd(const ContextType& context) const;

protected:
    // prevent copy constructor from being called
    ComplexDataPointerCollection(const ComplexDataPointerCollection& rhs);

private:
    static const unsigned TestVectorCount = 3;
    static Map TestVector[TestVectorCount];
};

ComplexDataPointerCollection::Map ComplexDataPointerCollection::TestVector[] = {
    { 'a', 1 },
    { 'b', 2 },
    { 'c', 3 }
};

ComplexDataPointerCollection::ComplexDataPointerCollection()
{
    // intetionally left blank
}

// Specialisation of the iterator functions
template <>
void ComplexDataPointerCollection::Begin(ComplexDataPointerCollection::IteratorContext& context)
{
    context._index = 0;
    context._end = sizeof(TestVector) / sizeof(TestVector[0]);
}

template <>
ComplexDataPointerCollection::Map& ComplexDataPointerCollection::Get(ComplexDataPointerCollection::IteratorContext& context)
{
    // PENDING: ASSERTs don't seem to work in Iterator Gets
    //ASSERT_TRUE(context._index < context._end);
    return context.pcontainer->TestVector[context._index];
}

template <>
void ComplexDataPointerCollection::Next(ComplexDataPointerCollection::IteratorContext& context)
{
    ASSERT_TRUE(context._index < context._end);
    context._index++;
}

template <>
bool ComplexDataPointerCollection::AtEnd(const ComplexDataPointerCollection::IteratorContext& context) const
{
    return context._index == context._end;
}

TEST_F( TestIterator, TestComplexPointerType )
{
    ComplexDataPointerCollection uut;
    HamJet::RTE::Collections::Iterator<ComplexDataPointerCollection, ComplexDataPointerCollection::IteratorContext, ComplexDataPointerCollection::Map> pvector;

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
    ASSERT_EQ( nullptr, pvector );
}
