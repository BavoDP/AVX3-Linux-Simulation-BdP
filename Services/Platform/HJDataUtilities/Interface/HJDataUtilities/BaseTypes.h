/// Declarations (and selected Definitions) of templates used in common by all Code-Gen Types, and some non-Code-Gen Types that
/// nevertheless want to follow the same concept.
///
/// These are broken up into three categories: arithmetic types, class types, and enums.
/// The categorisation is achieved via SFINAE, using std::enable_if_t.
///
/// How this works:
/// std::enable_if_t<{condition}, bool> = false used here will resolve to bool = false (an unnamed default template parameter)
/// when the {condition} is true, otherwise the Substitution of T will Fail (which Is Not An Error, hence SFINAE),
/// resulting in each template only being instantiable by the types that match the {condition}.
/// It does not matter whether the value of the default is = false or = true, the only requirement is that it compiles.
///
/// What this achieves:
/// One important difference between these templates and a manual creation of an overload set (which is what we used to do),
/// is that during name lookup, these templates are not considered based on any possible implicit conversions, while manually created
/// overloads are considered (and while not preferred, will silently be used if they are the best remaining option).
/// The prior implementation was the cause of http://hamctl/trac/ticket/8572 due to the inadvertent use of the arithmetic overloads in
/// templates where the class overload was intended, based on relative include ordering and compiler conformance to the standard with
/// respect to exactly when name lookup occurs.
///
/// What this means for you:
/// This file should be included anywhere a new Type is created that wishes to take advantage of these templates: this ensures
/// that the declarations (especially the enum ones that require specialisation) will be present before the specialisation, but also
/// that anyone that is using these types directly will have these free functions available to them.
/// It should also be included before a template is declared that uses one of these functions, to guarantee the declaration exists before
/// use (even though MSVC in non-conformance Mode will let you get away with it).
/// Even if not properly included, this should behave much more normally and give compiler errors, rather than silently doing the wrong thing.
///

#pragma once

#include <cstdint>
#include <type_traits>
#include "HJDataUtilities/Unpacker.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/BitArithmetic.h"

namespace HamJet::Types
{
    // std::is_arithmetic_v<T>: all the standard integral and floating point types, including bool.
    template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    constexpr T Default() { return {}; }

    // We don't expose this as 'Width' as the actual packed width will depend on the usage.
    // It is still useful to have this as a shorthand.
    template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    constexpr uint32_t NativeWidth()
    {
        if constexpr ( std::is_same_v<T, bool> )
        {
            // bool is an oddball: we always pack it as a single bit, even though sizeof(bool) is 1 byte
            return 1;
        }
        else
        {
            // All other arithmetic types are packed into the same number of bits (or fewer) as their native size.
            return sizeof( T ) * 8;
        }
    }

    template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    constexpr bool IsValid( T ) { return true; }

    template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    constexpr bool IsInRange( T ) { return true; }

    // With standard integral types, the width must be provided. However, in some cases (bool, float, double)
    // it must exactly match the actual width. Only integer types can be truncated.
    template <typename T, uint32_t W, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    T UnpackFrom( HamJet::Data::Utilities::Unpacker& unpacker, bool bigEndian = false )
    {
        static_assert( W != 0 );
        static_assert( W <= NativeWidth<T>() );
        if constexpr ( std::is_same_v<T, bool> )
        {
            if ( bigEndian )
            {
                return unpacker.GetBigEndian( W ) != 0;
            }
            else
            {
                return unpacker.Get( W ) != 0;
            }
        }
        else if constexpr ( std::is_same_v<T, float> )
        {
            static_assert( W == NativeWidth<T>() );
            if ( bigEndian )
            {
                return unpacker.GetFloatBigEndian();
            }
            else
            {
                return unpacker.GetFloat();
            }
        }
        else if constexpr ( std::is_same_v<T, double> )
        {
            static_assert( W == NativeWidth<T>() );
            if ( bigEndian )
            {
                return unpacker.GetDoubleBigEndian();
            }
            else
            {
                return unpacker.GetDouble();
            }
        }
        else if constexpr ( std::is_signed_v<T> )
        {
            if constexpr ( W <= 32 )
            {
                if ( bigEndian )
                {
                    return SIGN_EXTEND_INT32( unpacker.GetBigEndian( W ), W );
                }
                else
                {
                    return SIGN_EXTEND_INT32( unpacker.Get( W ), W );
                }
            }
            else if constexpr ( W <= 64 )
            {
                if ( bigEndian )
                {
                    return SIGN_EXTEND_INT64( unpacker.GetULongBigEndian( W ), W );
                }
                else
                {
                    return SIGN_EXTEND_INT64( unpacker.GetULong( W ), W );
                }
            }
            else
            {
                static_assert( W <= 64, "PENDING: Can't unpack any more than 64 signed bits at once." );
            }
        }
        else
        {
            if constexpr ( W <= 32 )
            {
                if ( bigEndian )
                {
                    return unpacker.GetBigEndian( W );
                }
                else
                {
                    return unpacker.Get( W );
                }
            }
            else if constexpr ( W <= 64 )
            {
                if ( bigEndian )
                {
                    return unpacker.GetULongBigEndian( W );
                }
                else
                {
                    return unpacker.GetULong( W );
                }
            }
            else
            {
                static_assert( W <= 64, "PENDING: Can't unpack any more than 64 unsigned bits at once." );
            }
        }
    }

    template <typename T, uint32_t W, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    void PackInto( T value, HamJet::Data::Utilities::Packer& packer, bool bigEndian = false )
    {
        static_assert( W != 0 );
        static_assert( W <= NativeWidth<T>() );
        if constexpr ( std::is_same_v<T, float> )
        {
            static_assert( W == NativeWidth<T>() );
            if ( bigEndian )
            {
                packer.AddFloatBigEndian( value );
            }
            else
            {
                packer.AddFloat( value );
            }
        }
        else if constexpr ( std::is_same_v<T, double> )
        {
            static_assert( W == NativeWidth<T>() );
            if ( bigEndian )
            {
                packer.AddDoubleBigEndian( value );
            }
            else
            {
                packer.AddDouble( value );
            }
        }
        else
        {
            if constexpr ( W <= 32 )
            {
                if ( bigEndian )
                {
                    packer.AddBigEndian( value, W );
                }
                else
                {
                    packer.Add( value, W );
                }
            }
            else if constexpr ( W <= 64 )
            {
                if ( bigEndian )
                {
                    packer.AddULongBigEndian( value, W );
                }
                else
                {
                    packer.AddULong( value, W );
                }
            }
            else
            {
                static_assert( W <= 64, "PENDING: Can't pack any more than 64 bits at once." );
            }
        }
    }

    // Additionally, standard integral types can be automatically packed/unpacked based on their native widths.
    // This is just a bit of convenience that saves unnecessary repetition and using magic numbers or too much type repetition.
    template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    T UnpackUsingNativeWidth(HamJet::Data::Utilities::Unpacker& unpacker)
    {
        return UnpackFrom<T, NativeWidth<T>()>(unpacker);
    }

    template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
    void PackUsingNativeWidth(T value, HamJet::Data::Utilities::Packer& packer)
    {
        PackInto<T, NativeWidth<T>()>(value, packer);
    }

    // Our own Types and other classes:
    // To be usable with this generic interface, a Type must:
    // Be default constructible, as well as constructible (ideally explicitly) from an Unpacker.
    // Expose a static constexpr uint32_t Width, representing the packed Width (in bits)
    // Expose IsValid, IsInRange, and PackInto member functions
    // Types that implement a subset of this functionality will be usable for that subset.

    // Default can just use the default constructor:
    template <typename T, std::enable_if_t<std::is_class_v<T>, bool> = false>
    constexpr T Default() { return {}; }

    // Width just echoes the static constexpr member variable:
    template <typename T, std::enable_if_t<std::is_class_v<T>, bool> = false>
    constexpr uint32_t Width() { return T::Width; }

    // IsValid and IsInRange pass through to the member function:
    template<typename T, std::enable_if_t<std::is_class_v<T>, bool> = false>
    constexpr bool IsValid( T value ) { return value.IsValid(); }

    template<typename T, std::enable_if_t<std::is_class_v<T>, bool> = false>
    constexpr bool IsInRange( T value ) { return value.IsInRange(); }

    // Any class with a PackInto member function can be Packed via this function.
    template<typename T, std::enable_if_t<std::is_class_v<T>, bool> = false>
    void PackInto( T value, HamJet::Data::Utilities::Packer& packer ) { return value.PackInto( packer ); }

    // Any class that is (ideally explicitly) constructible from an Unpacker& can be Unpacked via this function.
    template<typename T, std::enable_if_t<std::is_class_v<T> && !std::is_aggregate_v<T>, bool> = false>
    T UnpackFrom( HamJet::Data::Utilities::Unpacker& unpacker ) { return T{ unpacker }; }

    // Aggreate types don't allow user defined constructors so we can't unpack from a constructor. Instead, generated
    // aggregate classes define a static UnpackFrom.
    template<typename T, std::enable_if_t<std::is_class_v<T> && std::is_aggregate_v<T>, bool> = false>
    T UnpackFrom( HamJet::Data::Utilities::Unpacker& unpacker ) { return T::UnpackFrom( unpacker ); }

    // Enums require specialisation of Default, Width, IsValid and IsBigEndian:
    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    constexpr T Default();

    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    extern constexpr uint32_t Width();

    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    constexpr bool IsValid( T value );

    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    constexpr bool IsBigEndian() { return false; }

    // Out-Of-Range Enum values are currently not supported in C++ (simply 'cos we haven't needed it) - but they are supported in C#.
    // For now at least 'IsInRange' == 'IsValid' for enums in C++
    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    constexpr bool IsInRange( T value ) { return IsValid( value ); }

    // Enums can be Packed and Unpacked just like arithmetic types, as long as we know the Width and the underlying type (which, we do!)
    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    void PackInto( T value, HamJet::Data::Utilities::Packer& packer )
    {
        using BaseT = std::underlying_type_t<T>;
        PackInto<BaseT, Width<T>()>( static_cast<BaseT>( value ), packer, IsBigEndian<T>() );
    }

    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    T UnpackFrom( HamJet::Data::Utilities::Unpacker& unpacker )
    {
        using BaseT = std::underlying_type_t<T>;
        return static_cast<T>( UnpackFrom<BaseT, Width<T>()>( unpacker, IsBigEndian<T>() ) );
    }

    // Additional helpers for Enums:
    // An Enum is contiguous if there are values from 0 to some N that are valid,
    // with no gaps. Only contiguous enums can be Counted.
    // Note an enum where all values are invalid is contiguous, just the Count is 0.
    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    constexpr uint32_t IsContiguous()
    {
        using BaseT = std::underlying_type_t<T>;
        constexpr auto W = Width<T>();
        constexpr BaseT Maximum = HamJet::Data::Utilities::MaximumValueForWidth<BaseT>( W );

        // Once it switches from the valid space to the invalid space, there's no going back
        bool isValid = IsValid( T{ 0 } );

        // We can't count in terms of BaseT, consider an 8-bit enum with all values valid.
        // Maximum will be 255, but we need to increment one more so that the count will be 256,
        // to fail the check and return.
        // This forces us to static_cast to BaseT to avoid a narrowing conversion error.
        for ( uint32_t count = 0; count <= Maximum; count++ )
        {
            const bool thisOneIsValid = IsValid( T{ static_cast<BaseT>( count ) } );
            if ( !isValid && thisOneIsValid )
            {
                return false;
            }
            isValid = isValid && thisOneIsValid;
        }
        // Got to the end, must be contiguous
        return true;
    }


    // The Count of contiguous valid values, starting from T{0}
    //
    template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
    constexpr uint32_t Count()
    {
        static_assert( IsContiguous<T>(), "Can only count contiguous enums" );
        using BaseT = std::underlying_type_t<T>;
        constexpr auto W = Width<T>();
        constexpr BaseT Maximum = HamJet::Data::Utilities::MaximumValueForWidth<BaseT>( W );

        // We can't count in terms of BaseT, consider an 8-bit enum with all values valid.
        // Maximum will be 255, but we need to increment one more so that the count will be 256.
        // This forces us to static_cast to BaseT to avoid a narrowing conversion error.
        uint32_t count = 0;
        while ( ( count <= Maximum ) && IsValid( T{ static_cast<BaseT>( count ) } ) )
        {
            count++;
        }
        return count;
    }


}
