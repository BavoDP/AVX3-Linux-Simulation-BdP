#include "AVX3SystemModel/Layout/Source/AutoSource.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;


void Internal::ProcessUpdate( uint8_t identifier, BasePotentialSource* ppotentialSource,
                              BasePotentialSource* platched, BasePotentialSource* pdeputy,
                              AVX3PotentialSourceData& sourceData, SourceEvents& eventFlags )
{
    sourceData.ResetAge( identifier );

    // First come first served latching
    if ( platched == nullptr )
    {
        // Nothing latched - claim it!
        ppotentialSource->SetRole( PotentialSourceState::IsLatched );
        platched = ppotentialSource;
        eventFlags.LatchedSourceUpdated = true;
    }
    else if ( ppotentialSource == platched )
    {
        // This IS the Latched!
        eventFlags.LatchedSourceUpdated = true;
        if ( ppotentialSource->Condition() == PotentialSourceState::IsInvalid )
        {
            // Latched is now invalid, try to promote the Deputy
            if ( Internal::PromoteDeputyPotentialSource( pdeputy ) )
            {
                // Managed to promote the Deputy to the Latched - demote this to Deputy
                platched = pdeputy;
                ppotentialSource->SetRole( PotentialSourceState::IsDeputy );
                pdeputy = ppotentialSource;
                eventFlags.DeputySourceUpdated = true;
            }
        }
    }
    else if ( pdeputy == nullptr )
    {
        // There is a Latched but no Deputy
        // If the Latched is in bad state, try to promote the updated Potential
        if ( ( platched->Condition() != PotentialSourceState::IsOK ) &&
             Internal::PromoteDeputyPotentialSource( ppotentialSource ) )
        {
            // Managed to promote this Potential to the Latched
            eventFlags.LatchedSourceUpdated = true;
            // Demote the old (bad) Latched back to Deputy
            platched->SetRole( PotentialSourceState::IsDeputy );
            pdeputy = platched;
            platched = ppotentialSource;
            eventFlags.DeputySourceUpdated = true;
        }
        else
        {
            // Latched in OK state OR this Potential is no better, make updated Potential the Deputy
            ppotentialSource->SetRole( PotentialSourceState::IsDeputy );
            pdeputy = ppotentialSource;
            eventFlags.DeputySourceUpdated = true;
        }
    }
    else if ( ppotentialSource == pdeputy )
    {
        // This IS the deputy
        eventFlags.DeputySourceUpdated = true;
    }
    else
    {
        // Cannot happen...
    }

    Internal::UpdateEvents( platched, pdeputy, eventFlags );
}

void Internal::PromoteDeputyAndDemoteLatched( uint8_t identifier,
                                              BasePotentialSource* platched, BasePotentialSource* pdeputy,
                                              bool latchedUpdated, bool deputyUpdated,
                                              AVX3PotentialSourceData& sourceData, SourceEvents& eventFlags )
{
    sourceData.ResetAge( identifier );

    if ( Internal::PromoteDeputyPotentialSource( pdeputy ) )
    {
        // Successfully promoted Deputy to Latched
        eventFlags.LatchedSourceUpdated = true;

        if ( Internal::DemoteLatchedPotentialSource( platched ) )
        {
            // Successfully demoted Latched to Deputy
            eventFlags.DeputySourceUpdated = true;
        }
        // NOTE: swapped Latched and Deputy parameters is intentional - we've just swapped their roles!
        Internal::UpdateEvents( pdeputy, platched, eventFlags );
    }
    else
    {
        // We can't do any better, so hold the current roles and perform the normal eventFlag updates
        eventFlags.LatchedSourceUpdated = eventFlags.LatchedSourceUpdated || latchedUpdated;
        eventFlags.DeputySourceUpdated = eventFlags.DeputySourceUpdated || deputyUpdated;
        Internal::UpdateEvents( platched, pdeputy, eventFlags );
    }
}

void Internal::DoTick( uint8_t deputyIndex,
                       BasePotentialSource* platched, BasePotentialSource* pdeputy,
                       BasePotentialSource& potential1, BasePotentialSource& potential2,
                       AVX3PotentialSourceData& sourceData, SourceEvents& eventFlags )
{
    // Check the deputy first: If it's currently or about to be expired, we need to
    // allow the Latched source some overtime
    bool allowOvertime = false;
    if ( pdeputy == nullptr )
    {
        // There isn't a deputy, allow the latched source to go into overtime
        allowOvertime = true;
    }
    else
    {
        if ( pdeputy->Condition() == PotentialSourceState::IsOK )
        {
            if ( sourceData.Age( deputyIndex, pdeputy->State ) <= (uint32_t) sourceData.Timeout() )
            {
                // The deputy is still alive and well
                allowOvertime = false;
            }
            else
            {
                // The deputy is going to expire below, allow the latched source to go into overtime
                allowOvertime = true;
            }
        }
        else
        {
            // The deputy is not OK (it may have already expired), allow the latched source to go into overtime
            allowOvertime = true;
        }
    }

    // Check expiry for every Potential Source, except those never seen or already expired
    uint_fast8_t index = 0;
    for ( uint32_t i = 0; i < AVX3PotentialSourceData::Capacity; i++ )
    {
        static_assert( AVX3PotentialSourceData::Capacity == 2, "Implementation assumes no more than two potential sources" );
        auto& source = ( i == 0 ) ? potential1 : potential2;
        if ( ( source.Condition() != PotentialSourceState::IsNeverSeen ) &&
             ( source.Condition() != PotentialSourceState::IsExpired ) )
        {
            uint32_t timeout = sourceData.Timeout();
            if ( allowOvertime && ( &source == platched ) )
            {
                // There's no deputy and we're comparing the latched Source, give it a second wind
                timeout += sourceData.Overtime;
            }
            if ( sourceData.Age( index, source.State ) > timeout )
            {
                source.SetCondition( PotentialSourceState::IsExpired );
                source.SetRole( PotentialSourceState::IsUnassigned );
            }
        }
        index++;
    }

    if ( ( platched != nullptr ) && ( platched->Condition() == PotentialSourceState::IsExpired ) )
    {
        // Latched is now expired and Role has already been cleared to 'Unassigned' above
        // Try to promote a Deputy (if there is one)
        if ( Internal::PromoteDeputyPotentialSource( pdeputy ) )
        {
            // Deputy is now the Latched - meaning we don't have a Deputy any more
            // Correct our pointers for updating Events...
            platched = pdeputy;
            pdeputy = nullptr;
        }
    }

    Internal::UpdateEvents( platched, pdeputy, eventFlags );
}
