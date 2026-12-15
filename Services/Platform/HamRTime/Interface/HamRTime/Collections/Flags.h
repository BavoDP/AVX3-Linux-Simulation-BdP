#pragma once

#include <stdint.h>
#include <HamRTime/Math/Math.h>

namespace HamJet::RTE::Collections
{
    // Supports up to sizeof(StorageT) * 8 flags
    template<typename FlagID, typename StorageT>
    class FlagsN
    {
    public:
        // Expose the type of the storage as the underlying "base" type:
        using BaseT = StorageT;
        // Expose the Flags type too:
        using EnumT = FlagID;
        // Supports up to sizeof(StorageT) * 8 flags
        static constexpr uint32_t Capacity = sizeof( StorageT ) * 8;

        constexpr FlagsN() :
            _value{ 0 }
        {}

        explicit constexpr FlagsN( StorageT value ) :
            _value( value)
        {
        }

        // Not explicit to allow Add/Remove to work with an implicit conversion from FlagID
        constexpr FlagsN( FlagID flag ) :
            _value ( 1ull << ( static_cast<uint32_t>( flag ) ) )
        {
        }

        // Not explicit to allow Add/Remove/ContainsAny to work with an implicit conversion from FlagID[N]
        template<uint32_t N>
        constexpr FlagsN( const FlagID( &flags )[N] ) :
            _value{ 0 }
        {
            for ( const auto& flag : flags )
            {
                _value |= ( 1ull << ( static_cast<uint32_t>( flag ) ) );
            }
        }

        // Operators
        //

        /// Operator that determines if the values are not the same.
        ///
        constexpr bool operator!=( const FlagsN<FlagID, StorageT>& other ) const
        {
            return ( _value != other._value );
        }

        /// Operator that determines if the values are the same.
        ///
        constexpr bool operator==( const FlagsN<FlagID, StorageT>& other ) const
        {
            return ( _value == other._value );
        }

        /// Bitwise OR operator: returns a new Flags object containing the union of the operands,
        /// i.e. all the flags that occur in either or both the inputs.
        ///
        constexpr FlagsN<FlagID, StorageT> operator|( const FlagsN<FlagID, StorageT>& other ) const
        {
            StorageT result = _value | other._value;
            return FlagsN<FlagID, StorageT>{ result };
        }

        /// Bitwise AND operator: returns a new Flags object containing the intersection of the operands,
        /// i.e. all the flags that appear in both inputs.
        ///
        constexpr FlagsN<FlagID, StorageT> operator&( const FlagsN<FlagID, StorageT>& other ) const
        {
            StorageT result = _value & other._value;
            return FlagsN<FlagID, StorageT>{ result };
        }

        /// Bitwise XOR operator: returns a new Flags object containing the symmetric difference of the operands,
        /// i.e. all the flags that occur in one and only one of the inputs.
        ///
        constexpr FlagsN<FlagID, StorageT> operator^( const FlagsN<FlagID, StorageT>& other ) const
        {
            StorageT result = _value ^ other._value;
            return FlagsN<FlagID, StorageT>{ result };
        }

        /// Bitwise NOT operator: returns a new Flags object containing the complement of the operand,
        /// i.e. all the flags that are not set in the input.
        ///
        constexpr FlagsN<FlagID, StorageT> operator~() const
        {
            StorageT result = ~_value;
            return FlagsN<FlagID, StorageT>{ result };
        }

        /// Union operator: returns a new Flags object containing the union of the operands,
        /// i.e. all the flags that occur in either or both the inputs - the same as a bitwise OR.
        ///
        constexpr FlagsN<FlagID, StorageT> operator+( const FlagsN<FlagID, StorageT>& other ) const
        {
            return (*this) | other;
        }

        /// Difference operator: returns a new Flags object containing the difference between the operands,
        /// i.e. for A - B, all the flags that occur in A but not B.
        ///
        constexpr FlagsN<FlagID, StorageT> operator-( const FlagsN<FlagID, StorageT>& other ) const
        {
            return (*this) & (~other);
        }

        // Public methods
        //

        constexpr void Add( FlagsN<FlagID, StorageT> other )
        {
            _value |= other._value;
        }

        constexpr void Remove( FlagsN<FlagID, StorageT> other )
        {
            _value &= ~other._value;
        }

        constexpr void Clear()
        {
            _value = 0;
        }

        constexpr bool Contains( FlagID flag ) const
        {
            return ( ( _value & ( 1ull << ( static_cast< uint32_t >( flag ) ) ) ) != 0ull );
        }

        constexpr bool ContainsAny( FlagsN<FlagID, StorageT> other ) const
        {
            return ( ( _value & other._value ) != 0ull );
        }

        constexpr bool ContainsAnyExcept( FlagsN<FlagID, StorageT> other ) const
        {
            return ( ( _value & ~other._value ) != 0ull );
        }

        constexpr bool ContainsAll( FlagsN<FlagID, StorageT> other ) const
        {
            return ( ( ~_value & other._value ) == 0ull );
        }

        constexpr bool ContainsNone( FlagsN<FlagID, StorageT> other ) const
        {
            return ( ( _value & other._value ) == 0ull );
        }

        constexpr bool IsEmpty() const
        {
            return ( _value == 0 );
        }

        constexpr uint8_t Count() const
        {
            return static_cast< uint8_t >( HamJet::RTE::Math::CountSetBits( _value ) );
        }

        constexpr uint8_t CountMatching( FlagsN<FlagID, StorageT> other ) const
        {
            return static_cast< uint8_t >( HamJet::RTE::Math::CountSetBits( _value & other._value ) );
        }

        constexpr StorageT Value() const { return _value; }

    private:
        StorageT _value;
    };

    template<typename FlagID>
    using Flags8 = FlagsN<FlagID, uint8_t>;

    template<typename FlagID>
    using Flags16 = FlagsN<FlagID, uint16_t>;

    template<typename FlagID>
    using Flags32 = FlagsN<FlagID, uint32_t>;

    template<typename FlagID>
    using Flags64 = FlagsN<FlagID, uint64_t>;

    /// Like BigInteger, supports non-native sizes of flags by combining multiple native Flags32 as storage.
    /// N must be a multiple of 32, as that is the chosen size for the storage.
    ///
    template<typename FlagID, uint32_t N>
    class BigFlags
    {
    public:
        // Implemented internally as an array of native Flags, using 32-bit as the most common natural integer size on our targets.
        using FlagsT = Flags32<FlagID>;
        // Expose the type of the storage as the underlying "base" type:
        using BaseT = typename FlagsT::BaseT;
        // Expose the Flags type too:
        using EnumT = FlagID;
        // Redeclare N for external visibility
        static constexpr uint32_t Capacity = N;
        // We make the Base Value visible by index (for serialisation and conversion), so make the Capacity and Count visible too
        static constexpr uint32_t BaseValueCapacity = FlagsT::Capacity;
        static_assert( N % BaseValueCapacity == 0, "Capacity must be a multiple of the Base Value Capacity" );
        static constexpr uint32_t BaseValueCount = N / BaseValueCapacity;

        constexpr BigFlags() :
            _flags{}
        {}

        explicit constexpr BigFlags( FlagID flag ) : _flags{}
        {
            AppendValue( static_cast<uint32_t>( flag ) );
        }

        template<uint32_t M>
        constexpr BigFlags( const FlagID( &flags )[M] ) :
            _flags{}
        {
            for ( const auto& flag : flags )
            {
                AppendValue( static_cast<uint32_t>( flag ) );
            }
        }

        // Operators
        //

        // operator that determines if the values are not the same.
        constexpr bool operator!=( const BigFlags<FlagID, N>& other ) const
        {
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                if ( _flags[i] != other._flags[i] )
                {
                    return true;
                }
            }

            return false;
        }

        // operator that determines if the values are the same.
        constexpr bool operator==( const BigFlags<FlagID, N>& other ) const
        {
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                if ( _flags[i] != other._flags[i] )
                {
                    return false;
                }
            }

            return true;
        }

        /// Bitwise OR operator: returns a new BigFlags object containing the union of the operands,
        /// i.e. all the flags that occur in either or both the inputs.
        ///
        constexpr BigFlags<FlagID, N> operator|( const BigFlags<FlagID, N>& other ) const
        {
            BigFlags<FlagID, N> result;
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                result._flags[i] = _flags[i] | other._flags[i];
            }

            return result;
        }

        /// Bitwise AND operator: returns a new BigFlags object containing the intersection of the operands,
        /// i.e. all the flags that appear in both inputs.
        ///
        constexpr BigFlags<FlagID, N> operator&( const BigFlags<FlagID, N>& other ) const
        {
            BigFlags<FlagID, N> result;
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                result._flags[i] = _flags[i] & other._flags[i];
            }

            return result;
        }

        /// Bitwise XOR operator: returns a new BigFlags object containing the symmetric difference of the operands,
        /// i.e. all the flags that occur in one and only one of the inputs.
        ///
        constexpr BigFlags<FlagID, N> operator^( const BigFlags<FlagID, N>& other ) const
        {
            BigFlags<FlagID, N> result;
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                result._flags[i] = _flags[i] ^ other._flags[i];
            }

            return result;
        }

        /// Bitwise NOT operator: returns a new BigFlags object containing the complement of the operand,
        /// i.e. all the flags that are not set in the input.
        ///
        constexpr BigFlags<FlagID, N> operator~() const
        {
            BigFlags<FlagID, N> result;
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                result._flags[i] = ~_flags[i];
            }

            return result;
        }

        /// Union operator: returns a new BigFlags object containing the union of the operands,
        /// i.e. all the flags that occur in either or both the inputs - the same as a bitwise OR.
        ///
        constexpr BigFlags<FlagID, N> operator+( const BigFlags<FlagID, N>& other ) const
        {
            return *this | other;
        }

        /// Difference operator: returns a new BigFlags object containing the difference between the operands,
        /// i.e. for A - B, all the flags that occur in A but not B.
        ///
        constexpr BigFlags<FlagID, N> operator-( const BigFlags<FlagID, N>& other ) const
        {
            return *this & ~other;
        }

        // Public methods
        //

        /// Conversions are possible as long as the N is identical.
        /// This can be used to convert to and from a generic representation, converting between semantically incompatible
        /// FlagID types will be a bug. This is why these conversions are named functions and not converting constructors.
        /// We cannot access private members of another instantiation, even if it is the same template.
        /// Therefore Cast is implemented in terms of From, and From is implemented in terms of the public, const interface.
        template<typename T>
        static constexpr BigFlags<FlagID, N> From( const BigFlags<T, N>& other )
        {
            BigFlags<FlagID, N> result;
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                result._flags[i] = FlagsT{ other.BaseValue( i ) };
            }
            return result;
        }

        template<typename T>
        constexpr BigFlags<T, N> Cast() const
        {
            return BigFlags<T, N>::From( *this );
        }

        /// Modifiers:

        constexpr void Add( BigFlags<FlagID, N> other )
        {
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                _flags[i].Add( other._flags[i] );
            }
        }

        constexpr void Add( FlagID flag )
        {
            AppendValue( static_cast<uint32_t>( flag ) );
        }

        constexpr void Remove( BigFlags<FlagID, N> other )
        {
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                _flags[i].Remove( other._flags[i] );
            }
        }

        constexpr void Clear()
        {
            for ( auto& flag : _flags )
            {
                flag.Clear();
            }
        }

        /// Lookup:

        constexpr bool Contains( FlagID flag ) const
        {
            uint32_t index = static_cast<uint32_t>( flag ) / BaseValueCapacity;
            if ( index >= BaseValueCount )
            {
                //PENDING: ASSERT?
                return false;
            }

            return _flags[index].Contains( static_cast<FlagID>( static_cast<uint32_t>( flag ) % BaseValueCapacity ) );
        }

        constexpr bool ContainsAny( BigFlags<FlagID, N> other ) const
        {
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                if ( _flags[i].ContainsAny( other._flags[i] ) )
                {
                    return true;
                }
            }

            return false;
        }

        constexpr bool ContainsAll( BigFlags<FlagID, N> other ) const
        {
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                if ( !_flags[i].ContainsAll( other._flags[i] ) )
                {
                    return false;
                }
            }

            return true;
        }

        constexpr bool ContainsNone( BigFlags<FlagID, N> other ) const
        {
            for ( uint_fast8_t i = 0; i < BaseValueCount; i++ )
            {
                if ( !_flags[i].ContainsNone( other._flags[i] ) )
                {
                    return false;
                }
            }

            return true;
        }

        constexpr bool IsEmpty() const
        {
            for ( const auto& flag : _flags )
            {
                if ( !flag.IsEmpty() )
                {
                    return false;
                }
            }

            return true;
        }

        constexpr uint32_t Count() const
        {
            uint32_t count = 0;
            for ( const auto& flag : _flags )
            {
                count += flag.Count();
            }

            return count;
        }

        /// Advanced usage (for serialisation or conversion)
        /// Prefer the templated Index versions, as these will fail to compile
        /// if you attempt to access an out of range Index.
        template<uint32_t Index>
        constexpr BaseT BaseValue() const
        {
            static_assert( Index < BaseValueCount );
            return _flags[Index].Value();
        }

        template<uint32_t Index>
        constexpr void SetBaseValue( BaseT value )
        {
            static_assert( Index < BaseValueCount );
            _flags[Index] = FlagsT{ value };
        }

        /// Will return 0 if the index given is out of range [0..BaseValueCount).
        /// Used internally for the Cast/From interface, and needs to be public to do so.
        /// It's not really intended for external consumption, but there may be a good use-case sometime in future.
        ///
        BaseT BaseValue( uint32_t index ) const
        {
            if ( index >= BaseValueCount )
            {
                //PENDING: ASSERT?
                return 0;
            }
            return _flags[index].Value();
        }

        /// No SetBaseValue by index. It is not required for serialisation or conversion,
        /// and would need to fail silently at runtime if an out of range index was supplied.
        /// The decision for how this should be handled is best left to the eventual implementor.

    private:
        constexpr void AppendValue( uint32_t flag )
        {
            uint32_t index = flag / BaseValueCapacity;
            if ( index >= BaseValueCount )
            {
                return;
            }

            _flags[index].Add( static_cast<FlagID>( flag % BaseValueCapacity ) );
        }

        FlagsT _flags[BaseValueCount];
    };

    /// Supports up to 128 flag values by using 4 Flags32<FlagID>
    /// This one has the privilege of being named just "Flags" because:
    /// a) It's the one with the most usage, being for fault flags, and
    /// b) I didn't want to rename existing usage to add smaller or larger Flags types.
    /// Until C++20 type aliases cannot use CTAD. So as convenient as an alias would be here, the loss of CTAD would be very inconvenient.
    /// So, rather than an alias, this is implemented as a transparent inheriting class, with deduction guides to make CTAD work (as it does
    /// not work automatically with inherited constructors either).
    template<typename FlagID>
    class Flags : public BigFlags<FlagID, 128u>
    {
    public:
        /// Inherit constructors:
        using BigFlags<FlagID, 128u>::BigFlags;

        /// Implicitly convertible from Base:
        constexpr Flags( const BigFlags<FlagID, 128u>& other ) : BigFlags<FlagID, 128u>( other )
        {}
    };

    // Deduction guides
    template<typename FlagID>
    Flags( FlagID flag )->Flags<FlagID>;

    template<typename FlagID, uint32_t N>
    Flags( const FlagID( &flags )[N] )->Flags<FlagID>;
}

