/// Diagnostic Item classes for managed retrieval and display of various Diagnostic types
///
/// This file contains an abstract base class (DiagnosticItemBase), a derived class for Text items (DiagnosticTextItem)
/// and two templated derived classes DiagnosticValueItem<> and DiagnosticEnumItem<> for HJ and AVX3 types.
/// The constructors define what type of diagnostic an instance is, and how and where it is to be
/// retrieved from. The DiagnosticEnumItem supports normal enums and enum flags (DiagnosticType::Flags).
///


#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HJProtocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Binary.h"
#include "HamRTime/Utilities/StringHelper.h"

namespace AVX3
{

    enum class DiagnosticProvider
    {
        // None, means the Diagnostic is generated locally or comes from the SystemModel
        None,
        PropulsionLine,
        JetSteering,
        JetReverse,
        ElectricalSystemInterface
    };

    enum class DiagnosticType
    {
        // Numeric is a PGNValueDiagnostic that contains an HJ or AVX3 numeric type
        Numeric,
        // Level is a PGNLevelDiagnostic that contains an HJ or AVX3 numeric type
        Level,
        // Flags is a PGNValueDiagnostic that contains an enum
        Enum,
        // Flags is a PGNValueDiagnostic that contains an enum, where the enum values
        // (0,1,2,3, etc.) indicate the bit that is set
        Flags
    };

    /// In the context of the rest of the system and Field Support, "Diagnostic" / "Diagnostic Subsystem" has quite a well defined meaning,
    /// which is  diagnostic values that are retrieved using one of the XXXDiagnostic PGNs. Here the definition is a bit wider as in the
    /// context of the LCU GUI "Diagnostics" just means some information about the system, retrieved in any one of a number of different
    /// ways (Diagnostic Subsystem / broadcast PGNs / Label requests etc). The "DiagnosticItem" classes here are more
    /// like "NodeItemViewModel" in FieldSupport...
    ///
    class DiagnosticItemBase
    {
    public:
        // Maximum Text size of a rendered diagnostic item
        // This is limited by the available space on the screen,
        // but is somewhat of a guess given the use of proportional fonts.
        static constexpr uint32_t MaxValueLabelSize = 30;

        static constexpr int32_t DefaultUpdateInterval = 1000;
        static constexpr int32_t SlowestUpdateInterval = 60000;
        static constexpr int32_t NoUpdateInterval = -1;
        static constexpr uint32_t ExpiryMultiplier = 3;

    protected:
        // Protected constructor for use by derived concrete classes
        DiagnosticItemBase() = delete;
        DiagnosticItemBase( const char* ptitle, DiagnosticProvider diagnosticProvider, const uint32_t pgn, HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode,
                            const HamJet::Types::HJTypes::LabelType labelType, uint32_t decimalPlaces = 0, bool isFitted = true ):
            _DecimalPlaces( decimalPlaces ),
            _updateInterval( NoUpdateInterval ),
            // Ensure all diagnostics are 'Expired' on startup
            _lastUpdate( UINT32_MAX - SlowestUpdateInterval * ExpiryMultiplier ),
            _isFitted( isFitted ),
            _pTitle( ptitle ),
            _DiagnosticFunctionProvider( diagnosticProvider ),
            _PGN( pgn ),
            _DiagnosticCode( diagnosticCode ),
            _LabelType( labelType )
        {
        }

    public:

        const char* TitleText() { return _pTitle; }
        void SetTitleText( const char* ptitle ) { _pTitle = ptitle; }

        DiagnosticProvider DiagnosticFunctionProvider() const { return _DiagnosticFunctionProvider; }
        uint32_t PGN() const { return _PGN; }
        HamJet::Types::AVX3Types::DiagnosticCode DiagnosticCode() const { return _DiagnosticCode; }
        HamJet::Types::HJTypes::LabelType LabelType() const { return _LabelType; }
        bool IsFitted() const { return _isFitted; }

        uint32_t Age();

        bool IsUpdateDue();

        bool IsExpired();

        // Diagnostic items are expired on startup. It stays expired when its not fitted ( not provider ).
        // Display "Unknown" when the diagnostic item `isFitted` ( has expected provider ), otherwise display "Not Fitted"
        const char* ExpiredSourceValueText() { return ( _isFitted ? "Unknown" : "Not Fitted" ); }

        virtual void SetValueText( const char* pvalue ) = 0;
        virtual void ValueText( char* pbuffer, uint32_t bufferSize ) = 0;

        virtual void AssignReading( uint32_t reading ) { }
        void SetIsFitted( bool value ) { _isFitted = value; }

        template<class T>
        void SetValueFromEnumType( T value, bool useAbbreviation );

        template<typename T>
        void SetValueFromEnumSource( const HamJet::Models::SystemModels::AVX3::Source<T>& source, T valueIfNonFunctional )
        {
            SetValueFromEnumType( source.Value( valueIfNonFunctional ), false );
        }

        template<class T>
        void SetValueFromValueType( T value );

        template<typename T>
        void SetValueFromSource( const HamJet::Models::SystemModels::AVX3::Source<T>& source )
        {
            SetValueFromValueType( source.Value( T::Error ) );
        }

        // Template specialisation for bool Source
        void SetValueFromSource( const HamJet::Models::SystemModels::AVX3::Source<bool>& source, bool parentValueIsNotFitted = false )
        {
            SetValueFromBool( source.Value( false ), parentValueIsNotFitted );
        }

        // Overload to deal with added suffix
        void SetValueFromSource( const HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::PercentageBipolarShortish>& source, const char* negativeSuffix, const char* positiveSuffix )
        {
            char buffer[MaxValueLabelSize];
            auto value = source.Value( HamJet::Types::HJTypes::PercentageBipolarShortish::Error );

            HamJet::Data::Utilities::Convert::ToString( HamJet::RTE::Math::Abs( value ), buffer, NUM_ELEMS( buffer ), _DecimalPlaces, _includedUnitsType );

            // No suffix for 0%
            if( value.IsInRange() && value != 0 )
            {
                // Add the suffix.
                HamJet::RTE::Utilities::StringHelper::Concatenate( buffer, NUM_ELEMS( buffer ), ( value < 0 ? negativeSuffix : positiveSuffix ) );
            }

            SetValueText( buffer );
        }

        void SetValueFromBool( bool value, bool parentValueIsNotFitted = false );

        virtual void SetValueViaFormat( const char* pformat, ... );

        static void SetUnitsInclusion( HamJet::Data::Utilities::Convert::UnitsInclusion unitsInclusion );

        // Getter and Setter for UpdateInterval
        int32_t GetUpdateInterval() const { return _updateInterval; }
        void SetUpdateInterval( int32_t interval ) { _updateInterval = interval; }

    protected:
        static HamJet::Data::Utilities::Convert::UnitsInclusion _includedUnitsType;
        const uint8_t _DecimalPlaces;
        int32_t _updateInterval;
        uint32_t _lastUpdate;
        bool _isFitted;

    private:
        const char* _pTitle;
        const DiagnosticProvider _DiagnosticFunctionProvider;
        const uint32_t _PGN;
        const HamJet::Types::AVX3Types::DiagnosticCode _DiagnosticCode;
        const HamJet::Types::HJTypes::LabelType _LabelType;

    };


    /// Holds the text model data for a status item
    /// This is the 'no frills' implementation that can be used to just store text in a PGN handler
    ///
    class DiagnosticTextItem : public DiagnosticItemBase
    {
    public:

        /// Use this constructor for 'System Model' diagnostics
        /// i.e. for entries whose value is pulled from a system model source
        ///
        explicit DiagnosticTextItem( const char* ptitle, uint8_t decimalPlaces = 0, bool isFitted = true ) :
            DiagnosticItemBase( ptitle, DiagnosticProvider::None, HamJet::Protocols::HJProtocol::PGNumber::PGNumberInvalid,
                    HamJet::Types::AVX3Types::DiagnosticCode::Invalid, HamJet::Types::HJTypes::LabelType::Invalid, decimalPlaces, isFitted )
        {
            _updateInterval = DefaultUpdateInterval;
        }

        /// Use this constructor for fixed-label items that do not change during the run-time of the node app
        /// e.g. Serial numbers, etc.
        ///
        DiagnosticTextItem( const char* ptitle, const char* pvalue ) :
            DiagnosticItemBase( ptitle, DiagnosticProvider::None, HamJet::Protocols::HJProtocol::PGNumber::PGNumberInvalid,
                                HamJet::Types::AVX3Types::DiagnosticCode::Invalid, HamJet::Types::HJTypes::LabelType::Invalid )
        {
            SetValueText( pvalue );
        }

        /// Use this constructor for retrieved-Label-PGs
        ///
        DiagnosticTextItem( const char* ptitle, DiagnosticProvider diagnosticProvider, HamJet::Types::HJTypes::LabelType labelType ) :
            DiagnosticItemBase( ptitle, diagnosticProvider, HamJet::Protocols::HJProtocol::PGNumber::PGNLabel,
                                HamJet::Types::AVX3Types::DiagnosticCode::Invalid, labelType, 0 )
        {
            _updateInterval = SlowestUpdateInterval;
        }

        /// And use this constructor for PGs that are rendered to Text in the PG Handler
        /// (such as bootloader, software and package version PG's)
        ///
        DiagnosticTextItem( const char* ptitle, DiagnosticProvider diagnosticProvider, uint32_t pgn ) :
            DiagnosticItemBase( ptitle, diagnosticProvider, pgn,
                                HamJet::Types::AVX3Types::DiagnosticCode::Invalid, HamJet::Types::HJTypes::LabelType::Invalid, 0 )
        {
            _updateInterval = SlowestUpdateInterval;
        }

        void SetValueText( const char* pvalue ) override;
        void ValueText( char* pbuffer, uint32_t bufferSize ) override;

        void SetValueViaFormat( const char* pformat, ... ) override;

    private:
        char _value[MaxValueLabelSize] = "";
    };


    /// DiagnosticValueItem is templated with HJ or AVX3 value types. It is used for retrievable Value or Level Diagnostics,
    /// but does not feature the text buffer of DiagnosticTextItem, so is a bit more space-efficient.
    /// It also only works with unsigned types.
    ///
    template<typename T>
    class DiagnosticValueItem : public DiagnosticItemBase
    {
    public:

        /// Use this constructor for Retrieved Level and Value Diagnostics that are HJ or AVX3 value types
        ///
        DiagnosticValueItem( const char* ptitle,
                             DiagnosticProvider diagnosticProvider,
                             DiagnosticType diagnosticType,
                             HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode,
                             uint8_t decimalPlaces = 0 ) :
            DiagnosticItemBase( ptitle, diagnosticProvider,
                                ( diagnosticType == DiagnosticType::Level ) ? HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnostic :
                                                                              HamJet::Protocols::HJProtocol::PGNumber::PGNValueDiagnostic,
                                diagnosticCode, HamJet::Types::HJTypes::LabelType::Invalid, decimalPlaces )
        {
            _updateInterval = DefaultUpdateInterval;
        }

        void AssignReading( uint32_t reading ) override
        {
            _reading = T( reading );
            _lastUpdate = HamJet::RTE::Timing::SystemTick::GetTickCount();
        }

        void SetValueText( const char* pvalue ) override
        {
            _DEBUG_ASSERT_INFO_( false, "SetValueText() Not callable" );
        }

        void ValueText( char* pbuffer, uint32_t bufferSize ) override
        {
            if ( IsExpired() )
            {
                HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, ExpiredSourceValueText() );
            }
            else
            {
                HamJet::Data::Utilities::Convert::ToString( _reading, pbuffer, bufferSize, _DecimalPlaces,
                                                            _includedUnitsType );
            }
        }

    protected:
        T _reading;
    };

    template<typename valueT, typename devianceT>
    class DeviantDiagnosticValueItemBase : public DiagnosticValueItem<valueT>
    {
    protected:
        // Protected constructor as this class is abstract
        DeviantDiagnosticValueItemBase( const char* ptitle,
                                        devianceT deviance,
                                        DiagnosticProvider diagnosticProvider,
                                        DiagnosticType diagnosticType,
                                        HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode,
                                        uint8_t decimalPlaces = 0,
                                        uint8_t devianceDecimalPlaces = 0 ) :
            DiagnosticValueItem<valueT>( ptitle, diagnosticProvider, diagnosticType, diagnosticCode, decimalPlaces ),
            _deviance( deviance ),
            _devianceDecimalPlaces (devianceDecimalPlaces)
        { }

        devianceT _deviance;
        uint8_t  _devianceDecimalPlaces;
    public:

        void ValueText( char* pbuffer, uint32_t bufferSize ) override
        {
            if ( DiagnosticItemBase::IsExpired() )
            {
                HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, DiagnosticItemBase::ExpiredSourceValueText() );
            }
            else
            {
                HamJet::Data::Utilities::Convert::ToString( DiagnosticValueItem<valueT>::_reading, _deviance,
                                                            pbuffer, bufferSize,
                                                            DiagnosticItemBase::_DecimalPlaces, _devianceDecimalPlaces,
                                                            DiagnosticItemBase::_includedUnitsType );
            }
        }
    };

    template<typename valueT>
    class PercentageDeviantDiagnosticValueItem : public DeviantDiagnosticValueItemBase<valueT, HamJet::Types::HJTypes::PercentageUnipolar>
    {
    public:

        /// Use this constructor for Retrieved Level and Value Diagnostics that are HJ or AVX3 value
        /// types that require an amount of possible deviance displayed in percentage
        ///
        PercentageDeviantDiagnosticValueItem( const char* ptitle,
                                              HamJet::Types::HJTypes::PercentageUnipolar deviance,
                                              DiagnosticProvider diagnosticProvider,
                                              DiagnosticType diagnosticType,
                                              HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode,
                                              uint8_t decimalPlaces = 0,
                                              uint8_t devianceDecimalPlaces = 0 ) :
            DeviantDiagnosticValueItemBase<valueT, HamJet::Types::HJTypes::PercentageUnipolar>( ptitle, deviance, diagnosticProvider,
                                                                                                diagnosticType, diagnosticCode, decimalPlaces, devianceDecimalPlaces )
        {
        }

    private:
    };

    template<typename valueT>
    class DeviantDiagnosticValueItem : public DeviantDiagnosticValueItemBase<valueT, valueT>
    {
    public:

        /// Use this constructor for Retrieved Level and Value Diagnostics that are HJ or AVX3 value
        /// types that require an amount of possible deviance displayed
        ///
        DeviantDiagnosticValueItem( const char* ptitle,
                                    valueT deviance,
                                    DiagnosticProvider diagnosticProvider,
                                    DiagnosticType diagnosticType,
                                    HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode,
                                    uint8_t decimalPlaces = 0,
                                    uint8_t devianceDecimalPlaces = 0 ) :
            DeviantDiagnosticValueItemBase<valueT, valueT>( ptitle, deviance, diagnosticProvider,
                                                            diagnosticType, diagnosticCode, decimalPlaces, devianceDecimalPlaces )
        {
        }

    private:
    };

    /// DiagnosticEnumItem is templated with HJ or AVX3 enum types. It is used for retrievable Value Diagnostics,
    /// that may be either 'normal' or flag enums.
    /// Like DiagnosticValueItem, DiagnosticEnumItem does not have a text buffer - the display text is render as-required,
    /// so this implementation is much more space-efficient than DiagnosticTextItem
    ///
    template<typename T>
    class DiagnosticEnumItem : public DiagnosticItemBase
    {
    public:

        /// Use this constructor for Retrieved Value Diagnostics that are HJ or AVX3 enums
        ///
        DiagnosticEnumItem( const char* ptitle,
                             DiagnosticProvider diagnosticProvider,
                             DiagnosticType diagnosticType,
                             HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode,
                             int32_t updateInterval = DefaultUpdateInterval ) :
            DiagnosticItemBase( ptitle, diagnosticProvider,
                                HamJet::Protocols::HJProtocol::PGNumber::PGNValueDiagnostic,
                                diagnosticCode, HamJet::Types::HJTypes::LabelType::Invalid ),
            _isFlags( diagnosticType == DiagnosticType::Flags )
        {
            _updateInterval = updateInterval;
        }

        void AssignReading( uint32_t reading ) override
        {
            static_assert( sizeof( T ) <= sizeof( uint32_t ), "DiagnosticEnumItem does not support enum types bigger that 32 bit" );
            // The limitation being the size of the reading field in the ValueDiagnostic PG

            _reading = (T)reading;
            _lastUpdate = HamJet::RTE::Timing::SystemTick::GetTickCount();
        }

        void SetValueText( const char* pvalue ) override
        {
            _DEBUG_ASSERT_INFO_( false, "SetValueText() Not callable" );
        }

        void ValueText( char* pbuffer, uint32_t bufferSize ) override;

    private:
        bool _isFlags;
        T _reading;
    };


    // Template implementations

    template<class T>
    void DiagnosticItemBase::SetValueFromEnumType( T value, bool useAbbreviation )
    {
        char buffer[MaxValueLabelSize];
        HamJet::Data::Utilities::Convert::EnumToString( value, buffer, NUM_ELEMS( buffer ), useAbbreviation );
        SetValueText( buffer );
    }

    template<class T>
    void DiagnosticItemBase::SetValueFromValueType( T value )
    {
        char buffer[MaxValueLabelSize];
        HamJet::Data::Utilities::Convert::ToString( value, buffer, NUM_ELEMS( buffer ), _DecimalPlaces, _includedUnitsType );
        SetValueText( buffer );
    }

    template<typename T>
    void DiagnosticEnumItem<T>::ValueText( char* pbuffer, uint32_t bufferSize )
    {
        if ( IsExpired() )
        {
            HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, ExpiredSourceValueText() );
        }
        else
        {
            if ( _isFlags )
            {
                if ( 0 == (uint32_t)_reading )
                {
                    // None of the flags are set
                    HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, "None" );
                }
                else
                {
                    // Iterate thru flags values, concatenating the enum's strings until we run out of space

                    // Ensure we start with a terminated buffer!
                    *pbuffer = 0;
                    uint32_t bufferLength = 0;

                    uint32_t reading = (uint32_t)_reading;

                    for ( uint32_t value = 0; reading != 0; ++value )
                    {
                        uint32_t mask = 0x0001 << value;
                        if ( ( reading & mask ) != 0 )
                        {
                            // We use abbreviated enum strings, cause we're trying to fit as much in as possible
                            const char* pflag = ToString( (T)value, true );
                            uint32_t flagLen = HamJet::RTE::Utilities::StringHelper::Length( pflag, MaxValueLabelSize );
                            if ( bufferLength + flagLen + 1 >= bufferSize )
                            {
                                // We've run out of space - try to add '...' - this may very well fail
                                HamJet::RTE::Utilities::StringHelper::Concatenate( pbuffer, bufferSize, "..." );

                                // and bug out - we've done our best - honestly!
                                break;
                            }
                            bufferLength = HamJet::RTE::Utilities::StringHelper::Concatenate( pbuffer, bufferSize, pflag );

                            // clear our bit
                            reading &= ~mask;

                            if ( reading != 0 )
                            {
                                // Not finished yet ... we'll need a comma!
                                bufferLength = HamJet::RTE::Utilities::StringHelper::Concatenate( pbuffer, bufferSize, "," );
                            }
                        }
                    }
                }
            }
            else
            {
                const char* penumString = ToString( _reading, false );
                // Copy handles nullptr ok
                HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, penumString );
            }
        }
    }

}
