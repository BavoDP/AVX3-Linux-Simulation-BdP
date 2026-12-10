/// A DUAL-redundant Source of information held by a System Model entity that can be  updated,
/// ticked (aged), and expired; and where the 'latching' is controlled automagically.
///
/// "Auto" sources may also be "targeted" to a specific input or location, and may also be
/// "Grouped" where a bunch of Sources travel in the same message. This avoids duplication of
/// memory.
///

#pragma once

// Includes
#include "UpdatableSource.h"
// This is included as the RemoteDemandController includes an AutoSource<InControlSet>, and this
// requires a special HamJet::Types::IsValid() function, which must be accessible from THIS file.
#include "AVX3SystemModel/Layout/ControlSetContext.h"


namespace HamJet::Models::SystemModels::AVX3::Internal
{
    // We implement these as free namespace functions rather than as part of AutoSource
    // because they have large code size, and as template class methods they would
    // get duplicated for every single template instantiation of AutoSource.
    // This gives a significant (25K on the CCU) reduction in code size.
    // Not intended for usage outside the implementation of AutoSource

    void ProcessUpdate( uint8_t identifier, BasePotentialSource* ppotentialSource,
                        BasePotentialSource* platched, BasePotentialSource* pdeputy,
                        AVX3PotentialSourceData& sourceData, SourceEvents& eventFlags );

    void PromoteDeputyAndDemoteLatched( uint8_t identifier,
                                        BasePotentialSource* platched, BasePotentialSource* pdeputy,
                                        bool latchedUpdated, bool deputyUpdated,
                                        AVX3PotentialSourceData& sourceData, SourceEvents& eventFlags );

    void DoTick( uint8_t deputyIndex,
                 BasePotentialSource* platched, BasePotentialSource* pdeputy,
                 BasePotentialSource& ppotential1, BasePotentialSource& ppotential2,
                 AVX3PotentialSourceData& sourceData, SourceEvents& eventFlags );
}

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    template<typename T, typename TargetT = uint8_t>
    class BaseAutoSource : public UpdatableSource<T, TargetT>
    {
    public:
        // NOTE: Constructors are in the 'protected' section further down

        /// @see UpdatableSource::Update()
        void Update( const T& value, uint8_t identifier, SourceEvents& eventFlags ) final;

        // This is a mux-aware Update() method
        // Use this for sources that should follow the Mux as much as possible (previously ManualSources)
        // (i.e. 'latched' should be the mux-holder unless the mux-holder's value is not valid ... and
        //  in that case we should use the non-mux holders's value unless it is not valid)
        void Update( const T& value, uint8_t identifier, bool isMuxHolder, SourceEvents& eventFlags );

        /// @see UpdatableSource::Tick()
        void Tick( SourceEvents& eventFlags ) override;

    protected:
        // Require a DiagnosticCode for ALL Sources.
        // If not known (or not feasible to set) at construction time, construct with
        //  HamJet::Types::AVX3Types::DiagnosticCode::None explicitly.
        explicit BaseAutoSource( HamJet::Types::AVX3Types::DiagnosticCode id ) :
            UpdatableSource<T, TargetT>( id )
        { }
    };

    template<typename T, typename TargetT = uint8_t>
    class AutoSource : public BaseAutoSource<T, TargetT>
    {
    public:
        // Require a DiagnosticCode for ALL Sources.
        // If not known (or not feasible to set) at construction time, construct with
        //  HamJet::Types::AVX3Types::DiagnosticCode::None explicitly.
        AutoSource( HamJet::Types::AVX3Types::DiagnosticCode id,
                    uint16_t timeout = AVX3PotentialSourceData::DefaultTimeout,
                    uint16_t overtime = AVX3PotentialSourceData::DefaultOvertime ) :
            BaseAutoSource<T, TargetT>( id ),
            _potentialSourceData( timeout, overtime )
        { }

        /// @see UpdatableSource::Tick()
        void Tick( SourceEvents& eventFlags ) final
        {
            BaseAutoSource<T, TargetT>::Tick( eventFlags );

            // Only tick the source Data if it isn't disabled
            if ( this->_status != SourceStatus::Disabled )
            {
                GetPotentialSourceData().Tick();
            }
        }

    private:
        AVX3PotentialSourceData& GetPotentialSourceData() final { return _potentialSourceData; }

        const AVX3PotentialSourceData& GetPotentialSourceData() const final { return _potentialSourceData; }

        AVX3PotentialSourceData _potentialSourceData;
    };


    template<typename T, typename TargetT>
    class TargetedAutoSource : public AutoSource<T, TargetT>
    {
    public:
        explicit TargetedAutoSource( HamJet::Types::AVX3Types::DiagnosticCode id,
                                     uint16_t timeout = AVX3PotentialSourceData::DefaultTimeout,
                                     uint16_t overtime = AVX3PotentialSourceData::DefaultOvertime ) :
            AutoSource<T, TargetT>( id, timeout, overtime )
        { }

        TargetT Target() const override
        {
            return _target;
        }

        void SetTarget( TargetT target )
        {
            _target = target;
        }

    protected:
        TargetT _target;
    };

    template<typename T>
    class InputTargetedAutoSource : public TargetedAutoSource<T, HamJet::Types::HJTypes::InputTarget>
    {
    public:
        explicit InputTargetedAutoSource( HamJet::Types::AVX3Types::DiagnosticCode id,
                                          uint16_t timeout = AVX3PotentialSourceData::DefaultTimeout,
                                          uint16_t overtime = AVX3PotentialSourceData::DefaultOvertime ) :
            TargetedAutoSource<T, HamJet::Types::HJTypes::InputTarget>( id, timeout, overtime )
        {
            this->_target = HamJet::Types::HJTypes::InputTarget::None;
        }
    };

    template<typename T>
    class LocationTargetedAutoSource : public TargetedAutoSource<T, HamJet::Types::HJTypes::PropulsionLineLocation>
    {
    public:
        explicit LocationTargetedAutoSource( HamJet::Types::AVX3Types::DiagnosticCode id,
                                             uint16_t timeout = AVX3PotentialSourceData::DefaultTimeout,
                                             uint16_t overtime = AVX3PotentialSourceData::DefaultOvertime ) :
            TargetedAutoSource<T, HamJet::Types::HJTypes::PropulsionLineLocation>( id, timeout, overtime )
        {
            this->_target = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
        }
    };


    /// A dual-redundant Source of information held by a System Model entity, that shares some
    /// common data with other Sources (such as Age, Owner, current Timeouts, etc)
    ///
    template<typename T>
    class GroupedAutoSource : public BaseAutoSource<T>
    {
    public:
        // Require a DiagnosticCode for ALL Sources.
        // If not known (or not feasible to set) at construction time, construct with `HamJet::Types::AVX3Types::DiagnosticCode::None` explicitly.
        // No Timeout configuration as that is handled for ALL Sources in the Group by the Potential Source Data.
        GroupedAutoSource( HamJet::Types::AVX3Types::DiagnosticCode id, AVX3PotentialSourceData& commonData ) :
            BaseAutoSource<T>( id ),
            _potentialSourceData( commonData )
        { }

    private:
        AVX3PotentialSourceData& GetPotentialSourceData() final { return _potentialSourceData; }
        const AVX3PotentialSourceData& GetPotentialSourceData() const final { return _potentialSourceData; }

        // Set at construction, and then never ever changed!
        AVX3PotentialSourceData& _potentialSourceData;

    };


    template<typename T, typename TargetT>
    void BaseAutoSource<T, TargetT>::Update( const T& value, uint8_t identifier, SourceEvents& eventFlags )
    {
        // Event Flags are only set here, never cleared, so that many different Updates can be called using the same set of Flags

        if ( this->_status == SourceStatus::Disabled )
        {
            // Don't update potential sources or event Flags
        }
        else
        {
            // PENDING:(WLF:) This doesn't check if the Source matching the Identifier is actually valid in any way.
            // I.e. it could be 'Unassigned and Never Seen' - and up until recently Identifiers were not initialised!
            // It would be good if `FindPotentialSource()` did a sanity check before saying, "Yup - here's your huckleberry".
            // But of course it's not quite as straightforward as it sounds... GroupedAutoSource's make it pretty much impossible...
            PotentialSource<T>* ppotentialSource = this->FindPotentialSource( identifier );

            // If this is the first time we've seen this Potential Source, add this identifier to our list (if we have space of course)
            if ( ppotentialSource == nullptr )
            {
                ppotentialSource = this->AddNewPotentialSource( identifier );
            }
            if ( ppotentialSource != nullptr )
            {
                auto& sourceData = this->GetPotentialSourceData();
                // Update the PotentialSource and re-set the Age (in Internal function below)
                ppotentialSource->Value = value;

                if ( HamJet::Types::IsValid( ppotentialSource->Value ) )
                {
                    ppotentialSource->SetCondition( PotentialSourceState::IsOK );
                }
                else
                {
                    ppotentialSource->SetCondition( PotentialSourceState::IsInvalid );
                }

                auto* platched = this->FindPotentialSource( PotentialSourceState::IsLatched );
                auto* pdeputy = this->FindPotentialSource( PotentialSourceState::IsDeputy );

                Internal::ProcessUpdate( identifier, ppotentialSource, platched, pdeputy, sourceData, eventFlags );

                this->_status = Internal::DetermineStatus( this->_potentialSources[0], this->_potentialSources[1], sourceData );
            }
        }
    }

    template<typename T, typename TargetT>
    void BaseAutoSource<T, TargetT>::Update( const T& value, uint8_t identifier, bool isMuxHolder, SourceEvents& eventFlags )
    {
        // Event Flags are only set here, never cleared, so that many different Updates can be called using the same set of Flags

        if ( this->_status == SourceStatus::Disabled )
        {
            // Don't update potential sources or event Flags
        }
        else
        {
            PotentialSource<T>* ppotentialSource = this->FindPotentialSource( identifier );

            // If this is the first time we've seen this Potential Source, add this identifier to our list (if we have space of course)
            if ( ppotentialSource == nullptr )
            {
                ppotentialSource = this->AddNewPotentialSource( identifier );
            }
            if ( ppotentialSource != nullptr )
            {
                auto& sourceData = this->GetPotentialSourceData();
                // Update the PotentialSource and re-set the Age (in Internal function below)
                ppotentialSource->Value = value;

                bool valueIsValid = HamJet::Types::IsValid( value );
                ppotentialSource->SetCondition( valueIsValid ? PotentialSourceState::IsOK
                                                             : PotentialSourceState::IsInvalid );

                auto* platched = this->FindPotentialSource( PotentialSourceState::IsLatched );
                auto* pdeputy = this->FindPotentialSource( PotentialSourceState::IsDeputy );
                bool latchedUpdated = ppotentialSource == platched;
                bool deputyUpdated = ppotentialSource == pdeputy;

                if ( ( isMuxHolder && deputyUpdated ) ||
                     ( !isMuxHolder && latchedUpdated ) ||
                     ( deputyUpdated && valueIsValid && ( ( platched != nullptr ) && ( platched->Condition() == PotentialSourceState::IsInvalid ) ) ) )
                {
                    // This update is from the MuxHolder and we updated the deputy, or
                    // This update is from the non MuxHolder and we updated the latched, or
                    // We updated the deputy to a valid value, and the current latched value is invalid,
                    // so we should promote the Deputy and demote the Latched if there is one.
                    Internal::PromoteDeputyAndDemoteLatched( identifier, platched, pdeputy, latchedUpdated, deputyUpdated, sourceData, eventFlags );
                }
                else
                {
                    // This update is from the MuxHolder and are updating the latched, or
                    // This update is from the non MuxHolder and are updating the deputy, or
                    // We updated the deputy to a valid value from non MuxHolder, and there is no latched,
                    // i.e. everything is as it should be,
                    // Update as per a normal AutoSource
                    Internal::ProcessUpdate( identifier, ppotentialSource, platched, pdeputy, sourceData, eventFlags );
                }

                this->_status = Internal::DetermineStatus( this->_potentialSources[0], this->_potentialSources[1], sourceData );
            }
        }
    }

    template<typename T, typename TargetT>
    void BaseAutoSource<T, TargetT>::Tick( SourceEvents& eventFlags )
    {
        // Only tick the source if it isn't disabled
        if ( this->_status != SourceStatus::Disabled )
        {
            // We need to check our Potential Sources to see if we need to change our latching
            // and to see if we've changed condition
            auto* platched = this->FindPotentialSource( PotentialSourceState::IsLatched );
            auto* pdeputy = this->FindPotentialSource( PotentialSourceState::IsDeputy );

            Internal::DoTick( this->FindPotentialSourceIndex( PotentialSourceState::IsDeputy ),
                              platched, pdeputy,
                              this->_potentialSources[0], this->_potentialSources[1],
                              this->GetPotentialSourceData(), eventFlags );

            this->_status = Internal::DetermineStatus( this->_potentialSources[0], this->_potentialSources[1], this->GetPotentialSourceData() );
        }
    }

    // Provide friendly names for specialisations of the template, while still allowing C++11
    // list initialisation to work
    using GroupedButtonAutoSource = GroupedAutoSource<HamJet::Types::HJTypes::ButtonState>;

}
// namespace HamJet::Models::SystemModels::AVX3
