#include "AVX3SystemModel/Layout/Source/AutoSource.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;

bool Internal::PromoteDeputyPotentialSource( BasePotentialSource* pdeputy )
{
    // Try to promote the provided 'Deputy'
    if ( ( pdeputy != nullptr ) && ( pdeputy->Condition() == PotentialSourceState::IsOK ) )
    {
        // Promote Deputy to Latched
        pdeputy->SetRole( PotentialSourceState::IsLatched );
        return true;
    }
    return false;
}

bool Internal::DemoteLatchedPotentialSource( BasePotentialSource* platched )
{
    // Try to demote the provided 'Latched'
    if ( platched != nullptr )
    {
        // Demote Latched to Deputy
        platched->SetRole( PotentialSourceState::IsDeputy );
        return true;
    }
    return false;
}

void Internal::UpdateEvents( BasePotentialSource* platched, BasePotentialSource* pdeputy, SourceEvents& eventFlags )
{
    // Post-update setting of flags according to Latched & Deputy validity
    if ( platched != nullptr )
    {
        // NOTE that only ONE of these can be true - a PotentialSource cannot be BOTH Invalid and Expired...
        if ( platched->Condition() == PotentialSourceState::IsInvalid )
        {
            eventFlags.LatchedSourceInvalidated = true;
        }
        if ( platched->Condition() == PotentialSourceState::IsExpired )
        {
            eventFlags.LatchedSourceExpired = true;
        }
    }
    else
    {
        eventFlags.LatchedSourceInvalidated = true;
        eventFlags.LatchedSourceExpired = true;
    }

    if ( pdeputy != nullptr )
    {
        // NOTE that only ONE of these can be true - a PotentialSource cannot be BOTH Invalid and Expired...
        if ( pdeputy->Condition() == PotentialSourceState::IsInvalid )
        {
            eventFlags.DeputySourceInvalidated = true;
        }
        if ( pdeputy->Condition() == PotentialSourceState::IsExpired )
        {
            eventFlags.DeputySourceExpired = true;
        }
    }
    else
    {
        eventFlags.DeputySourceInvalidated = true;
        eventFlags.DeputySourceExpired = true;
    }
}

SourceStatus Internal::DetermineStatus( BasePotentialSource& potentialSource1, BasePotentialSource& potentialSource2,
                                        AVX3PotentialSourceData& sourceData )
{
    //     [0]     |     [1]     | Status
    // -----------------------------------------------
    //     OK      |     OK      | OK
    //     OK      |   Invalid   | Lost Redundancy
    //     OK      |   Expired   | Lost Redundancy
    //     OK      |  Never Seen | Never Redundant
    //   Invalid   |     OK      | Lost Redundancy
    //   Invalid   |   Invalid   | Lost Functionality
    //   Invalid   |   Expired   | Lost Functionality
    //   Invalid   |  Never Seen | Lost Functionality
    //   Expired   |     OK      | Lost Redundancy
    //   Expired   |   Invalid   | Lost Functionality
    //   Expired   |   Expired   | Lost Functionality
    //   Expired   |  Never Seen | Lost Functionality
    //  Never Seen |     OK      | Never Redundant
    //  Never Seen |   Invalid   | Lost Functionality
    //  Never Seen |   Expired   | Lost Functionality
    //  Never Seen |  Never Seen | Never Functional

    // First, determine what's what...
    uint_fast8_t numFunctional = 0;
    uint_fast8_t numSeen = 0;
    bool isLocal = false;

    for ( uint_fast8_t i = 0; i < AVX3PotentialSourceData::Capacity; i++ )
    {
        static_assert( AVX3PotentialSourceData::Capacity == 2, "Implementation assumes no more than two potential sources" );
        auto& potentialSource = ( i == 0 ) ? potentialSource1 : potentialSource2;
        if ( potentialSource.Condition() == PotentialSourceState::IsOK )
        {
            numFunctional += 1;
            numSeen += 1;
        }
        else if ( potentialSource.Condition() != PotentialSourceState::IsNeverSeen )
        {
            numSeen += 1;
        }
        else
        {
            // Don't count as anything - we don't need to know...
        }
        if ( ( potentialSource.Role() == PotentialSourceState::IsLatched ) &&
             ( sourceData.Identifiers[i] == AVX3PotentialSourceData::LocalIdentifier ) )
        {
            // Source is being updated from LocalNetwork and is considered Never Redundant
            isLocal = true;
        }
    }
    // ALL paths set 'result'... Cppcheck told me so...
    SourceStatus result;
    // Now translate what's what into an overall 'Status'...
    if ( numSeen == 0 )
    {
        // Never seen nuffink = Never Functional
        result = SourceStatus::NeverFunctional;
    }
    else if ( numSeen == 1 )
    {
        if ( numFunctional == 1 )
        {
            // Only seen 1 and it's currently 'OK' = Never Redundant
            result = SourceStatus::NeverRedundant;
        }
        else
        {
            // Only seen 1 but it's currently not 'OK' = Lost Functionality
            // Yes - this IS what happens if we only ever see one Potential Source and it's always 'Invalid'. That's the way it's always been...
            result = SourceStatus::LostFunctionality;
        }
    }
    else
    {
        // 'numSeen' > 1
        if ( numFunctional > 1 )
        {
            // We have a spare and both are 'OK' = OK
            result = SourceStatus::OK;
        }
        else if ( numFunctional == 1 )
        {
            if ( isLocal )
            {
                // Source is being updated from LocalNetwork and is considered Never Redundant
                result = SourceStatus::NeverRedundant;
            }
            else
            {
                // We have a spare but it's currently not 'OK' = Lost Redundancy
                result = SourceStatus::LostRedundancy;
            }
        }
        else
        {
            // We've seen multiple but currently none are OK = Lost Functionality
            // Yes - this IS what happens if both Potential Sources are always 'Invalid'. That's the way it's always been...
            result = SourceStatus::LostFunctionality;
        }
    }

    return result;
}

uint_fast8_t Internal::FindPotentialSourceIndex( uint_fast8_t identifier, const AVX3PotentialSourceData& candidateSourceData )
{
    uint_fast8_t index = 0;
    for ( auto& candidate : candidateSourceData.Identifiers )
    {
        if ( candidate == identifier )
        {
            return index;
        }
        index++;
    }
    return UINT8_MAX;
}

