/// A DUAL-redundant Source of information held by a System Model entity, that is *Manually*
/// allocated to on Update (it's just two boxes providing the Base UpdatableSource interface).
///
/// It never switches between Latched and Deputy, and there's no guarantee that the Latched
/// will be Valid when the Source is not Redundant!
/// Designed for use where Sources must be populated in explicit channels to satisfy DNV
/// regarding "Indication" vs "Control" feedback.
///

#pragma once

// Includes
#include "UpdatableSource.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{

    template<typename T>
    class ManualSource : public UpdatableSource<T>
    {
    public:
        // Require a DiagnosticCode for ALL Sources.
        // If not known (or not feasible to set) at construction time, construct with
        //  HamJet::Types::AVX3Types::DiagnosticCode::None explicitly.
        explicit ManualSource( HamJet::Types::AVX3Types::DiagnosticCode id,
                               uint16_t timeout = AVX3PotentialSourceData::DefaultTimeout ) :
            UpdatableSource<T>( id ),
            _potentialSourceData( timeout, 0u )
        {
            this->_potentialSources[_LatchedIndex].SetRole( PotentialSourceState::IsLatched );
            this->_potentialSources[_DeputyIndex].SetRole( PotentialSourceState::IsDeputy );
            _potentialSourceData.Identifiers[_LatchedIndex] = LatchedIdentifier;
            _potentialSourceData.Identifiers[_DeputyIndex] = DeputyIdentifier;
        }

        /// For ManualSources - Identifier indicates 'Latched' or 'Deputy'
        /// @see UpdatableSource::Update()
        void Update( const T& value, uint8_t identifier, SourceEvents& eventFlags ) final;

        /// @see UpdatableSource::Tick()
        void Tick( SourceEvents& eventFlags ) final;


        static const uint_fast8_t LatchedIdentifier = 1;
        static const uint_fast8_t DeputyIdentifier = 2;

    private:
        AVX3PotentialSourceData& GetPotentialSourceData() final { return _potentialSourceData; }
        const AVX3PotentialSourceData& GetPotentialSourceData() const final { return _potentialSourceData; }

        AVX3PotentialSourceData _potentialSourceData;

        static const uint_fast8_t _LatchedIndex = 0;
        static const uint_fast8_t _DeputyIndex = 1;
    };


    template<typename T>
    void ManualSource<T>::Update( const T& value, uint8_t identifier, SourceEvents& eventFlags )
    {
        // Event Flags are only set here, never cleared, so that many different Updates can be called using the same set of Flags

        if ( this->_status == SourceStatus::Disabled )
        {
            // Don't update potential sources or event Flags
        }
        else
        {
            uint_fast8_t index = Internal::FindPotentialSourceIndex( identifier, GetPotentialSourceData() );
            if ( index < AVX3PotentialSourceData::Capacity )
            {
                auto& potentialSource = this->_potentialSources[index];
                // Update the PotentialSource and re-set the Age
                potentialSource.Value = value;
                _potentialSourceData.ResetAge( identifier );

                if ( HamJet::Types::IsValid( potentialSource.Value ) )
                {
                    potentialSource.SetCondition( PotentialSourceState::IsOK );
                }
                else
                {
                    potentialSource.SetCondition( PotentialSourceState::IsInvalid );
                }

                if ( index == _LatchedIndex )
                {
                    eventFlags.LatchedSourceUpdated = true;
                }
                else
                {
                    // MUST be the Deputy
                    eventFlags.DeputySourceUpdated = true;
                }

                Internal::UpdateEvents( &( this->_potentialSources[_LatchedIndex] ),
                                        &( this->_potentialSources[_DeputyIndex] ),
                                        eventFlags );
                this->_status = Internal::DetermineStatus( this->_potentialSources[0], this->_potentialSources[1], this->GetPotentialSourceData() );
            }
        }
    }

    template<typename T>
    void ManualSource<T>::Tick( SourceEvents& eventFlags )
    {
        // Only tick the source if it isn't disabled
        if ( this->_status != SourceStatus::Disabled )
        {
            // Check expiry for every Potential Source, except those never seen or already expired
            uint_fast8_t index = 0;
            for ( auto& potentialSource : this->_potentialSources )
            {
                if ( (potentialSource.Condition() != PotentialSourceState::IsNeverSeen ) &&
                     (potentialSource.Condition() != PotentialSourceState::IsExpired ) )
                {
                    uint32_t age = _potentialSourceData.Age( index, potentialSource.State );
                    if ( age > _potentialSourceData.Timeout() )
                    {
                        potentialSource.SetCondition( PotentialSourceState::IsExpired );
                    }
                }
                index++;
            }
            _potentialSourceData.Tick();

            Internal::UpdateEvents( &( this->_potentialSources[_LatchedIndex] ),
                                    &( this->_potentialSources[_DeputyIndex] ),
                                    eventFlags );
            this->_status = Internal::DetermineStatus( this->_potentialSources[0], this->_potentialSources[1], this->GetPotentialSourceData() );
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
