#pragma once

#include <stdint.h>

#include "HamRTime/Timing/SystemTick.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HamRTime/Patterns/Visitor.h"
#include "IModelItem.h"

namespace HamJet::Models::System
{
    /// Possible states of a Source's Potential Sources
    /// Definition of State = "the particular condition that someone or something is in at a specific time"
    enum PotentialSourceState : uint8_t
    {
        // 'Condition' States - a Potential Source can only be ONE of these at a time
        IsOK = 0x00,
        IsNeverSeen = 0x01,
        IsExpired = 0x02,
        IsInvalid = 0x03,
        Condition = 0x03,

        // 'Role' States - a Potential Source can only be ONE of these at a time
        IsLatched = 0x00,
        IsDeputy = 0x10,
        IsUnassigned = 0x30,
        Role = 0x30,

        Default = IsUnassigned + IsNeverSeen
    };

    struct BasePotentialSource
    {
    public:
        BasePotentialSource() : State( PotentialSourceState::Default )
        { }

        PotentialSourceState State;

        // Helper functions to set & access the two parts of a Potential Source's state (Condition and Role).
        void SetCondition( PotentialSourceState condition )
        {
            State = (PotentialSourceState)WRITE_BITS( State, PotentialSourceState::Condition, condition );
        }

        PotentialSourceState Condition() const
        {
            return (PotentialSourceState)(State & PotentialSourceState::Condition);
        }

        void SetRole( PotentialSourceState role )
        {
            State = (PotentialSourceState)WRITE_BITS( State, PotentialSourceState::Role, role );
        }

        PotentialSourceState Role() const
        {
            return (PotentialSourceState)(State & PotentialSourceState::Role);
        }

    };


    /// A possible source of a Source's information. One of these will become the definitive
    /// (the 'Latched') source and will provide the current value of the system attribute.
    /// Having two Potential Sources makes a Source dual-redundant. Having three would make it
    /// triple-redundant, etc.
    ///
    template<typename T>
    struct PotentialSource : public BasePotentialSource
    {
    public:
        PotentialSource() :
            BasePotentialSource(),
            Value()
        { }

        T Value;
    };


/// Data about the possible sources of a Source's information.
/// The SystemModelT is a tag type to ensure separate instantiation
/// for different types of system model so that the static _timeOfLastModelTick
/// member is unique for each model type.
///
template<typename SystemModelT, uint32_t CapacityParam, uint32_t ModelTickPeriod>
struct PotentialSourceData
{
public:
    PotentialSourceData( uint16_t timeout = DefaultTimeout,
                         uint16_t overtime = DefaultOvertime ) :
        Overtime( overtime ),
        _timeout( timeout )
    {
        // There isn't really a 'None' value here - BUT WE NEED ONE so that we don't accidentally assume an unused
        // Identifier is actually the droid we're looking for. It is not possible to check for the Source being
        // 'Never Seen' as that falls down with Grouped Sources.
        // So we initialise to an unlikely value - this *should* be unused...
        for ( auto& identifier : Identifiers )
        {
            identifier = UninitialisedIdentifier;
        }
    }

    /// A special value to signify that this Potential Source is the one populated by a class
    /// local to this application, as opposed to over a network or IPC.
    static constexpr uint8_t LocalIdentifier = 0;

    /// A special value to signify that this Potential Source is uninitialised and has never been assigned.
    /// Used to prevent newly constructed Potential Sources being misinterpreted as already assigned.
    static constexpr uint8_t UninitialisedIdentifier = 0xFF;

    /// The rule of thumb is that the timeout should be 3x the slowest update rate
    /// As most of our messages are 1s or on change, the default is 3s.
    static constexpr uint16_t DefaultTimeout = 3000;

    /// If the Latched Source has no Deputy and the Timeout expires, the Source can go into
    /// overtime before unlatching and going NonFunctional. This is to handle Sources that can
    /// take longer to restore functionality, for example during Leadership transfers
    static constexpr uint16_t DefaultOvertime = 0;

    static constexpr uint32_t Capacity = CapacityParam;

    uint16_t Timeout() const { return _timeout; }

    /// Exists to change the timeout when SystemFunctions go between In-Control and Not-In-Control.
    ///
    void SetTimeout( uint16_t timeout )
    {
        if ( _timeout > timeout )
        {
            // Reset the ages when shortening the timeout to avoid instantly expiring without giving the
            // Source Node a chance to adapt to the new expected rate.
            // Note that this will not un-expire already expired Sources, it will just give
            // Functional Sources some extra time. http://hamctl/trac/ticket/7295
            // Note that this function is called repeatedly even when the timeout hasn't changed, so only
            // reset the age on an actual change to avoid removing Source Expiry entirely for these sources.
            for ( auto& ageInTicks : AgesInTicks )
            {
                ageInTicks = DetermineUpdateAgeInTicks();
            }
        }

        _timeout = timeout;
    }

    uint16_t Overtime;
    uint8_t Identifiers[Capacity];
    uint8_t AgesInTicks[Capacity];


    // From old 'PotentialSource'...
    uint32_t Age( uint_fast8_t index, PotentialSourceState state ) const
    {
        return ( ( state & PotentialSourceState::Condition ) == PotentialSourceState::IsNeverSeen ) ? UINT32_MAX
            : AgesInTicks[index] * ModelTickPeriod;
    }

    void ResetAge( uint8_t identifier )
    {
        // PotentialSource has been updated - Re-set the Age
        for ( uint_fast8_t i = 0; i < Capacity; i++ )
        {
            if ( Identifiers[i] == identifier )
            {
                AgesInTicks[i] = DetermineUpdateAgeInTicks();
                break;
            }
        }
    }

    void Tick()
    {
        // Advance the age of ALL Potential Sources - individual Sources decide if they are expired or not.
        for ( auto& ageInTicks : AgesInTicks )
        {
            if ( ageInTicks < ( UINT8_MAX - 1 ) )
            {
                ageInTicks++;
            }
        }
    }

    /// Record the time (in System Ticks) of THIS System Model 'Tick'.
    /// System Model should call this at the *start* of the Tick as the end time can vary.
    ///
    /// This is used in 'Update' to determine whether an update belongs to the previous
    /// Model 'Tick', or to the next one, This effectively gives us half-Tick resolution
    /// on expiries (as Sources only ever expire on a 'Tick').
    ///
    static void RecordTimeOfModelTick()
    {
        _timeOfLastModelTick = HamJet::RTE::Timing::SystemTick::GetTickCount();
    }

private:
    /// Return the time (in System Ticks) since the last System Model 'Tick' was recorded.
    ///
    /// This is used in 'ResetAge' to determine whether an update belongs to the previous
    /// Model 'Tick', or to the next one, This effectively gives us half-Tick resolution
    /// on expiries (as Sources only ever expire on a 'Tick').
    ///
    static uint32_t TimeSinceLastModelTick()
    {
        return HamJet::RTE::Timing::SystemTick::GetTickCount() - _timeOfLastModelTick;
    }

    /// Determine whether a 'ResetAge' should be counted as part of the next 'Tick', or the
    /// previous one.
    /// This effectively gives us half-Tick resolution on expiries (as Sources only ever
    /// expire on a 'Tick').
    ///
    static uint8_t DetermineUpdateAgeInTicks()
    {
        if ( TimeSinceLastModelTick() >= ( ModelTickPeriod / 2 ) )
        {
            // Count as 'brand new' at next Tick
            return 0;
        }
        else
        {
            // Age to being part of previous Tick - allows half-period Age accuracy
            return 1;
        }
    }

    /// The global time that the System Model identified by SystemModelT was last updated.
    /// This is used in 'Update' to determine whether an update belongs to the previous
    /// model 'Tick', or to the next one, This effectively gives us half-Tick resolution
    /// on expiries (as Sources only ever expire on a 'Tick').
    static inline uint32_t _timeOfLastModelTick = 0;

    uint16_t _timeout;

};


template<typename T>
struct HasBoundUnit
{
private:
    template<class U>
    static std::true_type Test( decltype( &U::BoundUnit ) );

    template<class U>
    static std::false_type Test( ... );

public:
    static constexpr bool value = decltype(Test<T>(0))::value;
};

// Helper function that wraps up the pulling of 'Updated' Triggers for (sets of) Sources that are bound to System Functions.
//
template<typename SystemFunctionT>
void PullUpdatedTriggerIfRelevant( void( *UpdatedTrigger )( SystemFunctionT& owner, const SourceEvents& eventFlags ),
                                    SystemFunctionT& owner,
                                    const SourceEvents& eventFlags,
                                    bool armed = true )
{
    // We're only ever interested in changes to the Latched Source...
    bool pull = armed &&
        ( eventFlags.LatchedSourceUpdated || eventFlags.LatchedSourceExpired );

    if constexpr ( HasBoundUnit<SystemFunctionT>::value )
    {
        // IF this is a SystemFunctionT with a BoundUnit, it MUST be bound to a Unit
        pull = pull && ( owner.BoundUnit() != nullptr ) ;
    }
    if ( pull )
    {
        UpdatedTrigger( owner, eventFlags );
    }
}

// Helper function that wraps up the pulling of 'Updated' Triggers for UNBOUND (global) (sets of) Sources.
//
template<typename SystemFunctionT>
void PullUpdatedTriggerIfRelevant( void( *UpdatedTrigger )( const SourceEvents& eventFlags ),
                                    const SourceEvents& eventFlags,
                                    bool armed = true )
{
    // We're only ever interested in changes to the Latched Source...
    bool pull = armed &&
        ( eventFlags.LatchedSourceUpdated || eventFlags.LatchedSourceExpired );

    if ( pull )
    {
        UpdatedTrigger( eventFlags );
    }
}

// Helper function for updating an array of Sources from an array of Values.
// The size of the two arrays must be identical.
template<typename SourceT, uint32_t N, typename ValueT>
void UpdateArray( SourceT( &sources )[N], ValueT( &values )[N], uint8_t sourceNetwork, SourceEvents& status )
{
    uint32_t index = 0;
    for ( auto& source : sources )
    {
        source.Update( values[index], sourceNetwork, status );
        index++;
    }
}

// Helper function for ticking all items in an array of Sources.
template<typename SourceT, uint32_t N>
void TickArray( SourceT( &sources )[N], SourceEvents& status )
{
    for ( auto& source : sources )
    {
        source.Tick( status );
    }
}

// Helper function for visiting all items in an array of Sources.
// Just like IVisitor::Visit, returns whether the visitor wishes to continue.
// Does not visit all items in the array if the visitor indicates completion midway through.
template<typename SourceT, uint32_t N>
bool HostInArray( SourceT( &sources )[N], HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    for ( auto& source : sources )
    {
        if ( !visitor.Visit( source ) )
        {
            return false;
        }
    }
    return true;
}

}
