/// A class to check whether the classes in this Node are Synchronised with the Active Node.
/// Used so that a Leader doesn't go Standby before it is satisfied that the Active Leader is synchronised,
/// and therefore Members that are latched to this Node don't experience any step change.
///
/// Note that most Synchronisation is passive, it relies on both Leader Nodes doing the same thing with the same information.
/// The actual Synchronisation is left up to the individual classes that manage each aspect that must be Synchronised.
///
/// The implementation of this class is Node specific.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Types/Types.h"
#include "AVX3SystemModel/Layout/Source/Source.h"
#include "HJDataUtilities/Utilities.h"
#include "HamRTime/Math/Math.h"

// Defines

// Types

namespace AVX3
{
class Synchronisation
{
public:
    static bool AllCriticalFunctionsAreSynchronised( HamJet::Types::AVX3Types::Group group );

    /// Check whether value is equal to the peer source
    ///
    template <typename T>
    static bool ValueIsAligned( const T& local, std::optional<T> peer )
    {
        // Assume NOT aligned if the Peer is non-functional.
        // We used to treat this as aligned but it caused problems when re-combining a split system.
        // See HLDM[630].
        // See AVX3GroupRelationshipActivities_v3.vsd -> STM:LeaderStateMachine
        if ( peer.has_value() )
        {
            return ( local == peer.value() );
        }
        return false;
    }

    /// Check whether value is equal to the peer source
    ///
    template <typename T>
    static bool ValueIsAligned( std::optional<T> local, std::optional<T> peer )
    {
        // Assume NOT aligned if the Local is non-functional.
        // We used to treat this as aligned but it caused problems when re-combining a split system.
        // See HLDM[630].
        // See AVX3GroupRelationshipActivities_v3.vsd -> STM:LeaderStateMachine
        if ( local.has_value() )
        {
            return ValueIsAligned( local.value(), peer );
        }
        return false;
    }

    template <typename T>
    static bool ValueIsAligned( const T& value, std::optional<T> peer, T alignmentThreshold )
    {
        // Assume NOT aligned if the Peer is non-functional.
        // We used to treat this as aligned but it caused problems when re-combining a split system.
        // See HLDM[630].
        // See AVX3GroupRelationshipActivities_v3.vsd -> STM:LeaderStateMachine
        if ( peer.has_value() )
        {
            T mine = HamJet::Data::Utilities::ClampToNominalLimits( value );
            T theirs = HamJet::Data::Utilities::ClampToNominalLimits( peer.value() );

            return HamJet::RTE::Math::Equals( mine, theirs, alignmentThreshold );
        }
        return false;
    }

    template <typename T>
    static bool ValueIsAligned( std::optional<T> local, std::optional<T> peer,
                                T alignmentThreshold )
    {
        if ( local.has_value() )
        {
            return ValueIsAligned( local.value(), peer, alignmentThreshold );
        }
        // If the local source is not functional then it is better to assume that we are aligned
        // This is treated differently then if the peer source is not functional
        // See AVX3GroupRelationshipActivities_v3.vsd -> STM:LeaderStateMachine
        // Adam 09/03/17: Treat as aligned
        return true;
    }

    /// Check whether the Latched and Deputy values of a single Source are equal
    ///
    template <typename T>
    static bool SourceLatchedAndDeputyValuesAreEqual( const HamJet::Models::SystemModels::AVX3::Source<T>& source )
    {
        return ValueIsAligned( source.Latched(), source.Deputy() );
    }

    // These Alignment Thresholds are bidirectional, meaning we will accept +/- 10%.
    // Note both of these are with respect to -100..+100% demands, meaning this is +/- 5% of the full span
    // of a lever
    static constexpr auto ReverseAlignmentThresholdPercent = HamJet::Types::HJTypes::PercentageBipolar::FromConstant( 10 );
    static constexpr auto SteeringAlignmentThresholdPercent = HamJet::Types::HJTypes::PercentageBipolar::FromConstant( 10 );
    // Throttle Demands are Unipolar
    static constexpr auto ThrottleAlignmentThresholdPercent = HamJet::Types::HJTypes::PercentageUnipolar::FromConstant( 5 );

    static constexpr auto RemoteXDemandAlignmentThresholdPercent = HamJet::Types::HJTypes::PercentageBipolar::FromConstant( 10 );
    static constexpr auto RemoteYDemandAlignmentThresholdPercent = HamJet::Types::HJTypes::PercentageBipolar::FromConstant( 10 );

private:
    // Nothing... yet
};

}
// namespace AVX3

// Global data

// Macros

// Functions
