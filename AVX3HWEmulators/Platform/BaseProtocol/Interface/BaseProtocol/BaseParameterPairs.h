/// Parameter-Pair field packing/unpacking for NMEA2000 "Request/Command/Acknowledge Group Function" PGN.
/// Each class inheriting from this must define its own parameter pair layout and packing functions.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJDataUtilities/BaseTypes.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "HamRTime/Collections/Blob.h"
#include "HamRTime/Math/Binary.h"


// Types

/// Class for setting and packing fields for NMEA2000-style Requesting/Commanding/Acknowledging.
///

namespace HamJet::Protocols::BaseProtocol
{
    namespace Internal
    {
        // T : Field type
        // W : Field Width (in bits)
        // PENDING: By changing the users of the interface (the harder part),
        // and implementing optional packing (the easier part), we could replace this with a plain std::optional,
        // as that's all this really is...
        template <typename T, uint32_t W>
        class MaybeRelevant
        {
        public:
            using Type = T;
            static constexpr uint32_t Width = W;

            MaybeRelevant() = default;

            explicit MaybeRelevant( HamJet::Data::Utilities::Unpacker& unpacker )
            {
                if constexpr ( std::is_arithmetic_v<T> )
                {
                    SetValue( HamJet::Types::UnpackFrom<T, W>( unpacker ) );
                }
                else
                {
                    SetValue( HamJet::Types::UnpackFrom<T>( unpacker ) );
                }
                _relevant = true;
            }

            void SetValue( T value )
            {
                _value = value;
                _relevant = true;
            }

            T GetValue() const
            {
                return _value;
            }

            bool IsRelevant() const
            {
                return _relevant;
            }

            void PackInto( HamJet::Data::Utilities::Packer& packer ) const
            {
                if constexpr ( std::is_arithmetic_v<T> )
                {
                    HamJet::Types::PackInto<T, W>( _value, packer );
                }
                else
                {
                    HamJet::Types::PackInto( _value, packer );
                }
            }

        private:
            T _value = {};
            bool _relevant = false;
        };

        /// N: Capacity (in bytes)
        /// Note that the actual Count will be the remaining bytes in the unpacker, which may be less than the capacity.
        ///
        template<uint32_t N>
        class MaybeRelevantBlob
        {
        public:

            static constexpr uint32_t Width = HamJet::Types::NativeWidth<uint8_t>() * N;

            MaybeRelevantBlob() = default;

            explicit MaybeRelevantBlob( HamJet::Data::Utilities::Unpacker& unpacker )
            {
                // We currently assume that a blob is the last field, and consume all remaining data.
                // We could check here than the Remaining is less than N, however this should be guaranteed by the ParameterPairs
                // usage (the _data we are being pointed to is sized based on our capacity).
                // We could handle a fixed-width or length-prefixed (where the first byte defines the length) Blobs in the middle
                // of a set of Parameter Pairs, should we choose to implement that (via Blob or another data structure).
                // const_cast alert: Blobs can modify the underlying data...
                SetValue( const_cast<uint8_t*>( unpacker.Peek() ), unpacker.Remaining() );
                unpacker.Skip( unpacker.RemainingBits() );
                _relevant = true;
            }

            void SetValue( uint8_t* pbytes, uint32_t count )
            {
                _value.Set( pbytes, count );
                _relevant = true;
            }

            const uint8_t* GetValue( uint32_t& count ) const
            {
                count = _value.Count();
                return _value.Data();
            }

            bool IsRelevant() const
            {
                return _relevant;
            }

            void PackInto( HamJet::Data::Utilities::Packer& packer ) const
            {
                const auto count = _value.Count();
                const uint8_t* pdata = _value.Data();
                packer.AddRange( pdata, count );
            }

        private:
            HamJet::RTE::Collections::Blob _value = {};
            bool _relevant = {};
        };

        // T : Field type
        // W : Field Width (in bits)
        // N : Count of items in the Array pointed to
        template <typename T, uint32_t W, uint32_t N>
        class MaybeRelevantArray
        {
        public:
            using Type = T;
            static constexpr uint32_t Count = N;
            static constexpr uint32_t Width = Count * W;

            MaybeRelevantArray() = default;

            explicit MaybeRelevantArray( HamJet::Data::Utilities::Unpacker& unpacker )
            {
                // For NMEA2000 Parameter Pairs, each item is aligned to a byte boundary
                // so we can safely just use the current packer location and copy the raw bytes.
                const auto* pdata = unpacker.Peek();
                for ( uint32_t i = 0; i < _DataLength; i++ )
                {
                    _data[i] = *pdata++;
                }
                unpacker.Skip( Width );
                _relevant = true;
            }

            void SetValue( const T( &other )[N] )
            {
                HamJet::Data::Utilities::Packer packer( _data, _DataLength );
                for ( const auto& item : other )
                {
                    if constexpr ( std::is_arithmetic_v<T> )
                    {
                        HamJet::Types::PackInto<T, W>( item, packer );
                    }
                    else
                    {
                        HamJet::Types::PackInto( item, packer );
                    }
                }
                _relevant = true;
            }

            void CopyTo( T( &other )[N] ) const
            {
                HamJet::Data::Utilities::Unpacker unpacker( _data, _DataLength );
                for ( auto& item : other )
                {
                    if constexpr ( std::is_arithmetic_v<T> )
                    {
                        item = HamJet::Types::UnpackFrom<T, W>( unpacker );
                    }
                    else
                    {
                        item = HamJet::Types::UnpackFrom<T>( unpacker );
                    }
                }
            }

            bool IsRelevant() const
            {
                return _relevant;
            }

            void PackInto( HamJet::Data::Utilities::Packer& packer ) const
            {
                // The data we have is already packed into uint8_t. Just copy it back into the Packer given.
                for ( uint32_t i = 0; i < _DataLength; i++ )
                {
                    HamJet::Types::PackUsingNativeWidth( _data[i], packer );
                }
            }

        private:
            static constexpr uint32_t _DataLength = HamJet::RTE::Math::RoundBitsToByteBoundary( Width ) / 8u;
            bool _relevant = false;
            // We store the data as *packed* bytes, not the *unpacked* values.
            uint8_t _data[_DataLength] = {};
        };

        // A Parameter Pair consists of an Index (Field Number, 1-indexed), and a "Maybe Relevant" value.
        // Each Parameter Pair in a "ParameterPairs" is byte aligned before the next is inserted.
        // It would be nice to enforce SkipToBoundary and possibly even the Packing/Checking of FieldNumber here.
        // However doing so instead of in Code-Gen undoes quite a lot of the savings of making this follow the
        // HamJet::Types serialisation pattern. So that's left in CodeGen for now.
        // Using UnpackFrom on a ParameterPair assumes that the FieldNumber has already been unpacked and checked.
        // Using PackInto on a ParameterPair assumes that the FieldNumber has already been packed, and that byte-alignment
        // will be done afterwards. Note that Width *does* include these factors already.
        // I : Field number (1-based - NOT ZERO-based - First field is '1' - NOT '0'!!!)
        template<typename MaybeRelevantT, uint32_t I>
        struct ParameterPair : public MaybeRelevantT
        {
            // This is a uint8_t (not _fast_): it is defined to be packed into 8 bits.
            static constexpr uint8_t FieldNumber = I;

            // The Width of a ParameterPair is the Width of the FieldNumber (8 bits) plus the width of the Maybe Relevant item,
            // rounded up to the next byte boundary:
            static constexpr uint32_t Width = HamJet::RTE::Math::RoundBitsToByteBoundary(
                                              HamJet::Types::NativeWidth<decltype( FieldNumber )>() +
                                              HamJet::Types::Width<MaybeRelevantT>() );

            static constexpr uint32_t ValueWidth = HamJet::Types::Width<MaybeRelevantT>();

            // SWIG has a bug around inheriting constructors from a base class that's provided as a template argument:
            // https://github.com/swig/swig/issues/2951
            // So we need to implement constructors manually instead of doing:
            // using MaybeRelevantT::MaybeRelevantT;
            ParameterPair() = default;
            explicit ParameterPair( HamJet::Data::Utilities::Unpacker& unpacker ) : MaybeRelevantT( unpacker ) {}
        };
    }

    // T : Field type
    // I : Field number (1-based - NOT ZERO-based - First field is '1' - NOT '0'!!!)
    template<typename T, uint32_t I>
    using ParameterPair = Internal::ParameterPair<Internal::MaybeRelevant<T, HamJet::Types::Width<T>()>, I>;

    // T : Field type
    // W : Field Width (in bits)
    // I : Field number (1-based - NOT ZERO-based - First field is '1' - NOT '0'!!!)
    template<typename T, uint32_t W, uint32_t I>
    using NativeParameterPair = Internal::ParameterPair<Internal::MaybeRelevant<T, W>, I>;

    // N : Count of bytes for the Blob capacity
    // I : Field number (1-based - NOT ZERO-based - First field is '1' - NOT '0'!!!)
    template <uint32_t N, uint32_t I>
    using BlobParameterPair = Internal::ParameterPair<Internal::MaybeRelevantBlob<N>, I>;

    // T : Field type
    // N : Count of items in the Array pointed to
    // I : Field number (1-based - NOT ZERO-based - First field is '1' - NOT '0'!!!)
    // Each item in the Array is NOT byte aligned: only the entire Array Parameter Pair as a whole is.
    template <typename T, uint32_t N, uint32_t I>
    using ArrayParameterPair = Internal::ParameterPair<Internal::MaybeRelevantArray<T, HamJet::Types::Width<T>(), N>, I>;

    // "Native" types (arithmetic ones) do not know their Width, so to allow the ArrayParameterPair to unpack
    // individual items, the Width must be specified here.
    // T : Field type
    // W : Field Width (in bits, for each item, NOT the sum of all items)
    // N : Count of items in the Array pointed to
    // I : Field number (1-based - NOT ZERO-based - First field is '1' - NOT '0'!!!)
    // Each item in the Array is NOT byte aligned: only the entire Array Parameter Pair as a whole is.
    template <typename T, uint32_t W, uint32_t N, uint32_t I>
    using NativeArrayParameterPair = Internal::ParameterPair<Internal::MaybeRelevantArray<T, W, N>, I>;

    class BaseParameterPairs
    {
    public:
        /// Clear all fields
        virtual void Clear() = 0;

        /// Return a pointer to a blob holding all of the packed fields, ready to be put into a ParameterGroup.
        virtual HamJet::RTE::Collections::Blob* Pack() = 0;

        /// Set the fields from the content of the blob
        virtual void Unpack( uint32_t numParamPairs ) = 0;

        /// Return the maximum number of parameters that can be set.
        virtual uint32_t MaxNumber() const = 0;

        /// Return the number of parameters that have been set.
        uint32_t Number() const { return _number; }

        /// Get the backing blob allocated for the Parameter Pairs.
        /// By default the Blob points to local storage (all ready for Packing), but it can be re-directed (e.g. to a receive buffer for Unpacking).
        HamJet::RTE::Collections::Blob& Blob() { return _blob; }

    protected:
        /// Construct a new BaseParameterPairs class with no set fields.
        /// By default the Blob points to the passed in (local) storage (all ready for Packing).
        BaseParameterPairs( uint8_t* pdata, uint32_t ndata ) :
            _number( 0 )
        {
            _blob.Set( pdata, ndata );
        }

        uint32_t _number;
        HamJet::RTE::Collections::Blob _blob;

    private:
        // Force the use of the Constructor that sets up the Blob
        BaseParameterPairs() = delete;

    };

}
