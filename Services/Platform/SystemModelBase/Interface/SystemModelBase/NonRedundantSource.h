/// A singly-redundant source which stores its own value
///

#pragma once

#include <type_traits>

#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"

#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/PotentialSource.h"


namespace HamJet::Models::System
{

template<typename SystemModelT, uint32_t ModelTickPeriod>
using NonRedundantSourceData = PotentialSourceData<SystemModelT, 1, ModelTickPeriod>;

template<typename SourceDataT, typename T, bool CheckValidity = false>
class NonRedundantSource : public GenericSource<T>
{
// PENDING - static_assert that SourceDataT is a specialisation of NonRedundantSourceData
public:
    // The Value( T fallback ) implementation from ValuedModelItem (our base) is used in the implementation of this class and its inheritors.
    // Due to two-phase name lookup, it will not be found unless we either introduce a using for it here (telling the compiler
    // to wait until substituting T into our Base to find it) or use this-> for the same effect. Otherwise the compiler assumes
    // that Value( fallback ) does not depend on the type T, and therefore doesn't look in the base class on the first pass, fails to
    // to find it, and then gives up.
    using ValuedModelItem<T>::Value;


    NonRedundantSource( HamJet::Types::HJTypes::DiagnosticCode id = HamJet::Types::HJTypes::DiagnosticCode::None ) :
        GenericSource<T>( id ),
        _source{},
        _sourceData{},
        _status{ SourceStatus::NeverFunctional }
    {
        // Non-redundant Source only has ONE Source and doesn't need to differentiate with Identifiers.
        // So we use a dummy value (which can be anything really).
        static_assert( SourceDataT::Capacity == 1 );
        _sourceData.Identifiers[0] = _DummyIdentifier;
    }

    void Update( const T& value, SourceEvents& eventFlags )
    {
        // Event Flags are only set here, never cleared, so that many different Updates can be called using the same set of Flags

        if ( this->_status == SourceStatus::Disabled )
        {
            // Don't update the source or event Flags
        }
        else
        {
            // Update the source and re-set the Age
            _source.Value = value;
            // Non-redundant Source only has ONE Source and doesn't need to differentiate with Identifiers.
            // So we use a dummy value (which can be anything really).
            _sourceData.ResetAge( _DummyIdentifier );

            if constexpr ( CheckValidity )
            {
                if ( HamJet::Types::IsValid( _source.Value ) )
                {
                    _source.SetCondition( PotentialSourceState::IsOK );
                }
                else
                {
                    _source.SetCondition( PotentialSourceState::IsInvalid );
                }
            }
            else
            {
                _source.SetCondition( PotentialSourceState::IsOK );
            }

            _source.SetRole( PotentialSourceState::IsLatched );
            eventFlags.LatchedSourceUpdated = true;

            UpdateEvents( eventFlags );
            DetermineStatus();
        }
    }


    void Tick( SourceEvents& eventFlags )
    {
        // Only tick the source if it isn't disabled
        if ( _status != SourceStatus::Disabled )
        {
            // Check expiry of the source
            if ( ( _source.Condition() != PotentialSourceState::IsNeverSeen ) &&
                 ( _source.Condition() != PotentialSourceState::IsExpired ) )
            {
                uint32_t age = _sourceData.Age( 0, _source.State );
                if ( age > _sourceData.Timeout() )
                {
                    _source.SetCondition( PotentialSourceState::IsExpired );
                }
            }
            _sourceData.Tick();

            UpdateEvents( eventFlags );
            DetermineStatus();
        }
    }

    SourceStatus Status() const override { return _status; }

    void SetEnabled( bool enabled ) override
    {
        if ( enabled )
        {
            if ( this->_status == SourceStatus::Disabled )
            {
                // We're moving from disabled to enabled ...
                this->_status = SourceStatus::NeverFunctional;

                _source.State = PotentialSourceState::Default;
            }
            else
            {
                // We're currently enabled - Do Nothing
            }
        }
        else
        {
            this->_status = SourceStatus::Disabled;
            // Potential Sources won't have their states updated because we won't Tick or Update while Disabled
            // so Invalidate the Potential Sources now
            // NOTE that by setting the Condition to 'IsInvalid' any Disabled Sources `Value()` functions will revert to the "fallback".
            _source.SetCondition( PotentialSourceState::IsInvalid );
            _source.SetRole( PotentialSourceState::IsUnassigned );
        }
    }

protected:
    std::optional<T> Value() const override
    {
        if ( this->IsDysfunctional() || ( _source.Condition() != PotentialSourceState::IsOK ) )
        {
            return std::nullopt;
        }
        else
        {
            return _source.Value;
        }
    }

private:
    void UpdateEvents( SourceEvents& eventFlags )
    {
        // NOTE that only ONE of these can be true - a PotentialSource cannot be BOTH Invalid and Expired...
        if ( _source.Condition() == PotentialSourceState::IsInvalid )
        {
            eventFlags.LatchedSourceInvalidated = true;
        }
        if ( _source.Condition() == PotentialSourceState::IsExpired )
        {
            eventFlags.LatchedSourceExpired = true;
        }
    }

    void DetermineStatus()
    {
        switch ( _source.Condition() )
        {
        case PotentialSourceState::IsOK:
            _status = SourceStatus::OK;
            break;
        case PotentialSourceState::IsInvalid:
        case PotentialSourceState::IsExpired:
            _status = SourceStatus::LostFunctionality;
            break;
        case PotentialSourceState::IsNeverSeen:
            _status = SourceStatus::NeverFunctional;
            break;
        case PotentialSourceState::IsDeputy:
        case PotentialSourceState::IsUnassigned:
        default:
            _DEBUG_ASSERT_( false );
            _status = SourceStatus::Error;
        }
    }
    PotentialSource<T> _source;
    SourceDataT _sourceData;
    // Just needs to not be the 'Uninitialised' value
    static constexpr uint8_t _DummyIdentifier = 0;
    SourceStatus _status;
};

// A NonRedundantSource with a "basic" DiagnosticValue override.
// This just casts the Value to uint16_t if functional, otherwise returns the Default<> for the Type.
// This means that T must have a Default specialisation to work with this class (defined in the .xml)
template<typename SourceDataT, typename T, bool CheckValidity = false>
class BasicNonRedundantSource : public HamJet::Models::System::NonRedundantSource<SourceDataT, T, CheckValidity>
{
public:
    using HamJet::Models::System::NonRedundantSource<SourceDataT, T>::NonRedundantSource;

    uint16_t DiagnosticValue() const override
    {
        // floats will always be truncated anyway, so don't complain about that
        static_assert( ( sizeof( T ) <= sizeof( uint16_t ) ) || ( std::is_floating_point_v<T> ),
                       "Need to introduce large Diagnostic Value handling to avoid truncation" );
        return static_cast<uint16_t>( this->Value( HamJet::Types::Default<T>() ) );
    }
};

// A NonRedundantSource with a "flags" DiagnosticValue override.
// Designed for use with HamJet::RTE::Collections::Flags classes - as long as they are 16 bits of less!.
// This casts the *underlying* Flags Value to uint16_t if functional, otherwise returns an Empty set of Flags.
// Note that this will ignore any Default<>, if specified, for the FlagsID type, as it doesn't make much sense
// to say that any flag is asserted as a fallback.
template<typename SourceDataT, typename FlagsT, bool CheckValidity = false>
class FlagsNonRedundantSource : public HamJet::Models::System::NonRedundantSource<SourceDataT, FlagsT, CheckValidity>
{
public:
    using HamJet::Models::System::NonRedundantSource<SourceDataT, FlagsT>::NonRedundantSource;

    uint16_t DiagnosticValue() const override
    {
        // Special handling: Get the Flags Value out of the Source, with a fallback being an Empty set of Flags.
        // Then return the uint16_t (or smaller) value of the Flags.
        static_assert( sizeof( typename FlagsT::BaseT ) <= sizeof( uint16_t ),
                       "Need to introduce large Diagnostic Value handling to avoid truncation" );
        return this->Value( FlagsT{} ).Value();
    }
};

// A NonRedundantSource for which diagnostics aren't supported
// Calls to DiagnosticValue will return UINT16_MAX
template<typename SourceDataT, typename T, bool CheckValidity = false>
class UnDiagnosableNonRedundantSource : public HamJet::Models::System::NonRedundantSource<SourceDataT, T, CheckValidity>
{
public:
    using HamJet::Models::System::NonRedundantSource<SourceDataT, T>::NonRedundantSource;

    uint16_t DiagnosticValue() const override
    {
        return UINT16_MAX;
    }
};

}
