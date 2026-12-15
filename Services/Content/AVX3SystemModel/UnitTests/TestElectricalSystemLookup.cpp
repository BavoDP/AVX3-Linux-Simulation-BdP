/// Test the ElectricalSystemLookup class.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Collections;


class TestElectricalSystemLookup : public testing::Test
{
public:
};

HJ_CONTAINS_DEATH( TestElectricalSystemLookup );

// Each function must be in their own test, as a test can only trigger a DEBUG_ASSERT once
HJ_DEATH_TEST_F( TestElectricalSystemLookup, TestNotInstantiatedLookupElectricalSystemScopeCount )
{
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( 0, ElectricalSystemLookup::ElectricalSystemScopeCount() );
}

HJ_DEATH_TEST_F( TestElectricalSystemLookup, TestNotInstantiatedLookupElectricalSystemScope )
{
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ElectricalSystemScope::Unknown, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );
}

HJ_DEATH_TEST_F( TestElectricalSystemLookup, TestNotInstantiatedLookupElectricalSystems )
{
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( true, ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Unknown ).IsEmpty() );
}

HJ_DEATH_TEST_F( TestElectricalSystemLookup, TestNotInstantiatedLookupEnergyStorageSystems )
{
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( true, ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Unknown ).IsEmpty() );
}

TEST_F( TestElectricalSystemLookup, TestEmptyLookup )
{
    ElectricalSystemLookup instance;

    EXPECT_EQ( 0, ElectricalSystemLookup::ElectricalSystemScopeCount() );
    EXPECT_EQ( ElectricalSystemScope::Unknown, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );

    EXPECT_TRUE( ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Unknown ).IsEmpty() );
    EXPECT_TRUE( ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Unknown ).IsEmpty() );
}

namespace
{
    // No ESS:
    template<uint32_t N>
    SystemModel::ElectricalSystemInterfaceVector CreateElectricalSystemInterfaces( ElectricalSystem( &systems )[N],
                                                                                   ElectricalSystemInterface( &interfaces )[N] )
    {
        SystemModel::ElectricalSystemInterfaceVector interfaceVector;
        for ( auto& interface : interfaces )
        {
            const auto index = interfaceVector.Count();
            interface.LinkSourceOwner( systems[index] );

            interfaceVector.Add( interface );
        }
        return interfaceVector;
    }

    // With ESS:
    template<uint32_t N>
    SystemModel::ElectricalSystemInterfaceVector CreateElectricalSystemInterfaces( ElectricalSystem( &systems )[N],
                                                                                   EnergyStorageSystem( &ess )[N],
                                                                                   ElectricalSystemInterface( &interfaces )[N] )
    {
        SystemModel::ElectricalSystemInterfaceVector interfaceVector;
        for ( auto& interface : interfaces )
        {
            const auto index = interfaceVector.Count();
            systems[index].LinkSourceOwner( ess[index] );
            interface.LinkSourceOwner( systems[index] );

            interfaceVector.Add( interface );
        }
        return interfaceVector;
    }

    // When the first argument is an array rather than a Span, template argument deduction fails and it must be explicitly specified.
    // Once specified, the array can be implicitly converted to a Span.
    template<typename T>
    bool AreEqual( Span<const T*> expected, Span<typename ElectricalSystemLookup::RedundantScopeBasedMap<const T*>::const_iterator> actual )
    {
        // Checks both equality of content, and that the count of each span is the same:
        return std::equal( std::begin( expected ), std::end( expected ),
                           actual.begin(), actual.end(),
                           []( const T& a, const typename ElectricalSystemLookup::RedundantScopeBasedMap<const T*>::value_type& b )
                           {
                               return &a == b.Item2;
                           } );
    }

    // PENDING: These could and probably should be methods of Span (they are in std::span, along with subrange and count),
    // but they don't work when the IteratorT isn't a pointer. Designing a solution for this is possible, but is out of scope for writing these tests.
    // No bounds checks, these unit tests are only using known good hard-coded values.
    template<typename T>
    Span<const T*> First( Span<const T*> span, uint32_t count )
    {
        return Span{ span.begin(), span.begin() + count };
    }

    template<typename T>
    Span<const T*> Last( Span<const T*> span, uint32_t count )
    {
        return Span{ span.end() - count, span.end() };
    }
}

TEST_F( TestElectricalSystemLookup, TestSingleNonRedundantNoESSLookup )
{
    ElectricalSystemLookup instance;
    // Create the stand-in for the System Model:
    ElectricalSystem systems[]
    {
        { ElectricalSystemScope::Vessel }
    };
    ElectricalSystemInterface interfaces[std::size( systems )]{};

    ElectricalSystemLookup::InitIfExists( CreateElectricalSystemInterfaces( systems, interfaces ) );

    // Test cases:
    EXPECT_EQ( 1, ElectricalSystemLookup::ElectricalSystemScopeCount() );
    EXPECT_EQ( ElectricalSystemScope::Vessel, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );

    EXPECT_TRUE( AreEqual<ElectricalSystem>( systems, ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Vessel ) ) );
    EXPECT_TRUE( ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Unknown ).IsEmpty() );
}

TEST_F( TestElectricalSystemLookup, TestSingleNonRedundantWithESSLookup )
{
    ElectricalSystemLookup instance;
    // Create the stand-in for the System Model:
    ElectricalSystem systems[]
    {
        { ElectricalSystemScope::Vessel }
    };
    EnergyStorageSystem ess[std::size( systems )]{};
    ElectricalSystemInterface interfaces[std::size( systems )]{};

    ElectricalSystemLookup::InitIfExists( CreateElectricalSystemInterfaces( systems, ess, interfaces ) );

    // Test cases:
    EXPECT_EQ( 1, ElectricalSystemLookup::ElectricalSystemScopeCount() );
    EXPECT_EQ( ElectricalSystemScope::Vessel, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );
    EXPECT_EQ( ElectricalSystemScope::Unknown, ElectricalSystemLookup::ElectricalSystemScope( 1 ) );

    EXPECT_TRUE( AreEqual<ElectricalSystem>( systems, ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Vessel ) ) );
    EXPECT_TRUE( AreEqual<EnergyStorageSystem>( ess, ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Vessel ) ) );
}

TEST_F( TestElectricalSystemLookup, TestDualRedundantSingleSystemNoESSLookup )
{
    ElectricalSystemLookup instance;
    // Create the stand-in for the System Model:
    ElectricalSystem systems[]
    {
        { ElectricalSystemScope::Vessel },
        { ElectricalSystemScope::Vessel }
    };
    ElectricalSystemInterface interfaces[std::size( systems )]{};

    ElectricalSystemLookup::InitIfExists( CreateElectricalSystemInterfaces( systems, interfaces ) );

    // Test cases:
    EXPECT_EQ( 1, ElectricalSystemLookup::ElectricalSystemScopeCount() );
    EXPECT_EQ( ElectricalSystemScope::Vessel, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );
    EXPECT_EQ( ElectricalSystemScope::Unknown, ElectricalSystemLookup::ElectricalSystemScope( 1 ) );

    EXPECT_TRUE( AreEqual<ElectricalSystem>( systems, ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Vessel ) ) );
    EXPECT_TRUE( ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Unknown ).IsEmpty() );
}

TEST_F( TestElectricalSystemLookup, TestDualRedundantSingleSystemWithESSLookup )
{
    ElectricalSystemLookup instance;
    // Create the stand-in for the System Model:
    ElectricalSystem systems[]
    {
        { ElectricalSystemScope::Vessel },
        { ElectricalSystemScope::Vessel }
    };
    EnergyStorageSystem ess[std::size( systems )]{};
    ElectricalSystemInterface interfaces[std::size( systems )]{};

    ElectricalSystemLookup::InitIfExists( CreateElectricalSystemInterfaces( systems, ess, interfaces ) );

    // Test cases:
    EXPECT_EQ( 1, ElectricalSystemLookup::ElectricalSystemScopeCount() );
    EXPECT_EQ( ElectricalSystemScope::Vessel, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );
    EXPECT_EQ( ElectricalSystemScope::Unknown, ElectricalSystemLookup::ElectricalSystemScope( 1 ) );

    EXPECT_TRUE( AreEqual<ElectricalSystem>( systems, ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Vessel ) ) );
    EXPECT_TRUE( AreEqual<EnergyStorageSystem>( ess, ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Vessel ) ) );
}

TEST_F( TestElectricalSystemLookup, TestDualRedundantDualSystemNoESSLookup )
{
    ElectricalSystemLookup instance;
    // Create the stand-in for the System Model:
    ElectricalSystem systems[]
    {
        { ElectricalSystemScope::Port },
        { ElectricalSystemScope::Port },
        { ElectricalSystemScope::Starboard },
        { ElectricalSystemScope::Starboard }
    };
    ElectricalSystemInterface interfaces[std::size( systems )]{};

    ElectricalSystemLookup::InitIfExists( CreateElectricalSystemInterfaces( systems, interfaces ) );

    // Test cases:
    EXPECT_EQ( 2, ElectricalSystemLookup::ElectricalSystemScopeCount() );
    EXPECT_EQ( ElectricalSystemScope::Port, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );
    EXPECT_EQ( ElectricalSystemScope::Starboard, ElectricalSystemLookup::ElectricalSystemScope( 1 ) );
    EXPECT_EQ( ElectricalSystemScope::Unknown, ElectricalSystemLookup::ElectricalSystemScope( 2 ) );

    EXPECT_TRUE( AreEqual( First<ElectricalSystem>( systems, 2 ), ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Port ) ) );
    EXPECT_TRUE( AreEqual( Last<ElectricalSystem>( systems, 2 ), ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Starboard ) ) );
    EXPECT_TRUE( ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Unknown ).IsEmpty() );
}

TEST_F( TestElectricalSystemLookup, TestDualRedundantDualSystemWithESSLookup )
{
    ElectricalSystemLookup instance;
    // Create the stand-in for the System Model:
    ElectricalSystem systems[]
    {
        { ElectricalSystemScope::Port },
        { ElectricalSystemScope::Port },
        { ElectricalSystemScope::Starboard },
        { ElectricalSystemScope::Starboard }
    };
    EnergyStorageSystem ess[std::size( systems )]{};
    ElectricalSystemInterface interfaces[std::size( systems )]{};

    ElectricalSystemLookup::InitIfExists( CreateElectricalSystemInterfaces( systems, ess, interfaces ) );

    // Test cases:
    EXPECT_EQ( 2, ElectricalSystemLookup::ElectricalSystemScopeCount() );
    EXPECT_EQ( ElectricalSystemScope::Port, ElectricalSystemLookup::ElectricalSystemScope( 0 ) );
    EXPECT_EQ( ElectricalSystemScope::Starboard, ElectricalSystemLookup::ElectricalSystemScope( 1 ) );
    EXPECT_EQ( ElectricalSystemScope::Unknown, ElectricalSystemLookup::ElectricalSystemScope( 2 ) );

    EXPECT_TRUE( AreEqual( First<ElectricalSystem>( systems, 2 ), ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Port ) ) );
    EXPECT_TRUE( AreEqual( Last<ElectricalSystem>( systems, 2 ), ElectricalSystemLookup::ElectricalSystems( ElectricalSystemScope::Starboard ) ) );
    EXPECT_TRUE( AreEqual( First<EnergyStorageSystem>( ess, 2 ), ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Port ) ) );
    EXPECT_TRUE( AreEqual( Last<EnergyStorageSystem>( ess, 2 ), ElectricalSystemLookup::EnergyStorageSystems( ElectricalSystemScope::Starboard ) ) );
}