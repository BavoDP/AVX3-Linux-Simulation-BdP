/// Protocol level ISO11783Types data-types definition, version 5.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/ISO11783Types/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::ISO11783Types
{
    // Enums

    // Unique identifier for use in the NAME field in IOS11783
    enum class IndustryGroup : uint8_t
    {
        // 0x0
        Global = 0,
        OnHighway,
        AgricultureForestry,
        Construction,
        Marine,
        IndustrialProcessControl,
        // 0x6
        Reserved0,
        // 0x7
        Reserved1,
    };

    const char* ToString(IndustryGroup myIndustryGroup, bool abbreviated = false);
    IndustryGroup StringTo(const char* pinput, HamJet::Types::ISO11783Types::IndustryGroup fallback);
    static constexpr uint8_t IndustryGroupWidth = 3;

    // Provide a common NAME for a group of functions within a
    // connected network; when combined with an industry group can be correlated
    // to a common NAME, e.g. "planter" with "agricultural equipment"
    enum class DeviceClass : uint8_t
    {
        // 0x0
        Reserved2000 = 0,
        // 0xa
        SystemTools = 10,
        // 0x14
        SafetySystems = 20,
        // 0x19
        InternetworkDevice = 25,
        // 0x1e
        PowerManagementLighting = 30,
        // 0x28
        Steering = 40,
        // 0x32
        Propulsion = 50,
        // 0x3c
        Navigation = 60,
        // 0x46
        Communications = 70,
        // 0x50
        InstrumentationGeneral = 80,
        // 0x5a
        HVAC = 90,
        // 0x64
        DeckCargoFishing = 100,
    };

    const char* ToString(DeviceClass myDeviceClass, bool abbreviated = false);
    DeviceClass StringTo(const char* pinput, HamJet::Types::ISO11783Types::DeviceClass fallback);
    static constexpr uint8_t DeviceClassWidth = 7;

    // When value is 0-127, it is independent of any other field.
    // When value is 128-253, definition depends on device class.
    // When combined with industry group and device class, can be
    // correlated to a common NAME for specific hardware.
    enum class Function : uint8_t
    {
        // 0x82
        InternetworkGateway = 130,
        // 0x8c
        InternetworkRouter = 140,
        // 0x96
        InternetworkBridge = 150,
        // 0xa0
        InternetworkRepeater = 160,
    };

    const char* ToString(Function myFunction, bool abbreviated = false);
    Function StringTo(const char* pinput, HamJet::Types::ISO11783Types::Function fallback);
    static constexpr uint8_t FunctionWidth = 8;

    // Indicates manufacturer of ECU for which the NAME is being
    // referenced; independent of any other NAME field
    enum class ManufacturerCode : uint16_t
    {
        // 0x11b
        HamiltonJet = 283,
        // 0xae
        ABVolvoVolvoPenta = 174,
        // 0xc7
        ActiaCorporation = 199,
        // 0xd7
        AetnaEngineering = 215,
        // 0x87
        Airmar = 135,
        // 0xb9
        BeedeElectrical = 185,
        // 0x94
        BlueWaterData = 148,
        // 0xa3
        Bombardier = 163,
        // 0xa5
        CPacSystemsAB = 165,
        // 0xd3
        DNAGroup = 211,
        // 0xc9
        DisenosYTechnologia = 201,
        // 0xe0
        EMMINetwork = 224,
        // 0xf3
        ERide = 243,
        // 0xeb
        EvinrudeBRP = 235,
        // 0x4e
        FWMurphy = 78,
        // 0x747
        FariaInstruments = 1863,
        // 0xc0
        FloscanInstrument = 192,
        // 0x73f
        FurunoUSA = 1855,
        // 0xe5
        Garmin = 229,
        // 0x58
        HemisphereGPS = 88,
        // 0x101
        HondaMotor = 257,
        // 0x73d
        JapanRadionCo = 1853,
        // 0xc1
        JeppesenMarine = 193,
        // 0x743
        KvasarAB = 1859,
        // 0x742
        LITTON = 1858,
        // 0x8c
        LowranceElectronics = 140,
        // 0x744
        MMP = 1860,
        // 0x89
        Maretron = 137,
        // 0x90
        MercuryMarine = 144,
        // 0xb0
        MoritzAerospace = 176,
        // 0xc6
        MysticValleyCommunications = 198,
        // 0x93
        NautibusElectronic = 147,
        // 0x73c
        Navionics = 1852,
        // 0x73e
        NorthstarTechnologies = 1854,
        // 0xa1
        OffshoreSystemsUK = 161,
        // 0x73b
        Raymarine = 1851,
        // 0x746
        SanshinIndustries = 1862,
        // 0x741
        Simrad = 1857,
        // 0x73a
        Teleflex = 1850,
        // 0x740
        Trimble = 1856,
        // 0x745
        VectorCantech = 1861,
        // 0x9a
        Westerbeke = 154,
        // 0xa8
        XantrexTechnology = 168,
        // 0xe9
        YachtMonitoringSolutions = 233,
        // 0xac
        Yanmar = 172,
        // 0xe4
        ZFMarineElectronics = 228,
    };

    const char* ToString(ManufacturerCode myManufacturerCode, bool abbreviated = false);
    ManufacturerCode StringTo(const char* pinput, HamJet::Types::ISO11783Types::ManufacturerCode fallback);
    static constexpr uint8_t ManufacturerCodeWidth = 11;

    // Type of acknowledgement
    enum class AcknowledgementType : uint8_t
    {
        // 0x0: Positive Acknowledge.
        ACK = 0,
        // 0x1: Negative Acknowledge.
        NACK,
        // 0x2: Access denied (PGN supported but access denied)
        NACK_AD,
        // 0x3: Cannot respond (PGN supported but ECU cannot respond now). Re-request the data at a later time.
        NACK_Busy,
    };

    const char* ToString(AcknowledgementType myAcknowledgementType, bool abbreviated = false);
    AcknowledgementType StringTo(const char* pinput, HamJet::Types::ISO11783Types::AcknowledgementType fallback);
    static constexpr uint8_t AcknowledgementTypeWidth = 8;

    enum class GroupFunction : uint8_t
    {
        // 0x10
        ConnectionModeRequestToSend = 16,
        // 0x11
        ConnectionModeClearToSend,
        // 0x13
        EndOfMessageAcknowledgement = 19,
        // 0x20
        BroadcastAnnounceMessage = 32,
        // 0xff
        ConnectionAbort = 255,
    };

    const char* ToString(GroupFunction myGroupFunction, bool abbreviated = false);
    GroupFunction StringTo(const char* pinput, HamJet::Types::ISO11783Types::GroupFunction fallback);
    static constexpr uint8_t GroupFunctionWidth = 8;


    // Types

    // ****************ADDRESS******************

    // ISO11783 CAN device address. Values 0-251 identify devices; 252-255 are reserved for system use.
    class Address
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfd: Invalid address for internal use only
            Invalid = 253,
            // 0xfe: Null address, not a usable device identity
            Null,
            // 0xff: Broadcast destination, not a usable device identity
            Global,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 251u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 251u };

        static constexpr auto Span = 251u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Address myAddress);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Address FromConstant( T value )
        {
            return Address{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Null
        constexpr Address() : _value( Address::Values::Null ) { }

        explicit Address( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Address( BaseT value ) : _value( value ) { }
        constexpr Address( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Address operator+( const Address& other ) const
        {
            return Address( _value + other._value );
        }

        Address operator-( const Address& other ) const
        {
            return Address( _value - other._value );
        }

        // Pre-increment
        Address& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Address operator++(int)
        {
            Address original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Address& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Address operator--(int)
        {
            Address original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DEVICE CLASS INSTANCE******************

    class DeviceClassInstance
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 15u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 15u };

        static constexpr auto Span = 15u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DeviceClassInstance myDeviceClassInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DeviceClassInstance FromConstant( T value )
        {
            return DeviceClassInstance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr DeviceClassInstance() : _value( FromConstant( 0 ) ) { }

        explicit DeviceClassInstance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr DeviceClassInstance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FUNCTION INSTANCE******************

    // Indicates specific occurrence of a function on a particular
    // device system of a network
    class FunctionInstance
    {
    public:
        static constexpr uint8_t Width = 5;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 31u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 31u };

        static constexpr auto Span = 31u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FunctionInstance myFunctionInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FunctionInstance FromConstant( T value )
        {
            return FunctionInstance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr FunctionInstance() : _value( FromConstant( 0 ) ) { }

        explicit FunctionInstance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FunctionInstance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************ECU INSTANCE******************

    // Indicates which of a group of ECUs associated with a given
    // function is referenced
    class ECUInstance
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 7u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 7u };

        static constexpr auto Span = 7u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ECUInstance myECUInstance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ECUInstance FromConstant( T value )
        {
            return ECUInstance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr ECUInstance() : _value( FromConstant( 0 ) ) { }

        explicit ECUInstance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ECUInstance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************SECONDS******************

    // SPN 959: Seconds
    // The seconds component of the current time of day. This should be reported as the seconds component of the current
    // time at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the seconds component of the
    // current time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day
    // (SPNs 959, 960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
    // Data Range: 0 to 62.5 s (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0 to 59.75 s (0 to 239), which determines the range of this type.
    class Seconds
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 239u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 239u };

        static constexpr auto Span = 239u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 4u;
        static constexpr auto ScaleMul = 4u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Seconds mySeconds);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Seconds FromConstant( T value )
        {
            return Seconds{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr Seconds() : _value( Seconds::Values::NotFitted ) { }

        explicit Seconds( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Seconds( BaseT value ) : _value( value ) { }
        constexpr Seconds( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Seconds operator+( const Seconds& other ) const
        {
            return Seconds( _value + other._value );
        }

        Seconds operator-( const Seconds& other ) const
        {
            return Seconds( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Seconds::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************MINUTES******************

    // SPN 960: Minutes
    // The minutes component of the current time of day. This should be reported as the minutes component of the current time
    // at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the minutes component of the current
    // time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day (SPNs 959,
    // 960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
    // Data Range: 0 to 250 min.
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0 to 59 min, which determines the range of this type.
    class Minutes
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " min";
        static constexpr auto& Units = u8" min";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 59u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 59u };

        static constexpr auto Span = 59u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Minutes myMinutes);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Minutes FromConstant( T value )
        {
            return Minutes{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr Minutes() : _value( Minutes::Values::NotFitted ) { }

        explicit Minutes( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Minutes( BaseT value ) : _value( value ) { }
        constexpr Minutes( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Minutes operator+( const Minutes& other ) const
        {
            return Minutes( _value + other._value );
        }

        Minutes operator-( const Minutes& other ) const
        {
            return Minutes( _value - other._value );
        }

        // Pre-increment
        Minutes& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Minutes operator++(int)
        {
            Minutes original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Minutes& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Minutes operator--(int)
        {
            Minutes original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Minutes::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************HOURS******************

    // SPN 961: Hours
    // The hour component of the current time of day. This should be reported as the hour component of the current time at
    // UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the hour component of the current time at
    // a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if time of day (SPNs 959, 960, and
    // 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
    // Data Range: 0 to 250 h.
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0 to 23 h, i.e. a 24-hour clock, which determines the range of this type.
    class Hours
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " h";
        static constexpr auto& Units = u8" h";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 23u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 23u };

        static constexpr auto Span = 23u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Hours myHours);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Hours FromConstant( T value )
        {
            return Hours{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr Hours() : _value( Hours::Values::NotFitted ) { }

        explicit Hours( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Hours( BaseT value ) : _value( value ) { }
        constexpr Hours( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Hours operator+( const Hours& other ) const
        {
            return Hours( _value + other._value );
        }

        Hours operator-( const Hours& other ) const
        {
            return Hours( _value - other._value );
        }

        // Pre-increment
        Hours& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Hours operator++(int)
        {
            Hours original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Hours& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Hours operator--(int)
        {
            Hours original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Hours::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************MONTH******************

    // SPN 963: Month
    // The month component of the current calendar date. This should be reported as the month component of the current date
    // at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the month component of the current
    // date at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs
    // 962, 963, and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
    // NOTE - A value of 0 for the month is null. The value 1 identifies January; 2 identifies February; etc
    // Data Range: 0 to 250 months.
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 1 to 12 (January to December), which determines the range of this type.
    class Month
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Null = 0,
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 12u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 12u };

        static constexpr auto Span = 11u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Month myMonth);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Month FromConstant( T value )
        {
            return Month{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr Month() : _value( Month::Values::NotFitted ) { }

        explicit Month( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Month( BaseT value ) : _value( value ) { }
        constexpr Month( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Month operator+( const Month& other ) const
        {
            return Month( _value + other._value );
        }

        Month operator-( const Month& other ) const
        {
            return Month( _value - other._value );
        }

        // Pre-increment
        Month& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Month operator++(int)
        {
            Month original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Month& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Month operator--(int)
        {
            Month original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Month::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************DAY OF MONTH******************

    // SPN 962: Day (renamed here to Day Of Month for additional clarity).
    // The day component of the current calendar date. This should be reported as the day component of the current date at
    // UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the day component of the current date at a
    // local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
    // and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
    // NOTE - A value of 0 for the date is null. The values 1, 2, 3, and 4 are used to identify the first day of the month; 5, 6, 7,
    // and 8 identify the second day of the month; etc.
    // Data Range: 0 to 62.5 days (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 0.25 to 31.75 (1 to 127), which determines the range of this type.
    // If converting from integer days, 1 to 31 (BaseT: 4 to 124).
    //
    // Editors Note:
    // There are two ways to deal with this strange seeming resolution at the application level:
    // 1) Deal in whole integer days
    // The usual type conversion functions handle this correctly, but take care if using the base value directly.
    // A source that is converting from integer days will send BaseT: 4, 8, 12... which will be correctly converted back to 1, 2, 3...
    // 2) Deal in fractional days
    // The usual type conversions can also handle this correctly, but only if the source value is first modified to correctly represent fractional days.
    // For the first of the month: 0.25 => 00:00 to 05:59, 0.50 => 06:00 to 11:59, 0.75 => 12:00 to 17:59, 1.00 => 18:00 to 23:59.
    // e.g., given integer hour and day values:
    // int quarter_of_day = (hour / 6) + 1; // 1 to 4
    // float day_of_month = (day - 1) + (0.25f * quarter_of_day)
    // The motivation to deal in fractional days is to allow simplified handling for constrained devices, and for redundancy that allows cross-validation,
    // particularly in the case where fields are updated/cached individually and non-atomically, especially around midnight.
    // For example, seeing time=00:00 (midnight) with day=1.00 means that it's likely that a race has happened and the time and day values are not synchronised yet.
    // The application can then decide whether to discard/reconcile/retry, etc.
    // If this race condition happened where the source and/or client only dealt in integer days, it would cause the client to jump back in time by a day.
    //
    // I couldn't find anything in the spec that says which approach should be taken, so I think this is just up to the application to decide.
    // A robust consumer would tolerate either type of sender. A source that is sending fractional days (e.g. BaseT: 5, day: 1.25) will correctly be decoded to 1.25,
    // but the usual techniques of rounding or flooring (via a conversion function or native type conversion) to integer would result in an incorrect value of 1.
    // The correct way to find the integer day from this type, regardless of the sender, is therefore to always round up.
    class DayOfMonth
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Null = 0,
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 127u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 127u };

        static constexpr auto Span = 126u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 4u;
        static constexpr auto ScaleMul = 4u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(DayOfMonth myDayOfMonth);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr DayOfMonth FromConstant( T value )
        {
            return DayOfMonth{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr DayOfMonth() : _value( DayOfMonth::Values::NotFitted ) { }

        explicit DayOfMonth( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit DayOfMonth( BaseT value ) : _value( value ) { }
        constexpr DayOfMonth( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        DayOfMonth operator+( const DayOfMonth& other ) const
        {
            return DayOfMonth( _value + other._value );
        }

        DayOfMonth operator-( const DayOfMonth& other ) const
        {
            return DayOfMonth( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case DayOfMonth::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************YEAR******************

    // SPN 964: Year
    // The year component of the current calendar date. This should be reported as the year component of the current date at
    // UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the year component of the current date at
    // a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
    // and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
    // NOTE - A value of 0 for the year identifies the year 1985; a value of 1 identifies 1986; etc.
    // Data Range: 1985 to 2235 (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: 1985 to 2235 (same as Data Range), which determines the range of this type.
    class Year
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 1985;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Year myYear);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Year FromConstant( T value )
        {
            return Year{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotFitted
        constexpr Year() : _value( Year::Values::NotFitted ) { }

        explicit Year( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Year( BaseT value ) : _value( value ) { }
        constexpr Year( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Year operator+( const Year& other ) const
        {
            return Year( _value + other._value );
        }

        Year operator-( const Year& other ) const
        {
            return Year( _value - other._value );
        }

        // Pre-increment
        Year& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Year operator++(int)
        {
            Year original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Year& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Year operator--(int)
        {
            Year original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Year::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************LOCAL MINUTE OFFSET******************

    // SPN 1601: Local minute offset
    // The minute component of the offset between the UTC time and date and a local time zone time and date. This is the
    // number of minutes to add to UTC (Universal Time Coordinate) time and date to convert to the time and date in the local
    // time zone. The Local Offset is a positive value for time zones East of the Prime Meridian to the International Date Line.
    // The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
    // The Local Minute Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
    // Refer to SPN 1602 for details.
    // Data Range: -125 to 125 min (0 to 250).
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: -59 to +59 min (66 to 184), which determines the range of this type.
    class LocalMinuteOffset
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " min";
        static constexpr auto& Units = u8" min";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 66u };
        static constexpr Values Maximum{ 184u };
        static constexpr Values NominalMinimum{ 66u };
        static constexpr Values NominalMaximum{ 184u };

        static constexpr auto Span = 118u;
        static constexpr auto Offset = -125;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(LocalMinuteOffset myLocalMinuteOffset);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LocalMinuteOffset FromConstant( T value )
        {
            constexpr auto offsetAbs = 125u;
            return LocalMinuteOffset{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: NotFitted
        constexpr LocalMinuteOffset() : _value( LocalMinuteOffset::Values::NotFitted ) { }

        explicit LocalMinuteOffset( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit LocalMinuteOffset( BaseT value ) : _value( value ) { }
        constexpr LocalMinuteOffset( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        LocalMinuteOffset operator+( const LocalMinuteOffset& other ) const
        {
            return LocalMinuteOffset( _value + other._value );
        }

        LocalMinuteOffset operator-( const LocalMinuteOffset& other ) const
        {
            return LocalMinuteOffset( _value - other._value );
        }

        // Pre-increment
        LocalMinuteOffset& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        LocalMinuteOffset operator++(int)
        {
            LocalMinuteOffset original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        LocalMinuteOffset& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        LocalMinuteOffset operator--(int)
        {
            LocalMinuteOffset original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case LocalMinuteOffset::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************LOCAL HOUR OFFSET******************

    // SPN 1602: Local hour offset
    // The hour component of the offset between the UTC (Universal Time Coordinate) time and date and a local time zone time
    // and date. This is the number of hours to add to UTC, a.k.a. GMT, time and date to convert to the time and date in the
    // local time zone. This parameter indicates the time reference of the data reported in the Time and Date SPNs 959, 960.
    // 961, 962, 963, and 964. The Local Offset is a positive value for time zones East of the Prime Meridian to the International
    // Date Line. The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
    // The Local Hour Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
    // Recommended Settings:
    // Applications should not use the "Not Fitted" (0xFF) if using the Time and Date parameters due to some ambiguity of the
    // time standard for the reported time and date values. The recommended settings for the Local Hour Offset settings are:
    // If reporting the Time and Date as Local time, then Local Hour Offset must be reported as "Report Is Local Time" (0xFA).
    // If reporting the Time and Date as UTC time and Local Hour Offset is not supported or not known, then Local Hour Offset
    // must be reported as "Report Is UTC, Local Time Unknown" (0xF9).
    // If reporting the Time and Date as UTC time and Local Hour Offset is known, then Local Hour Offset must be reported as an In-Range value.
    // Data Range: -125 to 125 h (0 to 250)
    // Reserved Special Value Range: 251 to 255.
    // Operational Range: -23 to +23 h (102 to 148), which determines the range of this type.
    class LocalHourOffset
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " h";
        static constexpr auto& Units = u8" h";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xf9
            ReportIsUTCLocalTimeUnknown = 249,
            // 0xfa
            ReportIsLocalTime,
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 102u };
        static constexpr Values Maximum{ 148u };
        static constexpr Values NominalMinimum{ 102u };
        static constexpr Values NominalMaximum{ 148u };

        static constexpr auto Span = 46u;
        static constexpr auto Offset = -125;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(LocalHourOffset myLocalHourOffset);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LocalHourOffset FromConstant( T value )
        {
            constexpr auto offsetAbs = 125u;
            return LocalHourOffset{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: NotFitted
        constexpr LocalHourOffset() : _value( LocalHourOffset::Values::NotFitted ) { }

        explicit LocalHourOffset( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit LocalHourOffset( BaseT value ) : _value( value ) { }
        constexpr LocalHourOffset( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        LocalHourOffset operator+( const LocalHourOffset& other ) const
        {
            return LocalHourOffset( _value + other._value );
        }

        LocalHourOffset operator-( const LocalHourOffset& other ) const
        {
            return LocalHourOffset( _value - other._value );
        }

        // Pre-increment
        LocalHourOffset& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        LocalHourOffset operator++(int)
        {
            LocalHourOffset original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        LocalHourOffset& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        LocalHourOffset operator--(int)
        {
            LocalHourOffset original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case LocalHourOffset::ReportIsUTCLocalTimeUnknown:
                case LocalHourOffset::ReportIsLocalTime:
                case LocalHourOffset::NotFitted:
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************IDENTITY NUMBER******************

    // Necessary where the NAME is not unique (i.e. two identical
    // NAMEs on the same network)
    class IdentityNumber
    {
    public:
        static constexpr uint8_t Width = 21;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 2097152u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 2097152u };

        static constexpr auto Span = 2097152u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(IdentityNumber myIdentityNumber);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr IdentityNumber FromConstant( T value )
        {
            return IdentityNumber{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr IdentityNumber() : _value( FromConstant( 0 ) ) { }

        explicit IdentityNumber( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr IdentityNumber(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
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

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline ISO11783Types::IndustryGroup Default<ISO11783Types::IndustryGroup>()
    {
        return ISO11783Types::IndustryGroup{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<ISO11783Types::IndustryGroup>()
    {
        return ISO11783Types::IndustryGroupWidth;
    }

    template<>
    constexpr inline bool IsValid( ISO11783Types::IndustryGroup value )
    {
        switch ( value )
        {
        case ISO11783Types::IndustryGroup::Global:
        case ISO11783Types::IndustryGroup::OnHighway:
        case ISO11783Types::IndustryGroup::AgricultureForestry:
        case ISO11783Types::IndustryGroup::Construction:
        case ISO11783Types::IndustryGroup::Marine:
        case ISO11783Types::IndustryGroup::IndustrialProcessControl:
        case ISO11783Types::IndustryGroup::Reserved0:
        case ISO11783Types::IndustryGroup::Reserved1:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline ISO11783Types::DeviceClass Default<ISO11783Types::DeviceClass>()
    {
        return ISO11783Types::DeviceClass{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<ISO11783Types::DeviceClass>()
    {
        return ISO11783Types::DeviceClassWidth;
    }

    template<>
    constexpr inline bool IsValid( ISO11783Types::DeviceClass value )
    {
        switch ( value )
        {
        case ISO11783Types::DeviceClass::Reserved2000:
        case ISO11783Types::DeviceClass::SystemTools:
        case ISO11783Types::DeviceClass::SafetySystems:
        case ISO11783Types::DeviceClass::InternetworkDevice:
        case ISO11783Types::DeviceClass::PowerManagementLighting:
        case ISO11783Types::DeviceClass::Steering:
        case ISO11783Types::DeviceClass::Propulsion:
        case ISO11783Types::DeviceClass::Navigation:
        case ISO11783Types::DeviceClass::Communications:
        case ISO11783Types::DeviceClass::InstrumentationGeneral:
        case ISO11783Types::DeviceClass::HVAC:
        case ISO11783Types::DeviceClass::DeckCargoFishing:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline ISO11783Types::Function Default<ISO11783Types::Function>()
    {
        return ISO11783Types::Function{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<ISO11783Types::Function>()
    {
        return ISO11783Types::FunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( ISO11783Types::Function value )
    {
        switch ( value )
        {
        case ISO11783Types::Function::InternetworkGateway:
        case ISO11783Types::Function::InternetworkRouter:
        case ISO11783Types::Function::InternetworkBridge:
        case ISO11783Types::Function::InternetworkRepeater:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline ISO11783Types::ManufacturerCode Default<ISO11783Types::ManufacturerCode>()
    {
        return ISO11783Types::ManufacturerCode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<ISO11783Types::ManufacturerCode>()
    {
        return ISO11783Types::ManufacturerCodeWidth;
    }

    template<>
    constexpr inline bool IsValid( ISO11783Types::ManufacturerCode value )
    {
        switch ( value )
        {
        case ISO11783Types::ManufacturerCode::FWMurphy:
        case ISO11783Types::ManufacturerCode::HemisphereGPS:
        case ISO11783Types::ManufacturerCode::Airmar:
        case ISO11783Types::ManufacturerCode::Maretron:
        case ISO11783Types::ManufacturerCode::LowranceElectronics:
        case ISO11783Types::ManufacturerCode::MercuryMarine:
        case ISO11783Types::ManufacturerCode::NautibusElectronic:
        case ISO11783Types::ManufacturerCode::BlueWaterData:
        case ISO11783Types::ManufacturerCode::Westerbeke:
        case ISO11783Types::ManufacturerCode::OffshoreSystemsUK:
        case ISO11783Types::ManufacturerCode::Bombardier:
        case ISO11783Types::ManufacturerCode::CPacSystemsAB:
        case ISO11783Types::ManufacturerCode::XantrexTechnology:
        case ISO11783Types::ManufacturerCode::Yanmar:
        case ISO11783Types::ManufacturerCode::ABVolvoVolvoPenta:
        case ISO11783Types::ManufacturerCode::MoritzAerospace:
        case ISO11783Types::ManufacturerCode::BeedeElectrical:
        case ISO11783Types::ManufacturerCode::FloscanInstrument:
        case ISO11783Types::ManufacturerCode::JeppesenMarine:
        case ISO11783Types::ManufacturerCode::MysticValleyCommunications:
        case ISO11783Types::ManufacturerCode::ActiaCorporation:
        case ISO11783Types::ManufacturerCode::DisenosYTechnologia:
        case ISO11783Types::ManufacturerCode::DNAGroup:
        case ISO11783Types::ManufacturerCode::AetnaEngineering:
        case ISO11783Types::ManufacturerCode::EMMINetwork:
        case ISO11783Types::ManufacturerCode::ZFMarineElectronics:
        case ISO11783Types::ManufacturerCode::Garmin:
        case ISO11783Types::ManufacturerCode::YachtMonitoringSolutions:
        case ISO11783Types::ManufacturerCode::EvinrudeBRP:
        case ISO11783Types::ManufacturerCode::ERide:
        case ISO11783Types::ManufacturerCode::HondaMotor:
        case ISO11783Types::ManufacturerCode::HamiltonJet:
        case ISO11783Types::ManufacturerCode::Teleflex:
        case ISO11783Types::ManufacturerCode::Raymarine:
        case ISO11783Types::ManufacturerCode::Navionics:
        case ISO11783Types::ManufacturerCode::JapanRadionCo:
        case ISO11783Types::ManufacturerCode::NorthstarTechnologies:
        case ISO11783Types::ManufacturerCode::FurunoUSA:
        case ISO11783Types::ManufacturerCode::Trimble:
        case ISO11783Types::ManufacturerCode::Simrad:
        case ISO11783Types::ManufacturerCode::LITTON:
        case ISO11783Types::ManufacturerCode::KvasarAB:
        case ISO11783Types::ManufacturerCode::MMP:
        case ISO11783Types::ManufacturerCode::VectorCantech:
        case ISO11783Types::ManufacturerCode::SanshinIndustries:
        case ISO11783Types::ManufacturerCode::FariaInstruments:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline ISO11783Types::AcknowledgementType Default<ISO11783Types::AcknowledgementType>()
    {
        return ISO11783Types::AcknowledgementType{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<ISO11783Types::AcknowledgementType>()
    {
        return ISO11783Types::AcknowledgementTypeWidth;
    }

    template<>
    constexpr inline bool IsValid( ISO11783Types::AcknowledgementType value )
    {
        switch ( value )
        {
        case ISO11783Types::AcknowledgementType::ACK:
        case ISO11783Types::AcknowledgementType::NACK:
        case ISO11783Types::AcknowledgementType::NACK_AD:
        case ISO11783Types::AcknowledgementType::NACK_Busy:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline ISO11783Types::GroupFunction Default<ISO11783Types::GroupFunction>()
    {
        return ISO11783Types::GroupFunction::ConnectionAbort;
    }
    template<>
    constexpr inline uint32_t Width<ISO11783Types::GroupFunction>()
    {
        return ISO11783Types::GroupFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( ISO11783Types::GroupFunction value )
    {
        switch ( value )
        {
        case ISO11783Types::GroupFunction::ConnectionModeRequestToSend:
        case ISO11783Types::GroupFunction::ConnectionModeClearToSend:
        case ISO11783Types::GroupFunction::EndOfMessageAcknowledgement:
        case ISO11783Types::GroupFunction::BroadcastAnnounceMessage:
        case ISO11783Types::GroupFunction::ConnectionAbort:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::ISO11783Types
{
    // Structures


}
