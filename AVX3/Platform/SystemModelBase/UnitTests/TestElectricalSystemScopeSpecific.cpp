/// Test the ElectricalSystemScopeSpecific class.
///

// Includes
#include "gtest/gtest.h"
#include "SystemModelBase/ElectricalSystemScopeSpecific.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

class TestElectricalSystemScopeSpecific : public testing::Test
{
    // IsValidScope is a constexpr function so we can test these at compile time.
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::Unknown ) == false );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::Centre ) == false );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::CentrePort ) == false );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::CentreStarboard ) == false );

    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::Vessel ) == true );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::Port ) == true );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::Starboard ) == true );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::PortOuter ) == true );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::PortInner ) == true );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::StarboardInner ) == true );
    static_assert( BaseElectricalSystemScopeSpecific::IsValidScope( ElectricalSystemScope::StarboardOuter ) == true );
};


TEST_F( TestElectricalSystemScopeSpecific, TestSingleScope )
{
    ElectricalSystemScopeSpecific<uint32_t> map;

    map[ElectricalSystemScope::Vessel] = 1;
    EXPECT_EQ( map[ElectricalSystemScope::Vessel], 1 );
}

TEST_F( TestElectricalSystemScopeSpecific, TestDualScope )
{
    ElectricalSystemScopeSpecific<uint32_t> map;
    map[ElectricalSystemScope::Port] = 2;
    map[ElectricalSystemScope::Starboard] = 3;

    // PO/SO act as aliases for P/S
    EXPECT_EQ( map[ElectricalSystemScope::Port], 2 );
    EXPECT_EQ( map[ElectricalSystemScope::PortOuter], 2 );
    EXPECT_EQ( map[ElectricalSystemScope::Starboard], 3 );
    EXPECT_EQ( map[ElectricalSystemScope::StarboardOuter], 3 );
}

TEST_F( TestElectricalSystemScopeSpecific, TestQuadScope )
{

    ElectricalSystemScopeSpecific<uint32_t> map;

    map[ElectricalSystemScope::PortOuter] = 1;
    map[ElectricalSystemScope::PortInner] = 2;
    map[ElectricalSystemScope::StarboardInner] = 3;
    map[ElectricalSystemScope::StarboardOuter] = 4;

    // PO/SO act as aliases for P/S
    EXPECT_EQ( map[ElectricalSystemScope::PortOuter], 1 );
    EXPECT_EQ( map[ElectricalSystemScope::Port], 1 );
    EXPECT_EQ( map[ElectricalSystemScope::PortInner], 2 );
    EXPECT_EQ( map[ElectricalSystemScope::StarboardInner], 3 );
    EXPECT_EQ( map[ElectricalSystemScope::StarboardOuter], 4 );
    EXPECT_EQ( map[ElectricalSystemScope::Starboard], 4 );
}

namespace
{
    using TestMap = UnorderedFlatMap<ElectricalSystemScope, uint32_t, static_cast<uint32_t>( ElectricalSystemScope::Count )>;

    static void TestPortStbdConfiguration( const TestMap& configuration )
    {
        // Loop over all scopes and check that the returned PortStarboardIndex matches the expected values in the map.
        for ( auto scope = ElectricalSystemScope { 0 }; scope < ElectricalSystemScope::Count; Enum::Increment( scope ) )
        {
            const uint32_t* expectedIndex = configuration.At( scope );

            std::optional<uint32_t> index = BaseElectricalSystemScopeSpecific::PortStarboardIndex( scope, configuration.Count() );
            if ( expectedIndex == nullptr )
            {
                // Shouldn't have this one
                ASSERT_TRUE( !index.has_value() );
            }
            else
            {
                // Make sure the index matches
                ASSERT_TRUE( index.has_value() );
                ASSERT_EQ( *expectedIndex, *index );
            }
        }
    }
}

TEST_F( TestElectricalSystemScopeSpecific, TestPortStarboardIndex )
{
    TestMap vesselConfiguration {
        { ElectricalSystemScope::Vessel, 0 }
    };
    TestPortStbdConfiguration( vesselConfiguration );

    TestMap twinConfiguration
    {
        { ElectricalSystemScope::Port, 0 },
        { ElectricalSystemScope::Starboard, 1 }
    };
    TestPortStbdConfiguration( twinConfiguration );

    TestMap quadConfiguration {
        { ElectricalSystemScope::PortOuter, 0 },
        { ElectricalSystemScope::PortInner, 1 },
        { ElectricalSystemScope::StarboardInner, 2 },
        { ElectricalSystemScope::StarboardOuter, 3 }
    };
    TestPortStbdConfiguration( quadConfiguration );
}

