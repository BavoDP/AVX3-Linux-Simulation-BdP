/// A DUAL-redundant Source of information held by a System Model entity that can be updated,
/// ticked (aged), and expired.
///
/// This is the gubbins of the magic that makes a Source "Updatable" and tracks the two
/// potential sources of the actual current value.
///

#pragma once

// Includes
#include "Source.h"

#include "HamRTime/Timing/SystemTick.h"
#include "HJDataUtilities/BitArithmetic.h"

#include "SystemModelBase/PotentialSource.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{

    /// Expected Tick period for the Model (and effectively ALL Sources) in System Ticks.
    static const uint32_t ModelTickPeriod = 100;

    // Forward define for the AVX3SystemModel::SystemModel class so we can
    // use it as a tag below
    class SystemModel;

    // Yes, this does import these names into this namespace for anyone including this header,
    // but it saves a lot of typing!
    using HamJet::Models::System::BasePotentialSource;
    using HamJet::Models::System::PotentialSource;
    using HamJet::Models::System::PotentialSourceState;

    /// Potential source data for a dual-redundant AVX3 source
    /// Gets matched to a set of PotentialSources.
    using AVX3PotentialSourceData = HamJet::Models::System::PotentialSourceData<SystemModel, 2, ModelTickPeriod>;

    namespace Internal
    {
        // We implement these as free namespace functions rather than as part of AutoSource
        // because they have large code size, and as template class methods they would
        // get duplicated for every single template instantiation of AutoSource.
        // This gives a significant (25K on the CCU) reduction in code size.
        // Not intended for usage outside the implementation of AutoSource

        bool PromoteDeputyPotentialSource( BasePotentialSource* pdeputy );
        bool DemoteLatchedPotentialSource( BasePotentialSource* platched );

        // Update the Event Flags for 'Invalid' and 'Expired' events
        void UpdateEvents( BasePotentialSource* platched, BasePotentialSource* pdeputy, SourceEvents& eventFlags );

        // Determine the overall Source Status from the Condition of the Potential Sources
        SourceStatus DetermineStatus( BasePotentialSource& potentialSource1, BasePotentialSource& potentialSource2,
                                             AVX3PotentialSourceData& sourceData );

        uint_fast8_t FindPotentialSourceIndex( uint_fast8_t identifier, const AVX3PotentialSourceData& sourceData );
    }



    /// The base class for the implementation of ALL types of Sources in the Model.
    /// These cannot be constructed directly - only as part of an inheriting class.
    ///
    template<typename T, typename TargetT = uint8_t>
    class UpdatableSource : public Source<T, TargetT>
    {
    public:

        // Interface for updating the Source.
        // NOTE: These are exactly the same signature as AutoListSource<T>.
        // We would actually prefer these to be in a separate Interface to enforce the consistency (such as an IUpdatableSource<T> perhaps).
        // But that would incur another virtual-function-table pointer in each and every Source instance. This can get quite RAM-hungry in
        // Applications with many Sources (such as the VCUControl).
        virtual void Update( const T& value, uint8_t identifier, SourceEvents& eventFlags ) = 0;
        virtual void Tick( SourceEvents& eventFlags ) = 0;

        // NOTE: Constructors are in the 'protected' section further down

        std::optional<T> Latched() const override
        {
            const PotentialSource<T>* platched = FindPotentialSource( PotentialSourceState::IsLatched );
            if ( ( platched == nullptr ) ||
                 ( platched->Condition() != PotentialSourceState::IsOK ) )
            {
                return std::nullopt;
            }
            return platched->Value;
        }

        std::optional<T> LatchedEvenIfInvalid() const override
        {
            const PotentialSource<T>* platched = FindPotentialSource( PotentialSourceState::IsLatched );
            if ( ( platched != nullptr ) &&
                 ( ( platched->Condition() == PotentialSourceState::IsOK ) ||
                   ( platched->Condition() == PotentialSourceState::IsInvalid ) ) )
            {
                return platched->Value;
            }
            return std::nullopt;
        }

        std::optional<T> Deputy() const override
        {
            const PotentialSource<T>* pdeputy = FindPotentialSource( PotentialSourceState::IsDeputy );
            if ( ( pdeputy == nullptr ) ||
                 ( pdeputy->Condition() != PotentialSourceState::IsOK ) )
            {
                return std::nullopt;
            }
            return pdeputy->Value;
        }

        /// Set the Timeout to a new period. Will take effect on the next Tick.
        /// Exists to change the timeout when SystemFunctions go between In-Control and Not-In-Control.
        void SetTimeout( uint16_t time )
        {
            GetPotentialSourceData().SetTimeout( time );
        }

        void SetOvertime( uint16_t time )
        {
            GetPotentialSourceData().Overtime = time;
        }

        /// 'Enable'/'Disable' this Source.
        /// Note: Disabled sources will silently refuse an Update()
        void SetEnabled( bool enabled ) override
        {
            if ( enabled )
            {
                if ( this->_status == SourceStatus::Disabled )
                {
                    // We're moving from disabled to enabled ...
                    this->_status = SourceStatus::NeverFunctional;

                    for ( auto& sources : _potentialSources )
                    {
                        sources.State = PotentialSourceState::Default;
                    }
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
                // so Invalidate any Potential Sources now
                // NOTE that by setting the Condition to 'IsInvalid' any Disabled Sources will return `nullopt` for `Latched()`, and
                // so `Value()` functions will revert to the "fallback".
                for ( auto& sources : _potentialSources )
                {
                    sources.SetCondition( PotentialSourceState::IsInvalid );
                    sources.SetRole( PotentialSourceState::IsUnassigned );
                }
            }
        }

    protected:
        // Constructors are 'protected' as these can only be instantiated by an inheriting class

        // Require a DiagnosticCode for ALL Sources.
        // If not known (or not feasible to set) at construction time, construct with
        //  HamJet::Types::AVX3Types::DiagnosticCode::None explicitly.
        UpdatableSource( HamJet::Types::AVX3Types::DiagnosticCode id ) :
            Source<T, TargetT>( id )
        { }

        virtual AVX3PotentialSourceData& GetPotentialSourceData() = 0;
        virtual const AVX3PotentialSourceData& GetPotentialSourceData() const = 0;

        PotentialSource<T>* FindPotentialSource( uint_fast8_t identifier );
        PotentialSource<T>* FindPotentialSource( PotentialSourceState role );
        const PotentialSource<T>* FindPotentialSource( uint_fast8_t identifier ) const;
        const PotentialSource<T>* FindPotentialSource( PotentialSourceState role ) const;
        uint_fast8_t FindPotentialSourceIndex( PotentialSourceState role ) const;
        PotentialSource<T>* AddNewPotentialSource( uint_fast8_t identifier );

        PotentialSource<T> _potentialSources[AVX3PotentialSourceData::Capacity];

    };


    template<typename T, typename TargetT>
    PotentialSource<T>* UpdatableSource<T, TargetT>::FindPotentialSource( uint_fast8_t identifier )
    {
        // This is no different than the const version, except that it needs to return a pointer to a mutable PotentialSource.
        // We know that the actual PotentialSource being pointed to is not declared const, so we're OK to const_cast it away and
        // avoid duplicating the logic.
        const UpdatableSource<T, TargetT>* pthis = this;
        return const_cast<PotentialSource<T>*>( pthis->FindPotentialSource( identifier ) );
    }

    template<typename T, typename TargetT>
    PotentialSource<T>* UpdatableSource<T, TargetT>::FindPotentialSource( PotentialSourceState role )
    {
        // This is no different than the const version, except that it needs to return a pointer to a mutable PotentialSource.
        // We know that the actual PotentialSource being pointed to is not declared const, so we're OK to const_cast it away and
        // avoid duplicating the logic.
        const UpdatableSource<T, TargetT>* pthis = this;
        return const_cast<PotentialSource<T>*>( pthis->FindPotentialSource( role ) );
    }

    template<typename T, typename TargetT>
    const PotentialSource<T>* UpdatableSource<T, TargetT>::FindPotentialSource( uint_fast8_t identifier ) const
    {
        _DEBUG_ASSERT_INFO_( identifier != AVX3PotentialSourceData::UninitialisedIdentifier, "Illegal Source Identifier value used! This value is RESERVED for 'Uninitialised'!" );
        uint_fast8_t index = Internal::FindPotentialSourceIndex( identifier, GetPotentialSourceData() );
        if ( index < AVX3PotentialSourceData::Capacity )
        {
            return &_potentialSources[index];
        }
        return nullptr;
    }

    template<typename T, typename TargetT>
    const PotentialSource<T>* UpdatableSource<T, TargetT>::FindPotentialSource( PotentialSourceState role ) const
    {
        for ( auto& candidate : _potentialSources )
        {
            if ( candidate.Role() == role )
            {
                return &candidate;
            }
        }
        return nullptr;
    }

    template<typename T, typename TargetT>
    uint_fast8_t UpdatableSource<T, TargetT>::FindPotentialSourceIndex( PotentialSourceState role ) const
    {
        uint_fast8_t index = 0;
        for ( auto& candidate : _potentialSources )
        {
            if ( candidate.Role() == role )
            {
                return index;
            }
            index++;
        }
        return UINT8_MAX;
    }

    template<typename T, typename TargetT>
    PotentialSource<T>* UpdatableSource<T, TargetT>::AddNewPotentialSource( uint_fast8_t identifier )
    {
        uint_fast8_t index = FindPotentialSourceIndex( PotentialSourceState::IsUnassigned );
        if ( index >= AVX3PotentialSourceData::Capacity )
        {
            // If there's nothing Unassigned - look to replace something expired
            // This should never happen except in rare fault conditions (such as joined Networks)
            index = FindPotentialSourceIndex( PotentialSourceState::IsExpired );
        }
        if ( index < AVX3PotentialSourceData::Capacity )
        {
            GetPotentialSourceData().Identifiers[index] = identifier;
            return &_potentialSources[index];
        }
        return nullptr;
    }
}
// namespace HamJet::Models::SystemModels::AVX3
