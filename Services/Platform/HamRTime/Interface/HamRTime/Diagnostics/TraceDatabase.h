/// A Trace Database is a database of strings that come from some kind of Diagnostic trace.
/// These can be used to log, by category, text for later retrieval by Diagnostics.
///
/// This is currently specifically designed for lwIPDiagnostics, but putting it in HamRTime enables Platform-generic unit tests,
/// as well as providing for the slim chance of re-use.
///
/// The key for the Database is the title, and the content is newline separated strings concatenated until the next title.
/// Extra control characters will be removed, and each entry under a title will have a newline inserted as a separator between calls to Add.
///
/// This requires that the call site providing the strings from the trace will have the following format:
/// Add( "SomethingThatCanBeParsedAsATitle" );
/// Add( "SomeDataLine1" );
/// Add( "SomeDataLine2" );
/// Add( "SomethingThatCanBeParsedAsAnotherTitle" );
/// Add( "SomeOtherDataLine1" );
///
/// with the Title enum satisfying the requirements of an EnumMap (contiguous, from 0)
/// enum class Title
/// {
///     SomethingThatCanBeParsedAsATitle = 0,
///     SomethingThatCanBeParsedAsAnotherTitle
/// };
///
/// and the TryParseTitle function object type being one with:
/// struct TryParseTitle
/// {
///     std::optional<Title> operator()( const char* pstring ) {...};
/// }
/// that returns a Title if it could be parsed, or a nullopt if not.
///
/// This will result in a database of the form:
/// [SomethingThatCanBeParsedAsATitle] => "SomeDataLine1\nSomeDataLine2"
/// [SomethingThatCanBeParsedAsAnotherTitle] => "SomeOtherDataLine1"
///

#pragma once

#include <optional>
#include "HamRTime/Collections/Array.h"
#include "HamRTime/Collections/EnumMap.h"
#include "HamRTime/Utilities/StringHelper.h"

namespace HamJet::RTE::Diagnostics
{
    // Note: MaximumTraceLength excludes the trailing '\0'
    template<typename Title, typename TryParseTitle, uint32_t TitleCount, uint32_t MaximumTraceLength>
    class TraceDatabase
    {
    public:
        TraceDatabase() = default;

        /// Add a line of trace text to the database.
        /// If the line is identified as a title this is treated as a new trace, otherwise
        /// the text will be appended to the previous trace.
        ///
        void Add( const char* format, ... )
        {
            va_list args;
            va_start( args, format );
            VAdd( format, args );
            va_end( args );
        }

        /// Implementation for Add that takes the variable arguments as
        /// a 'va_list' type. Public so that the C interop interface can access it.
        void VAdd( const char* format, va_list args )
        {
            TraceBuffer temp;
            Utilities::StringHelper::VFormat( temp.begin(), temp.Capacity(), format, args );
            const auto title = TryParseTitle{}( temp.begin() );
            if ( title.has_value() )
            {
                if ( auto* pitem = _traces.At( title.value() );
                     pitem != nullptr )
                {
                    _lastTitle = title.value();
                    *pitem = {};
                }
            }
            else if ( _lastTitle.has_value() )
            {
                if ( auto* pitem = _traces.At( _lastTitle.value() );
                     pitem != nullptr )
                {
                    if ( *( pitem->begin() ) != '\0' )
                    {
                        // Not empty, this isn't the first Add:
                        Utilities::StringHelper::Concatenate( pitem->begin(), pitem->Capacity(), "\n" );
                    }
                    Utilities::StringHelper::Concatenate( pitem->begin(), pitem->Capacity(), temp.begin(), &NoNewlinesOrTabs );
                }
            }
            // else: This isn't a Title, but we haven't seen a Title yet, we have no choice but to drop
        }

        /// Attempt to access the entire trace with the given title.
        /// Returns an empty string if there is no result, never nullptr.
        ///
        const char* Get( Title title ) const
        {
            if ( const auto* pitem = _traces.At( title );
                 pitem != nullptr )
            {
                return pitem->begin();
            }
            return "";
        }

    private:
        // Null-terminated character array. Using FixedSizeArray for its copy-ability.
        // Note also that the default constructed FixedSizeArray<char> is filled with '\0'.
        // +1 for a trailing '\0' which is not included in the length given.
        using TraceBuffer = Collections::FixedSizeArray<char, MaximumTraceLength +1>;

        static bool NoNewlinesOrTabs( char c )
        {
            // Filter out control characters
            return ( c != '\n' && c != '\r' && c != '\t' );
        }

        // Note: This database is likely going to be large, but will only exist at point of use, not here in HamRTime.
        // Plan accordingly.
        using Database = Collections::EnumMap<Title, TraceBuffer, TitleCount>;
        Database _traces;
        std::optional<Title> _lastTitle;
    };
}
