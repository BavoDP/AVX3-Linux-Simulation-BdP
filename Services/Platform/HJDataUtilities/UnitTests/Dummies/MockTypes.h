/// Mock Numeric Types for use in HJDataUtilities Unit Tests.
/// These may look a bit like existing HJTypes, but are not guaranteed to be the same (and neither do they need to be the same as the
/// 'real' HJTypes).
///

#pragma once

#include <stdint.h>
#include <cmath>

namespace HamJet::Data::Utilities
{
    // ****************RATIO******************
    // Ratio from 0 to 1 with 20-micro resolution
    class Ratio
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            ReferenceMissing = 65533,
            // 0xfffc
            ReferenceLow = 65532,
            // 0xfffb
            ReferenceHigh = 65531,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 50000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 50000u };

        static constexpr auto Span = 50000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 50000u;
        static constexpr auto ScaleMul = 50000u;
        static constexpr auto ScaleDiv = 1u;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Ratio FromConstant( T value )
        {
            return Ratio{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Ratio::ReferenceHigh:
                case Ratio::ReferenceLow:
                case Ratio::ReferenceMissing:
                case Ratio::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return (_value <= Maximum);
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        // Well defined default: Error
        constexpr Ratio() : _value( Ratio::Values::Error ) { }
        constexpr Ratio(BaseT Value) : _value(Value) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, UNIPOLAR******************
    // Percentage from 0 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand type.
    class PercentageUnipolar
    {
    public:
        static constexpr uint8_t Width = 15;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            Unknown = 32765,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 20000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 20000u };

        static constexpr auto Span = 20000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200u;
        static constexpr auto ScaleMul = 200u;
        static constexpr auto ScaleDiv = 1u;

        // There is no Unit Test that actually tests special values, so we don't need an actual implementation.
        // PENDING: If you need it, you write it.
        static const char* ToString( PercentageUnipolar value ) { return nullptr; }

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageUnipolar FromConstant( T value )
        {
            return PercentageUnipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case PercentageUnipolar::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr PercentageUnipolar() : _value( PercentageUnipolar::Values::Error ) {}
        constexpr explicit PercentageUnipolar( BaseT Value ) : _value( Value ) {}
        constexpr PercentageUnipolar( Values Value ) : _value( Value ) {}

        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.
        PercentageUnipolar operator+( const PercentageUnipolar& other )
        {
            return PercentageUnipolar( _value + other._value );
        }

        PercentageUnipolar operator-( const PercentageUnipolar& other )
        {
            return PercentageUnipolar( _value - other._value );
        }


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, BIPOLAR******************
    // Percentage from -100 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand, Bipolar type.
    class PercentageBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            Unknown = 32765,
        };

        static constexpr Values Minimum{ -20000 };
        static constexpr Values Maximum{ 20000 };
        static constexpr Values NominalMinimum{ -20000 };
        static constexpr Values NominalMaximum{ 20000 };

        static constexpr auto Span = 40000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageBipolar FromConstant( T value )
        {
            return PercentageBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case PercentageBipolar::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr PercentageBipolar() : _value( PercentageBipolar::Values::Error ) {}
        constexpr PercentageBipolar( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, BIPOLAR USING OFFSET ******************
    // Percentage from -100 to 100 % with 5-milli-% resolution.
    // BaseT is an unsigned type, negative values are instead represented using an offset.
    class PercentageBipolarUsingOffset
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            Unknown = 65533,
        };

        static constexpr Values Minimum{ 0 };
        static constexpr Values Maximum{ 40000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 40000 };

        static constexpr auto Span = 40000u;
        static constexpr auto Offset = -20000;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageBipolarUsingOffset FromConstant( T value )
        {
            constexpr auto offsetAbs = 20000u;
            return PercentageBipolarUsingOffset{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case PercentageBipolarUsingOffset::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr PercentageBipolarUsingOffset() : _value( PercentageBipolarUsingOffset::Values::Error ) {}
        constexpr PercentageBipolarUsingOffset( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE, SHORT, BIPOLAR******************
    // Percentage from -100 to 100 percent with single percent resolution
    class PercentageShortBipolar
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int8_t;
        enum Values : BaseT
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        static constexpr Values Minimum{ -100 };
        static constexpr Values Maximum{ 100 };
        static constexpr Values NominalMinimum{ -100 };
        static constexpr Values NominalMaximum{ 100 };

        static constexpr auto Span = 200u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShortBipolar FromConstant( T value )
        {
            return PercentageShortBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case PercentageShortBipolar::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr PercentageShortBipolar() : _value( PercentageShortBipolar::Values::Error ) {}
        constexpr PercentageShortBipolar( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************PERCENTAGE, LOW, SHORT******************
     // Percentage from 0 to 25.0 percent with centi-percent resolution
    class PercentageLowShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            Unknown = 253,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageLowShort FromConstant( T value )
        {
            return PercentageLowShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case PercentageLowShort::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr PercentageLowShort() : _value( PercentageLowShort::Values::Error ) {}
        constexpr PercentageLowShort( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************SIGNAL******************
    // Signal from -20 to 120 % with 5-milli-% resolution
    class Signal
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            OutOfRange = 32765,
            // 0x7ffc
            OutOfRangeHigh = 32764,
            // 0x7ffb
            OutOfRangeLow = 32763,
            // 0x7ffa
            InvalidCalibration = 32762,
        };

        static constexpr Values Minimum{ -4000 };
        static constexpr Values Maximum{ 24000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 20000 };

        static constexpr auto Span = 28000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Signal FromConstant( T value )
        {
            return Signal{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case Signal::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr Signal() : _value( Signal::Values::Error ) {}
        constexpr explicit Signal( BaseT Value ) : _value( Value ) {}
        constexpr Signal( Values Value ) : _value( Value ) {}

        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.
        Signal operator+( const Signal& other )
        {
            return Signal( _value + other._value );
        }

        Signal operator-( const Signal& other )
        {
            return Signal( _value - other._value );
        }


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL USING OFFSET******************
    // Signal from -20 to 120 % with 5-milli-% resolution.
    // BaseT is an unsigned type, negative values are instead represented using an offset.
    class SignalUsingOffset
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            OutOfRange = 65533,
            // 0xfffc
            OutOfRangeHigh = 65532,
            // 0xfffb
            OutOfRangeLow = 65531,
            // 0xfffa
            InvalidCalibration = 65530,
        };

        static constexpr Values Minimum{ 0 };
        static constexpr Values Maximum{ 28000 };
        static constexpr Values NominalMinimum{ 4000 };
        static constexpr Values NominalMaximum{ 24000 };

        static constexpr auto Span = 28000u;
        static constexpr auto Offset = -4000;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalUsingOffset FromConstant( T value )
        {
            constexpr auto offsetAbs = 4000u;
            return SignalUsingOffset{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case SignalUsingOffset::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr SignalUsingOffset() : _value( SignalUsingOffset::Values::Error ) {}
        constexpr explicit SignalUsingOffset( BaseT Value ) : _value( Value ) {}
        constexpr SignalUsingOffset( Values Value ) : _value( Value ) {}

        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.
        SignalUsingOffset operator+( const SignalUsingOffset& other )
        {
            return SignalUsingOffset( _value + other._value );
        }

        SignalUsingOffset operator-( const SignalUsingOffset& other )
        {
            return SignalUsingOffset( _value - other._value );
        }


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************SIGNAL, BIPOLAR******************
    // Signal from -120 to 120 % with 5-milli-% resolution. Corresponds to bA2 signal
    class SignalBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "%";
        static constexpr auto& Units = u8"%";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            OutOfRange = 32765,
            // 0x7ffc
            OutOfRangeHigh = 32764,
            // 0x7ffb
            OutOfRangeLow = 32763,
            // 0x7ffa
            InvalidCalibration = 32762,
        };

        static constexpr Values Minimum{ -24000 };
        static constexpr Values Maximum{ 24000 };
        static constexpr Values NominalMinimum{ -20000 };
        static constexpr Values NominalMaximum{ 20000 };

        static constexpr auto Span = 48000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200;
        static constexpr auto ScaleMul = 200;
        static constexpr auto ScaleDiv = 1;

        // There is no Unit Test that actually tests special values, so we don't need an actual implementation.
        // PENDING: If you need it, you write it.
        static const char* ToString( SignalBipolar value ) { return nullptr; }

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr SignalBipolar FromConstant( T value )
        {
            return SignalBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case SignalBipolar::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr SignalBipolar() : _value( SignalBipolar::Values::Error ) {}
        constexpr SignalBipolar( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************POSITION******************
    // Axis position from -0.2 to 1.2 with 20-micro resolution. Nominal range is 0 to 1 but PV can exceed by +/-20%
    class Position
    {
    public:
        static constexpr uint8_t Width = 17;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = int32_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            OutOfRange = 65533,
            // 0xfffc
            OutOfRangeHigh = 65532,
            // 0xfffb
            OutOfRangeLow = 65531,
            // 0xfffa
            InvalidCalibration = 65530,
        };

        static constexpr Values Minimum{ -10000 };
        static constexpr Values Maximum{ 60000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 50000 };

        static constexpr auto Span = 70000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 50000;
        static constexpr auto ScaleMul = 50000;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Position FromConstant( T value )
        {
            return Position{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case Position::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr Position() : _value( Position::Values::Error ) {}
        constexpr Position( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************TEMPERATURE, BIPOLAR******************
    // Temperature from -327.0 to 327.0 degrees-Celsius with centi-degrees resolution.
    class TemperatureBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " C";
        static constexpr auto& Units = u8"\u00B0C";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32700 };
        static constexpr Values Maximum{ 32700 };
        static constexpr Values NominalMinimum{ -32700 };
        static constexpr Values NominalMaximum{ 32700 };

        static constexpr auto Span = 65400u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        // There is no Unit Test that actually tests special values, so we don't need an actual implementation.
        // PENDING: If you need it, you write it.
        static const char* ToString( TemperatureBipolar value ) { return nullptr; }

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureBipolar FromConstant( T value )
        {
            return TemperatureBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case TemperatureBipolar::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr TemperatureBipolar() : _value( TemperatureBipolar::Values::Error ) {}
        constexpr TemperatureBipolar( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************DISTANCE, LOW, BIPOLAR******************
    // Distance from -3200.0 to 3200.0 m with 0.1 m resolution.
    class DistanceLowBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32000 };
        static constexpr Values Maximum{ 32000 };
        static constexpr Values NominalMinimum{ -30000 };
        static constexpr Values NominalMaximum{ 30000 };

        static constexpr auto Span = 64000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DistanceLowBipolar FromConstant( T value )
        {
            return DistanceLowBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case DistanceLowBipolar::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr DistanceLowBipolar() : _value( DistanceLowBipolar::Values::Error ) {}
        constexpr DistanceLowBipolar( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************DISTANCE, LOWER, BIPOLAR, OFFSET******************
    // Distance from -3000.0 to 3000.0 m with 0.1 m resolution.
    class DistanceLowerBipolarOffset
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0 };
        static constexpr Values Maximum{ 60000 };
        static constexpr Values NominalMinimum{ 0 };
        static constexpr Values NominalMaximum{ 60000 };
        static const auto Span = 60000;
        static const auto Offset = -30000;
        static const auto Scale = 10;
        static const auto ScaleMul = 10;
        static const auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DistanceLowerBipolarOffset FromConstant( T value )
        {
            return DistanceLowerBipolarOffset{ static_cast< BaseT >( value * ScaleMul / ScaleDiv - Offset ) };
        }

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        constexpr DistanceLowerBipolarOffset() : _value( Minimum ) {}
        constexpr DistanceLowerBipolarOffset( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE******************
    // Voltage from 0 to 65.5 V with milli-V resolution
    class Voltage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
            // 0xfffd
            Floating = 65533,
            // 0xfffc
            MidRange = 65532,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Voltage FromConstant( T value )
        {
            return Voltage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case Voltage::MidRange:
            case Voltage::Floating:
            case Voltage::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr Voltage() : _value( Voltage::Values::Error ) {}
        constexpr Voltage( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE, BIPOLAR******************
    // Bipolar voltage from -32.7 V to 32.7 V with milli-V resolution
    class VoltageBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
            // 0x7ffd
            Floating = 32765,
            // 0x7ffc
            MidRange = 32764,
        };

        static constexpr Values Minimum{ -32700 };
        static constexpr Values Maximum{ 32700 };
        static constexpr Values NominalMinimum{ -32700 };
        static constexpr Values NominalMaximum{ 32700 };

        static constexpr auto Span = 65400u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageBipolar FromConstant( T value )
        {
            return VoltageBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case VoltageBipolar::MidRange:
            case VoltageBipolar::Floating:
            case VoltageBipolar::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr VoltageBipolar() : _value( VoltageBipolar::Values::Error ) {}
        constexpr VoltageBipolar( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE, BIPOLAR, NO ERROR******************
    // Bipolar voltage from -20.0 V to 20.0 V with centi-V resolution
    class VoltageBipolarNoError
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7ff
            NotFitted = 2047,
        };

        static constexpr Values Minimum{ -2000 };
        static constexpr Values Maximum{ 2000 };
        static constexpr Values NominalMinimum{ -2000 };
        static constexpr Values NominalMaximum{ 2000 };

        static constexpr auto Span = 4000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100;
        static constexpr auto ScaleMul = 100;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageBipolarNoError FromConstant( T value )
        {
            return VoltageBipolarNoError{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case VoltageBipolarNoError::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        // Well defined default: Not Fitted
        constexpr VoltageBipolarNoError() : _value( VoltageBipolarNoError::Values::NotFitted ) {}
        constexpr VoltageBipolarNoError( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************RESISTANCE, VERY LOW******************
    // Resistance from 0 to 655.00 ohm with centi-ohm resolution
    class ResistanceVeryLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Ohm";
        static constexpr auto& Units = u8" Ohm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ResistanceVeryLow FromConstant( T value )
        {
            return ResistanceVeryLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case ResistanceVeryLow::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr ResistanceVeryLow() : _value( ResistanceVeryLow::Values::Error ) {}
        constexpr ResistanceVeryLow( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************GAIN, SUPER HIGH, LONG******************
     // Gain from 0 to 4,200,000,000 with milli resolution
    class GainSuperHighLong
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4200000000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4200000000u };

        static constexpr auto Span = 4200000000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr GainSuperHighLong FromConstant( T value )
        {
            return GainSuperHighLong{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case GainSuperHighLong::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr GainSuperHighLong() : _value( GainSuperHighLong::Values::Error ) {}
        constexpr GainSuperHighLong( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************TEMPERATURE, BIPOLAR, SHORTISH******************
    // Temperature from -256 to 250 degrees-Celsius with single degree-Celsius resolution
    class TemperatureBipolarShortish
    {
    public:
        static constexpr uint8_t Width = 9;
        static constexpr auto& UnitsASCII = " C";
        static constexpr auto& Units = u8"\u00B0C";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            OK = 253,
            // 0xfc
            OutOfLimit = 252,
        };

        static constexpr Values Minimum{ -256 };
        static constexpr Values Maximum{ 250 };
        static constexpr Values NominalMinimum{ -256 };
        static constexpr Values NominalMaximum{ 250 };

        static constexpr auto Span = 506u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureBipolarShortish FromConstant( T value )
        {
            return TemperatureBipolarShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case TemperatureBipolarShortish::OutOfLimit:
            case TemperatureBipolarShortish::OK:
            case TemperatureBipolarShortish::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr TemperatureBipolarShortish() : _value( TemperatureBipolarShortish::Values::Error ) {}
        constexpr TemperatureBipolarShortish( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };


    // ****************CURRENT******************
    // Current from 0 to 65.500 amp with milli-amp resolution
    class Current
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000u;
        static constexpr auto ScaleMul = 1000u;
        static constexpr auto ScaleDiv = 1u;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Current FromConstant( T value )
        {
            return Current{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case Current::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr Current() : _value( Current::Values::Error ) {}
        constexpr Current( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // ****************POWER (from XCTypes) ******************
    // Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution.
    class Power
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = -32750;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1000u;

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Power FromConstant( T value )
        {
            constexpr auto offsetAbs = 32750u;
            return Power{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
            case Power::NotFitted:
                return true;
            default:
                break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

        // Well defined default: Error
        constexpr Power() : _value( Power::Values::Error ) {}
        constexpr Power( BaseT Value ) : _value( Value ) {}

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

    protected:
        BaseT _value;
    };

    // An 8 bit unsigned integer, slightly truncated to allow for error values.
    class ValidatedUInt8
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 253u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 253u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ValidatedUInt8 myValidatedUInt8);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ValidatedUInt8 FromConstant( T value )
        {
            return ValidatedUInt8{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ValidatedUInt8() : _value( ValidatedUInt8::Values::Error ) { }

        constexpr ValidatedUInt8(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ValidatedUInt8::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

    protected:
        BaseT _value;
    };
}
// namespace HamJet::Data::Utilities
