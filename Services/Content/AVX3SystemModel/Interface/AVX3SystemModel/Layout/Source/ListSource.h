/// A DUAL-path-single-source of a List of information items held by a System Model entity.
///
/// Note that this creates a SINGLE list from TWO Potential Sources. It expects that the
/// original source is dual-path single-source (like an Active VCUControl).
///

#pragma once

// Includes
#include "AutoSource.h"

#include "HamRTime/Collections/List.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{

    /// Base class for items to be stored in a ListSource. All "T"s in ListSource<T, _Capacity> must derive from this.
    /// They must also provide an equality operator (==), an inequality operator (!=) and an assignment operator (=).
    ///
    /// Operator == compares just the identity portion of the struct
    /// Operator != compares all elements in the struct and is used by
    ///      ListSource::Update() to determine when a value has changed
    /// IMPORTANT: Note that != and == are not expected to be inverses of each other
    ///
    struct ListSourceItem
    {
    public:
        ListSourceItem() :
            LastUpdateTime(0)
        { }

        // PENDING:(WLF:)-CHECK!!! There may be a benefit...
        // NOTE: Still uses a 'Time' vs 'Age' - there is nothing to be gained yet by changing this
        // to a uint8_t AgeInTicks like the Sources. As soon as there is, we should do that.
        uint32_t LastUpdateTime;

        virtual bool IsActive( uint32_t itemTimeout )
        {
            uint32_t age = HamJet::RTE::Timing::SystemTick::GetTickCount() - LastUpdateTime;
            return (age <= itemTimeout);
        }
    };


    /// A dual-path-single-source of a List of information items held by a System Model entity.
    ///
    /// Note that this creates a SINGLE list from two Potential Sources. It expects that the
    /// original source is dual-path single-source (like an Active VCUControl).
    ///
    template<typename T, uint32_t _Capacity>
    class AutoListSource : public ListSource<T>
    {
    public:
        // Require a DiagnosticCode for ALL Sources.
        // If not known (or not feasible to set) at construction time, construct with
        //  HamJet::Types::AVX3Types::DiagnosticCode::None explicitly.
        explicit AutoListSource( HamJet::Types::AVX3Types::DiagnosticCode id,
                                 uint16_t timeout = AVX3PotentialSourceData::DefaultTimeout,
                                 uint16_t itemTimeout = AVX3PotentialSourceData::DefaultTimeout ) :
            _seenTracker( id, timeout ),
            _ItemTimeout( itemTimeout )
        { }

        // Interface for updating the Source.
        // NOTE: These are exactly the same signature as UpdatableSource<T>.
        // We would actually prefer these to be in a separate Interface to enforce the consistency (such as an IUpdatableSource<T> perhaps).
        // But that would incur another virtual-function-table pointer in each and every Source instance. This can get quite RAM-hungry in
        // Applications with many Sources (such as the VCUControl).
        void Update( const T& value, uint8_t identifier, SourceEvents& eventFlags );
        void Tick( SourceEvents& eventFlags );

        /// An extra function for a List Source. We may see a message but decide not to Update the list as that value may not be relevant to us.
        /// In the case this is the only item in the list we don't want to erroneously think we've lost Functionality when really it's us
        /// who are ignoring it. http://hamctl/trac/ticket/7115
        ///
        void Seen( uint8_t identifier, SourceEvents& eventFlags );

        /// Manually wipe the entire list
        void Clear() { _items.Clear(); }

        /// @see ListSource::Value()
        const HamJet::RTE::Collections::List<T>& Value() const override { return _items; }

        /// @see ListSource::Capacity()
        uint32_t Capacity() const override { return _Capacity; }

        /// @see ISource
        HamJet::Types::HJTypes::DiagnosticCode ID() const override { return _seenTracker.ID(); }
        SourceStatus Status() const override { return _seenTracker.Status(); }
        HamJet::Types::HJTypes::FailureCode Failure() const override { return _seenTracker.Failure(); }
        bool IsDysfunctional() const override { return _seenTracker.IsDysfunctional(); }
        bool LostRedundancy() const override { return _seenTracker.LostRedundancy(); }
        bool LostFunctionality() const override { return _seenTracker.LostFunctionality(); }
        void SetEnabled( bool enabled ) override
        {
            if ( enabled && (_seenTracker.Status() == SourceStatus::Disabled) )
            {
                // We're moving from Disabled to Enabled - wipe the List...
                _items.Clear();
            }
            _seenTracker.SetEnabled( enabled );
        }

    private:
        AutoSource<bool> _seenTracker;
        HamJet::RTE::Collections::FixedSizeList<T, _Capacity> _items;
        const uint16_t _ItemTimeout;
    };

    template<typename T, uint32_t _Capacity>
    void AutoListSource<T, _Capacity>::Seen( uint8_t identifier, SourceEvents& eventFlags )
    {
        bool seenFlag = true;
        _seenTracker.Update( seenFlag, identifier, eventFlags );
    }


    template<typename T, uint32_t _Capacity>
    void AutoListSource<T, _Capacity>::Update( const T& value, uint8_t identifier, SourceEvents& eventFlags )
    {
        // Event Flags are only set here, never cleared, so that many different Updates can be called using the same set of Flags
        if ( _seenTracker.Status() == SourceStatus::Disabled )
        {
            // Don't update potential sources or event Flags
        }
        else
        {
            T* pitem = nullptr;
            for ( uint_fast8_t i = 0; i < _items.Count(); i++ )
            {
                if ( *(_items.Item( i )) == value)
                {
                    pitem = _items.Item( i );
                    break;
                }
            }
            if ( pitem == nullptr )
            {
                if ( _items.Add( value ) )
                {
                    pitem = _items.Item( _items.Count() - 1 );
                }
            }
            if ( pitem != nullptr )
            {
                // Update the Item and re-set the Age
                *pitem = value;
                static_cast<ListSourceItem*>(pitem)->LastUpdateTime = HamJet::RTE::Timing::SystemTick::GetTickCount();

                // We don't need to check the PotentialSource role this came from - we expect that the
                // original source is dual-path single-source (like an Active VCUControl)
            }

            // Record that we have received an Item from this identifier
            Seen( identifier, eventFlags );
        }
    }

    template<typename T, uint32_t _Capacity>
    void AutoListSource<T, _Capacity>::Tick( SourceEvents& eventFlags )
    {
        // Only tick the source if it isn't disabled
        if ( _seenTracker.Status() != SourceStatus::Disabled )
        {
            for ( uint_fast8_t i = _items.Count(); i > 0; i-- )
            {
                if ( auto* pitem = _items.Item( i - 1 );
                     !pitem->IsActive( _ItemTimeout ) )
                {
                    _items.RemoveAt( i - 1 );

                    // We don't need to check the PotentialSource role this came from - we expect that the
                    // original source is dual-path single-source (like an Active VCUControl)
                    // Expiry is triggered by the _seenTracker.
                    eventFlags.LatchedSourceUpdated = true;
                    eventFlags.DeputySourceUpdated = true;
                }
            }

            _seenTracker.Tick( eventFlags );
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
