using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Text.RegularExpressions;

namespace HamJet.Data.Utilities
{
    public class StringEqualityComparer : IEqualityComparer<string>
    {
        private Func<string, string> _normalise;

        public StringEqualityComparer( Func<string, string> normalise )
        {
            _normalise = normalise;
        }

        public bool Equals( string x, string y )
        {
            return _normalise( x ) == _normalise( y );
        }

        public int GetHashCode( string obj )
        {
            return _normalise( obj ).GetHashCode();
        }
    }

    public static partial class StringHelpers
    {
        public static string RemoveFromStart( this string target, string toBeRemoved )
        {
            if ( target.StartsWith( toBeRemoved ) )
            {
                return target.Remove( 0, toBeRemoved.Length );
            }

            return target;
        }

        /// <summary>
        /// Removes toBeRemoved from the end of the string (if the string ends in 'toBeRemoved')
        /// Otherwise just returns the same string
        /// </summary>
        public static string RemoveFromEnd( this string target, string toBeRemoved )
        {
            if ( target.EndsWith( toBeRemoved ) )
            {
                return target.Remove( target.Length - toBeRemoved.Length );
            }

            return target;
        }

        /// <summary>
        /// Converts a PascalCase or camelCase identifier, uppercase initialisms, into a human-readable display label
        /// by inserting spaces at word boundaries.
        /// e.g. "EthernetInterfaceSettings" becomes "Ethernet Interface Settings"
        /// e.g. "HJECSThingyThing" becomes "HJECS Thingy Thing"
        /// e.g. "DCBusVoltage" becomes "DC Bus Voltage"
        /// </summary>
        public static string ToDisplayLabel( this string identifier )
        {
            if ( string.IsNullOrEmpty( identifier ) )
            {
                return identifier;
            }

            // Lowercase to uppercase:
            // "thingyThing" -> "thingy Thing"
            var result = Regex.Replace( identifier, "([a-z])([A-Z])", "$1 $2" );

            // Acronym to normal word:
            // "HJECSThingy" -> "HJECS Thingy"
            //
            // Require at least two letters in the acronym to avoid
            // interpreting "IPv4" as "I Pv4".
            result = Regex.Replace( result, "([A-Z]{2,})([A-Z][a-z])","$1 $2" );

            // Word to numeric component:
            // "Bus2" -> "Bus 2"
            // But leaves things such as "v4" intact.
            result = Regex.Replace( result, "([a-z]{2,})([0-9]+)","$1 $2" );

            // Numeric component to following word:
            // "2Status" -> "2 Status"
            result = Regex.Replace( result, "([0-9])([A-Z])", "$1 $2" );

            return result;
        }


         public static string SubStringUpto( this string target, char ch )
        {
            int firstndex = target.IndexOf( ch );
            return ( firstndex == -1 ) ? "" : target.Substring( 0, firstndex );
        }

        // Returns the Substring between the start and end tags.
        // Returns null if startTag or endTag do not exist in the target string,
        // or if the endTag occurs before the start tag
        // When:
        //   greedy == true, the returned result will be as large as possible
        //                   (i.e the end tag used will be the last occurence in the string)
        //   greedy == false, the returned result will be as small as possible
        //                   (i.e. the end tag used will be the first occurence after the start tag)
        public static string Between( this string target, string startTag, string endTag, bool greedy = true )
        {
            int startIndex = target.IndexOf( startTag );
            int endIndex = greedy ? target.LastIndexOf( endTag )
                                  : target.IndexOf( endTag, startIndex );

            if ( ( startIndex > 0 ) && ( endIndex > 0 ) && ( startIndex < endIndex ) )
            {
                return target.Substring( startIndex + startTag.Length, endIndex - ( startIndex + startTag.Length ) );
            }

            return null;
        }

        // Returns the Substring after the start tag.
        // Returns null if startTag does not exist in the target string
        public static string After( this string target, string startTag )
        {
            int startIndex = target.IndexOf( startTag );

            if ( startIndex > 0 )
            {
                return target.Substring( startIndex + startTag.Length );
            }

            return null;
        }

        /// <summary>
        /// Convert the double to a string with the same number of decimal places as resolution
        /// </summary>
        public static string ToString(this double value, double resolution)
        {
            int decimals;

            if (double.IsNaN(resolution) || resolution >= 1)
            {
                decimals = 0;
            }
            else if (resolution >= 0.1)
            {
                decimals = 1;
            }
            else if (resolution >= 0.01)
            {
                decimals = 2;
            }
            else if (resolution >= 0.001)
            {
                decimals = 3;
            }
            else if (resolution >= 0.0001)
            {
                decimals = 4;
            }
            else if (resolution >= 0.00001)
            {
                decimals = 5;
            }
            else if (resolution >= 0.000001)
            {
                decimals = 6;
            }
            else if (resolution >= 0.0000001)
            {
                decimals = 7;
            }
            else if (resolution >= 0.00000001)
            {
                decimals = 8;
            }
            else if (resolution >= 0.000000001)
            {
                decimals = 9;
            }
            else
            {
                decimals = 10;
            }

            // Format with fixed decimals, invariant culture
            string s = value.ToString("F" + decimals, CultureInfo.InvariantCulture);

            if (decimals > 0)
            {
                // Trim trailing zeros
                s = s.TrimEnd('0');

                // Trim trailing decimal separator if all decimals were zeros
                var sep = CultureInfo.InvariantCulture.NumberFormat.NumberDecimalSeparator;
                if (s.EndsWith(sep, StringComparison.Ordinal))
                {
                    s = s.Substring(0, s.Length - sep.Length);
                }
            }

            return s;
        }

        /// <summary>
        /// Extracts the first signed integer, decimal or scientific-notation number from the input.
        /// Leading and trailing text is ignored; separate numbers are not joined together.
        /// </summary>
        /// <remarks>
        /// This extracts a numeric fragment rather than validating the entire input. For example,
        /// "12 V, limit 24 V" produces 12 and "1.2.3" produces 1.2. The matched number uses a
        /// decimal point and is parsed using the current culture.
        /// </remarks>
        /// <param name="input">Text containing a number, optionally surrounded by labels or units.</param>
        /// <param name="numericValue">The finite parsed value, or NaN when extraction or parsing fails.</param>
        /// <returns>True when the first numeric match parses as a finite double; otherwise false.</returns>
        public static bool ToDoubleIgnoringAlphas( this string input, out double numericValue )
        {
            if ( input is null )
            {
                numericValue = double.NaN;
                return false;
            }

            // Extract the first number, including its optional scientific exponent.
            Match number = ENotationRegex().Match( input );
            if ( number.Success && double.TryParse( number.Value, out numericValue ) &&
                 double.IsFinite( numericValue ) )
            {
                return true;
            }
            else
            {
                numericValue = double.NaN;
                return false;
            }
        }

        [GeneratedRegex( @"[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?" )]
        private static partial Regex ENotationRegex();

        public static string RemoveWhitespace( this string input )
        {
            return string.Concat( input.ToCharArray().Where( c => !char.IsWhiteSpace( c ) ) );
        }

        public static string RemoveWhitespaceAndPunctuation( this string input )
        {
            return string.Concat( input.ToCharArray().Where( c => char.IsLetterOrDigit( c ) ) );
        }

        public static string RemoveWhitespaceAndPunctuationExcept( this string input, params char[] except )
        {
            return string.Concat( input.ToCharArray().Where( c => char.IsLetterOrDigit( c ) || except.Contains( c ) ) );
        }

        /// <summary>
        /// Capitalises the first character of a string.
        /// Leaves the remaining characters unchanged.
        /// </summary>
        public static string Capitalise( this string input )
        {
            if ( input.Length > 1 )
            {
                return string.Concat( char.ToUpper( input[0] ), input.Substring( 1 ) );
            }
            else
            {
                return input.ToUpper();
            }
        }

        /// <summary>
        /// Converts a string to Pascal Case.
        /// Splits input string on whitespace and capitalises the first character of each word and then concatenates the result.
        /// </summary>
        public static string ToPascalCase( this string input )
        {
            return string.Concat( input.Split( null ).Select( word => word.RemoveWhitespaceAndPunctuation().Capitalise() ) );
        }

        // returns either:
        //     the original string, or
        //     null, if the string was null, or
        //     null, if the string was empty
        public static string NullIfEmpty( this string input )
        {
            return string.IsNullOrEmpty( input ) ? null : input;
        }

        public static string Truncate( this string input, int maxLength )
        {
            if ( string.IsNullOrEmpty( input ) || ( input.Length <= maxLength ) )
            {
                return input;
            }

            // Truncate it
            return input.Substring( 0, maxLength );
        }

        public static bool EqualsAny( this string input, params string[] comparees )
        {
            foreach ( string comparison in comparees )
            {
                if ( input.Equals( comparison, System.StringComparison.OrdinalIgnoreCase ) )
                {
                    return true;
                }
            }
            return false;
        }

        public static string MethodName( this object input, [CallerMemberName] string methodName = null )
        {
            return $"{input.GetType().Name}.{methodName}()";
        }

        public static string MethodName( [CallerMemberName] string methodName = null )
        {
            return $"{methodName}()";
        }

        public enum DataSizeNotation
        {
            Binary,
            IEC,
            Decimal
        }

        /// <summary>
        /// <paramref name="byteCount"/> The original size in bytes ( 8 bits )
        /// <paramref name="notationFormat"/> is supported in the following ways:
        /// [    Binary :   Kilobyte (KB) is 1024 bytes, Megabyte (MB) is 1048576 bytes, etc    ]
        /// [    IEC:       Kibibyte (KiB) is 1024 bytes, Mebibyte (MiB) is 1048576 bytes, etc    ]
        /// [    Decimal :  Kilobyte (KB) is 1000 bytes, Megabyte (MB) is 1000000 bytes, etc    ]
        /// </summary>
        public static string ToDataSizeString( this long byteCount, DataSizeNotation notationFormat = DataSizeNotation.Binary )
        {
            long ebLimit = 1152921504606846976;
            long pbLimit = 1125899906842624;
            long tbLimit = 1099511627776;
            long gbLimit = 1073741824;
            long mbLimit = 1048576;
            long kbLimit = 1024;

            var ebSuffix = "EB";
            var pbSuffix = "PB";
            var tbSuffix = "TB";
            var gbSuffix = "GB";
            var mbSuffix = "MB";
            var kbSuffix = "KB";
            var bSuffix  = " B";

            switch ( notationFormat )
            {
                case DataSizeNotation.Binary:
                    // Sweet as
                    break;

                case DataSizeNotation.IEC:
                    // Limits stay the same, suffixes need changed
                    ebSuffix = "EiB";
                    pbSuffix = "PiB";
                    tbSuffix = "TiB";
                    gbSuffix = "GiB";
                    mbSuffix = "MiB";
                    kbSuffix = "KiB";
                    bSuffix  = "  B";
                    break;

                case DataSizeNotation.Decimal:
                    // Suffixes stay the same, limits need changed
                    ebLimit = 1000000000000000000;
                    pbLimit = 1000000000000000;
                    tbLimit = 1000000000000;
                    gbLimit = 1000000000;
                    mbLimit = 1000000;
                    kbLimit = 1000;
                    break;

                default:
                    // Should have already Excepted, but hey whatever
                    throw new ArgumentException( $"notationFormat argument '{notationFormat}' not supported" );

            }

            string fileSizeText;

            // Exa/Exbi sized
            if ( byteCount >= ebLimit )
            {
                fileSizeText = $"{( (double)byteCount / ebLimit ):N1} {ebSuffix}";
            }
            // Peta/Pebi sized
            else if ( byteCount >= pbLimit )
            {
                fileSizeText = $"{( (double)byteCount / pbLimit ):N1} {pbSuffix}";
            }
            // Tera/Tebi sized
            else if ( byteCount >= tbLimit )
            {
                fileSizeText = $"{( (double)byteCount / tbLimit ):N1} {tbSuffix}";
            }
            // Giga/Gibi sized
            else if ( byteCount >= gbLimit )
            {
                fileSizeText = $"{( (double)byteCount / gbLimit ):N1} {gbSuffix}";
            }
            // Mega/Mibi sized
            else if ( byteCount >= mbLimit )
            {
                fileSizeText = $"{( (double)byteCount / mbLimit ):N1} {mbSuffix}";
            }
            // Kilo/Kibi sized
            else if ( byteCount >= kbLimit )
            {
                fileSizeText = $"{( (double)byteCount / kbLimit ):N1} {kbSuffix}";
            }
            // Byte sized
            else
            {
                fileSizeText = $"{byteCount} {bSuffix}";
            }

            return fileSizeText;
        }

        public static bool IsTrue( this string value )
        {
            return ( value != null ) && ( value.StartsWith( "T" ) || value.StartsWith( "t" ) );
        }

        public static List<(string Field, string Value)> SplitIntoFieldValuePairs( this string value, char assignment, char separator )
        {
            // Given a string of the format:
            // "A=B C=D E=F" (coincidentally, the exact format for IParameterGroup.ToString()).
            // Split into {("A","B"), ("C", "D"), ("E","F")}, given assignment '=' and separator ' '.
            // The assignment and separator arguments can be changed to support strings of different formats, e.g.:
            // "A:B,C:D,E:F" into the equivalent.
            // This differs from a simple Split( separator ) in that it ignores multiple occurrences of
            // the separator before the next assignment character, i.e. "A=B U V C=D" will be correctly split
            // into {("A","B U V"), ("C","D")} (which can be the case for IParameterGroup fields with units).
            List<(string, string)> result = new List<(string, string)>();
            var tokens = value.Split( assignment ).ToList();
            string fieldName = null;
            for ( int i = 0; i < tokens.Count; i++ )
            {
                var subtokens = tokens[i].Split( separator ).ToList();
                if ( i != 0 )
                {
                    // Handle all but the last item ignoring the last subtoken, as that will be the next fieldName,
                    // however for the last subtoken it isn't the next FieldName, it's just the last value subtoken.
                    // Most of the time valueCount will be 1, except where there are units added.
                    int valueCount = ( i < ( tokens.Count - 1 ) ) ? subtokens.Count - 1 : subtokens.Count;
                    string fieldValue = string.Join( $"{separator}", subtokens.Take( valueCount ) );
                    result.Add( (fieldName, fieldValue) );
                }
                // else: just store the field name for next time
                fieldName = subtokens.LastOrDefault();
            }

            return result;
        }

        public static string ToTwoEvenLines( string label )
        {
            // We want the label to consist of two lines without breaking word.

            // Split on spaces
            string[] lines = label.Split( ' ' );

            if ( lines.Length < 1 )
            {
                // Empty string? Make it obvious.
                return "???\n";
            }
            else if ( lines.Length == 1 )
            {
                // One word. Add empty line.
                return label + '\n';
            }
            else
            {
                // Build the two line label from two ends.
                // Spread the words evenly.
                int wordIndexForFirstLine = 0;
                StringBuilder firstLine = new StringBuilder( lines[wordIndexForFirstLine] );
                int wordIndexForSecondLine = lines.Length - 1;
                StringBuilder secondLine = new StringBuilder( lines[wordIndexForSecondLine] );

                // We have already added two words.
                int remainingWordCount = lines.Length - 2;

                while ( remainingWordCount > 0 )
                {
                    if ( firstLine.Length > secondLine.Length )
                    {
                        // The first line is longer. The second line needs to grow.
                        wordIndexForSecondLine--;
                        secondLine.Insert( 0, lines[wordIndexForSecondLine] + ' ' );
                    }
                    else
                    {
                        // The second line is longer. The first line needs to grow.
                        wordIndexForFirstLine++;
                        firstLine.Append( ' ' + lines[wordIndexForFirstLine] );
                    }

                    remainingWordCount--;
                }
                firstLine.AppendLine();

                return firstLine.ToString() + secondLine.ToString();
            }
        }

        /// <summary>
        /// Join IEnumerable<string> strings together with separator and return the result.
        /// If a string being joined contains only whitespace, then do not insert a preceding or
        /// following separator.
        /// </summary>
        public static string JoinPreservingWhitespace( string separator, IEnumerable<string> strings )
        {
            var stringsArr = strings.ToArray();

            if ( stringsArr.Length == 0 )
            {
                return string.Empty;
            }

            var result = new StringBuilder();

            var prev = stringsArr[0];
            result.Append( prev );

            for ( int i = 1; i < stringsArr.Length; i++ )
            {
                if ( ( prev.Trim().Length > 0 ) &&
                     ( i < stringsArr.Length - 1 ) &&
                     ( stringsArr[i].Trim().Length > 0 ) )
                {
                    // Not all whitespace, insert a separator
                    result.Append( separator );
                }

                result.Append( stringsArr[i] );
                prev = stringsArr[i];
            }

            return result.ToString();
        }

        /// <summary>
        /// Checks that a string is not null, white space, or empty, as a string extension
        /// </summary>
        /// <returns>True if the string exists and contains some form of text, otherwise false</returns>
        public static bool IsText( this string text )
        {
            return ( !string.IsNullOrWhiteSpace( text ) && !string.IsNullOrEmpty( text ) );
        }
    }
}
