/// Test the Negotiated Multiplexer class
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/Span.h"
#include "NegotiatedMultiplexer.h"
#include <array>

using namespace AVX3;
using HamJet::RTE::Collections::Span;

namespace
{
    void StepSimulation( Span<NegotiatedMultiplexer*> members )
    {
        for ( auto& member : members )
        {
            member.Tick();
        }
        for ( auto& member : members )
        {
            // Members must support seeing a reflection of themselves:
            for ( auto& otherMember : members )
            {
                otherMember.HandlePeerData( member.Data() );
            }
        }
    }

    // Test assert criteria helpers:
    template<typename F>
    bool All( const Span<const NegotiatedMultiplexer*> members, F predicate )
    {
        return std::all_of( members.begin(), members.end(), predicate );
    }

    template<typename F>
    bool None( const Span<const NegotiatedMultiplexer*> members, F predicate )
    {
        return std::none_of( members.begin(), members.end(), predicate );
    }

    // std::[max/min]_element expect a predicate based on `Compare`, which is based on which is *less than* the other.
    // So we end up needing to check for the Lower priority to find the Highest.
    bool IsLowerPriority( const NegotiatedMultiplexer& a, const NegotiatedMultiplexer& b )
    {
        return a.Data().IsLowerPriority( b.Data() );
    }

    const NegotiatedMultiplexer* HighestPriorityElement( const Span<const NegotiatedMultiplexer*> members )
    {
        return std::max_element( members.begin(), members.end(), IsLowerPriority );
    }

    const NegotiatedMultiplexer* SecondHighestPriorityElement( const Span<const NegotiatedMultiplexer*> members )
    {
        const auto* phighest = HighestPriorityElement( members );
        // Only end() for the case with an empty span, which should never happen
        if ( phighest != members.end() )
        {
            const auto* psecondHighest = std::max_element( members.begin(), members.end(),
                                                           [&]( const NegotiatedMultiplexer& a, const NegotiatedMultiplexer& b )
                                                           {
                                                               // Make the "highest" always compare less than everything else:
                                                               if ( &a == phighest )
                                                               {
                                                                   return true;
                                                               }
                                                               else if ( &b == phighest )
                                                               {
                                                                   return false;
                                                               }
                                                               else
                                                               {
                                                                   return IsLowerPriority( a, b );
                                                               }
                                                           } );
            // Can't be end() here:
            return psecondHighest;
        }
        return members.end();
    }

    template<typename F>
    bool OnlyHighest( const Span<const NegotiatedMultiplexer*> members, F predicate )
    {
        const auto* pelement = HighestPriorityElement( members );
        // Only end() for the case with an empty span, which should never happen
        if ( pelement != members.end() )
        {
            return predicate( *pelement ) && ( std::count_if( members.begin(), members.end(), predicate ) == 1 );
        }
        return false;
    }

    template<typename F>
    bool OnlySecondHighest( const Span<const NegotiatedMultiplexer*> members, F predicate )
    {
        const auto* pelement = SecondHighestPriorityElement( members );
        // Only end() for the case with an empty span, which should never happen
        if ( pelement != members.end() )
        {
            return predicate( *pelement ) && ( std::count_if( members.begin(), members.end(), predicate ) == 1 );
        }
        return false;
    }

    // Pre-baked predicates:
    bool WantMux( const NegotiatedMultiplexer& mux )
    {
        return mux.WantMux();
    }

    bool HasMux( const NegotiatedMultiplexer& mux )
    {
        return mux.HasMux();
    }
}

class TestNegotiatedMultiplexer : public testing::Test
{
public:
    static constexpr NegotiatedMultiplexer::Priority NormalPriority = 2000;
    static constexpr NegotiatedMultiplexer::Priority HighPriority = 1000;
    static constexpr NegotiatedMultiplexer::Priority LowPriority = 5000;

    static_assert( NegotiatedMultiplexer::ExpectedTickRate == 100 );
    static_assert( NegotiatedMultiplexer::InitialWaitTime == 500 );
    static constexpr uint32_t TicksForInitialWait = 5;

    static_assert( NegotiatedMultiplexer::ClaimingMuxWaitTime == 300 );
    static constexpr uint32_t TicksForClaimingMux = 3;

    static_assert( NegotiatedMultiplexer::PeerExpiryTime == 500 );
    static constexpr uint32_t TicksForExpiringPeer = 5;

    static constexpr uint32_t ALotOfTicks = 100;
};

// Tests of individual Mux functionality:
TEST_F( TestNegotiatedMultiplexer, TestInitialValue )
{
    NegotiatedMultiplexer mux( NormalPriority );
    EXPECT_FALSE( mux.HasMux() );
    EXPECT_FALSE( mux.WantMux() );
}

TEST_F( TestNegotiatedMultiplexer, TestTickWithNoPeers )
{
    NegotiatedMultiplexer mux( NormalPriority );

    for ( uint32_t i = 0; i < TicksForInitialWait; i++ )
    {
        ASSERT_FALSE( mux.HasMux() ) << "Initial Wait Tick " << i;
        ASSERT_FALSE( mux.WantMux() ) << "Initial Wait Tick " << i;
        mux.Tick();
    }

    // Timed out:
    EXPECT_FALSE( mux.HasMux() );
    EXPECT_TRUE( mux.WantMux() );

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_FALSE( mux.HasMux() ) << "Claiming Wait Tick " << i;
        ASSERT_TRUE( mux.WantMux() ) << "Claiming Wait Tick " << i;
        mux.Tick();
    }

    // Timed out:
    EXPECT_TRUE( mux.HasMux() );
    EXPECT_TRUE( mux.WantMux() );

}

TEST_F( TestNegotiatedMultiplexer, TestTickWithLosingPeer )
{
    NegotiatedMultiplexer mux( NormalPriority );

    for ( uint32_t i = 0; i < TicksForInitialWait; i++ )
    {
        ASSERT_FALSE( mux.HasMux() ) << "Initial Wait Tick " << i;
        ASSERT_FALSE( mux.WantMux() ) << "Initial Wait Tick " << i;
        mux.Tick();
        mux.HandlePeerData( { LowPriority, true, false } );
    }

    // Timed out:
    EXPECT_FALSE( mux.HasMux() );
    EXPECT_TRUE( mux.WantMux() );

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_FALSE( mux.HasMux() ) << "Claiming Wait Tick " << i;
        ASSERT_TRUE( mux.WantMux() ) << "Claiming Wait Tick " << i;
        mux.Tick();
        mux.HandlePeerData( { LowPriority, true, false } );
    }

    // Timed out:
    EXPECT_TRUE( mux.HasMux() );
    EXPECT_TRUE( mux.WantMux() );

}

TEST_F( TestNegotiatedMultiplexer, TestTickWithWinningPeer )
{
    NegotiatedMultiplexer mux( NormalPriority );

    for ( uint32_t i = 0; i < TicksForInitialWait; i++ )
    {
        mux.HandlePeerData( { HighPriority, true, false } );
        ASSERT_FALSE( mux.HasMux() ) << "Initial Wait Tick " << i;
        ASSERT_FALSE( mux.WantMux() ) << "Initial Wait Tick " << i;
        mux.Tick();

    }

    // Timed out:
    EXPECT_FALSE( mux.HasMux() );
    EXPECT_FALSE( mux.WantMux() );

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        mux.HandlePeerData( { HighPriority, true, false } );
        ASSERT_FALSE( mux.HasMux() ) << "Claiming Wait Tick " << i;
        ASSERT_FALSE( mux.WantMux() ) << "Claiming Wait Tick " << i;
        mux.Tick();

    }

    // Timed out:
    EXPECT_FALSE( mux.HasMux() );
    EXPECT_FALSE( mux.WantMux() );

}

// Simulations of systems with multiple Muxes:
TEST_F( TestNegotiatedMultiplexer, TestSimulateTwoMemberSystemHappyPath )
{
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ HighPriority },
        NegotiatedMultiplexer{ NormalPriority }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait; i++ )
    {
        ASSERT_TRUE( None( members, WantMux ) );
        ASSERT_TRUE( None( members, HasMux ) );
        StepSimulation( members );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_TRUE( OnlyHighest( members, WantMux ) );
        ASSERT_TRUE( None( members, HasMux ) );

        StepSimulation( members );
    }

    EXPECT_TRUE( OnlyHighest( members, WantMux ) );
    EXPECT_TRUE( OnlyHighest( members, HasMux ) );
}

TEST_F( TestNegotiatedMultiplexer, TestSimulateTenMemberSystemHappyPath )
{
    // The same test, just with 10 members to ensure that this algorithm can aribitrarily scale.
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ 5 },
        NegotiatedMultiplexer{ 6 },
        NegotiatedMultiplexer{ 7 },
        NegotiatedMultiplexer{ 8 },
        NegotiatedMultiplexer{ 9 },
        NegotiatedMultiplexer{ 0 },
        NegotiatedMultiplexer{ 1 },
        NegotiatedMultiplexer{ 2 },
        NegotiatedMultiplexer{ 3 },
        NegotiatedMultiplexer{ 4 }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait; i++ )
    {
        ASSERT_TRUE( None( members, WantMux ) );
        ASSERT_TRUE( None( members, HasMux ) );
        StepSimulation( members );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_TRUE( OnlyHighest( members, WantMux ) );
        ASSERT_TRUE( None( members, HasMux ) );

        StepSimulation( members );
    }

    EXPECT_TRUE( OnlyHighest( members, WantMux ) );
    EXPECT_TRUE( OnlyHighest( members, HasMux ) );
}

TEST_F( TestNegotiatedMultiplexer, TestSimulateTwoMemberSystemLosesHighestPriority )
{
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ HighPriority },
        NegotiatedMultiplexer{ NormalPriority }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait + TicksForClaimingMux; i++ )
    {
        StepSimulation( members );
    }

    ASSERT_TRUE( OnlyHighest( members, WantMux ) );
    ASSERT_TRUE( OnlyHighest( members, HasMux ) );

    // Remove the highest:
    NegotiatedMultiplexer& remainingMember = members[1];
    Span remainingMembers{ &members[1], &members[2] };

    // The remaining Mux should now go through the Peer expiry process:
    for ( uint32_t i = 0; i < TicksForExpiringPeer; i++ )
    {
        ASSERT_FALSE( remainingMember.WantMux() );
        ASSERT_FALSE( remainingMember.HasMux() );
        StepSimulation( remainingMembers );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_TRUE( remainingMember.WantMux() );
        ASSERT_FALSE( remainingMember.HasMux() );

        StepSimulation( remainingMembers );
    }

    EXPECT_TRUE( remainingMember.WantMux() );
    EXPECT_TRUE( remainingMember.HasMux() );
}

TEST_F( TestNegotiatedMultiplexer, TestSimulateTenMemberSystemLosesHighestPriority )
{
    // The same test, just with 10 members to ensure that this algorithm can aribitrarily scale.
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ 5 },
        NegotiatedMultiplexer{ 6 },
        NegotiatedMultiplexer{ 7 },
        NegotiatedMultiplexer{ 8 },
        NegotiatedMultiplexer{ 9 },
        NegotiatedMultiplexer{ 0 },
        NegotiatedMultiplexer{ 1 },
        NegotiatedMultiplexer{ 2 },
        NegotiatedMultiplexer{ 3 },
        NegotiatedMultiplexer{ 4 }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait + TicksForClaimingMux; i++ )
    {
        StepSimulation( members );
    }

    ASSERT_TRUE( OnlyHighest( members, WantMux ) );
    ASSERT_TRUE( OnlyHighest( members, HasMux ) );

    // Copy but remove the highest:
    NegotiatedMultiplexer remainingMembers[]
    {
            members[0],
            members[1],
            members[2],
            members[3],
            members[4],
            // members[5] is highest priority
            members[6],
            members[7],
            members[8],
            members[9]
    };

    // The remaining Muxes should now go through the Peer expiry process:
    for ( uint32_t i = 0; i < TicksForExpiringPeer; i++ )
    {
        ASSERT_TRUE( None( remainingMembers, WantMux ) );
        ASSERT_TRUE( None( remainingMembers, HasMux ) );
        StepSimulation( remainingMembers );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_TRUE( OnlyHighest( remainingMembers, WantMux ) );
        ASSERT_TRUE( None( remainingMembers, HasMux ) );

        StepSimulation( remainingMembers );
    }

    ASSERT_TRUE( OnlyHighest( remainingMembers, WantMux ) );
    ASSERT_TRUE( OnlyHighest( remainingMembers, HasMux ) );

    // Now take all offline except one, which happens to be the lowest priority, 9:
    Span lastMemberStanding{ &members[4], &members[5] };

    for ( uint32_t i = 0; i < TicksForExpiringPeer; i++ )
    {
        ASSERT_TRUE( None( lastMemberStanding, WantMux ) );
        ASSERT_TRUE( None( lastMemberStanding, HasMux ) );
        StepSimulation( lastMemberStanding );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_TRUE( All( lastMemberStanding, WantMux ) );
        ASSERT_TRUE( None( lastMemberStanding, HasMux ) );

        StepSimulation( lastMemberStanding );
    }

    ASSERT_TRUE( All( lastMemberStanding, WantMux ) );
    ASSERT_TRUE( All( lastMemberStanding, HasMux ) );
}

TEST_F( TestNegotiatedMultiplexer, TestSimulateTwoMemberSystemHighestPriorityRelinquished )
{
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ HighPriority },
        NegotiatedMultiplexer{ NormalPriority }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait + TicksForClaimingMux; i++ )
    {
        StepSimulation( members );
    }

    ASSERT_TRUE( OnlyHighest( members, WantMux ) );
    ASSERT_TRUE( OnlyHighest( members, HasMux ) );

    // Relinquish the highest:
    members[0].SetSuitability( false );

    // The remaining Mux should now go through the Peer expiry process:
    for ( uint32_t i = 0; i < TicksForExpiringPeer; i++ )
    {
        ASSERT_TRUE( None( members, WantMux ) );
        ASSERT_TRUE( OnlyHighest( members, HasMux ) );
        StepSimulation( members );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_TRUE( OnlySecondHighest( members, WantMux ) );
        ASSERT_TRUE( None( members, HasMux ) );

        StepSimulation( members );
    }

    ASSERT_TRUE( OnlySecondHighest( members, WantMux ) );
    ASSERT_TRUE( OnlySecondHighest( members, HasMux ) );
}

TEST_F( TestNegotiatedMultiplexer, TestSimulateTenMemberSystemHighestPriorityRelinquished )
{
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ 5 },
        NegotiatedMultiplexer{ 6 },
        NegotiatedMultiplexer{ 7 },
        NegotiatedMultiplexer{ 8 },
        NegotiatedMultiplexer{ 9 },
        NegotiatedMultiplexer{ 0 },
        NegotiatedMultiplexer{ 1 },
        NegotiatedMultiplexer{ 2 },
        NegotiatedMultiplexer{ 3 },
        NegotiatedMultiplexer{ 4 }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait + TicksForClaimingMux; i++ )
    {
        StepSimulation( members );
    }

    ASSERT_TRUE( OnlyHighest( members, WantMux ) );
    ASSERT_TRUE( OnlyHighest( members, HasMux ) );

    // Relinquish the highest:
    members[5].SetSuitability( false );

    // The remaining Muxes should now go through the Peer expiry process:
    for ( uint32_t i = 0; i < TicksForExpiringPeer; i++ )
    {
        ASSERT_TRUE( None( members, WantMux ) );
        ASSERT_TRUE( OnlyHighest( members, HasMux ) );
        StepSimulation( members );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        ASSERT_TRUE( OnlySecondHighest( members, WantMux ) );
        ASSERT_TRUE( None( members, HasMux ) );

        StepSimulation( members );
    }

    ASSERT_TRUE( OnlySecondHighest( members, WantMux ) );
    ASSERT_TRUE( OnlySecondHighest( members, HasMux ) );
}

TEST_F( TestNegotiatedMultiplexer, TestSimulateTwoMemberSystemNobodyWantsTheMux )
{
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ HighPriority },
        NegotiatedMultiplexer{ NormalPriority }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait + TicksForClaimingMux; i++ )
    {
        StepSimulation( members );
    }

    ASSERT_TRUE( OnlyHighest( members, WantMux ) );
    ASSERT_TRUE( OnlyHighest( members, HasMux ) );

    // Now that the Highest has the Mux, make both try to relinquish and ensure it
    // stays with the highest indefinitely:
    for ( uint32_t i = 0; i < ALotOfTicks; i++ )
    {
        for ( auto& member : members )
        {
            member.SetSuitability( false );
        }
        StepSimulation( members );

        ASSERT_TRUE( None( members, WantMux ) ) << "on Tick " << i;
        ASSERT_TRUE( OnlyHighest( members, HasMux ) ) << "on Tick " << i;;
    }
}

TEST_F( TestNegotiatedMultiplexer, TestSimulateTwoMemberSystemNobodyWantsTheMuxAndThenHighestExpires )
{
    NegotiatedMultiplexer members[]
    {
        NegotiatedMultiplexer{ HighPriority },
        NegotiatedMultiplexer{ NormalPriority }
    };

    for ( uint32_t i = 0; i < TicksForInitialWait + TicksForClaimingMux; i++ )
    {
        StepSimulation( members );
    }

    ASSERT_TRUE( OnlyHighest( members, WantMux ) );
    ASSERT_TRUE( OnlyHighest( members, HasMux ) );

    // Now that the Highest has the Mux, make both try to relinquish and ensure it
    // stays with the highest indefinitely:
    for ( uint32_t i = 0; i < ALotOfTicks; i++ )
    {
        for ( auto& member : members )
        {
            member.SetSuitability( false );
        }
        StepSimulation( members );
    }

    ASSERT_TRUE( None( members, WantMux ) );
    ASSERT_TRUE( OnlyHighest( members, HasMux ) );

    // Now, the Highest goes missing.
    // Remove the highest:
    NegotiatedMultiplexer& remainingMember = members[1];
    Span remainingMembers{ &members[1], &members[2] };

    // The remaining Mux should now go through the Peer expiry process as per normal, even though it doesn't want it:
    for ( uint32_t i = 0; i < TicksForExpiringPeer; i++ )
    {
        for ( auto& member : remainingMembers )
        {
            member.SetSuitability( false );
        }

        ASSERT_FALSE( remainingMember.WantMux() );
        ASSERT_FALSE( remainingMember.HasMux() );
        StepSimulation( remainingMembers );
    }

    for ( uint32_t i = 0; i < TicksForClaimingMux; i++ )
    {
        for ( auto& member : remainingMembers )
        {
            member.SetSuitability( false );
        }

        ASSERT_TRUE( remainingMember.WantMux() );
        ASSERT_FALSE( remainingMember.HasMux() );

        StepSimulation( remainingMembers );
    }

    EXPECT_TRUE( remainingMember.WantMux() );
    EXPECT_TRUE( remainingMember.HasMux() );

}