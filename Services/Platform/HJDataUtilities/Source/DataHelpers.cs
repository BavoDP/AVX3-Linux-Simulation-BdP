using System;
using System.IO;
using System.Text;
using System.Linq;
using System.Xml.Serialization;
using System.Text.RegularExpressions;
using System.Security.Principal;
using System.Security.Cryptography;
using System.Collections.Generic;
using System.Globalization;
using System.Xml;

using HamJet.Diagnostics.App;

namespace HamJet.Data.Utilities
{
    public static class DataHelpers
    {
        // PENDING: Possibly rename the DateTimeFormats to be more descriptive.
        public const string DateTimeFormat = "yyyy_MM_dd_HHmm";
        public const string DateTimeFormat2 = "yyyy_MM_dd_HHmmss";
        public const string DateTimeFormat3 = "dd/MM/yyyy HH:mm:ss.fff";
        public const string DateTimeFormat4 = "yyyy-MM-dd+HH-mm-ss";
        public const string DateTimeFormat5 = "dd MMM yyyy HH:mm:ss";
        public const string DateTimeFormat6 = "yyyyMMddHHmmss";
        public const string DateTimeFormat7 = "yyyy.MM.dd-HH:mm:ss";
        public const string DateTimeFormat8 = "yyyyMMdd+HHmmss";
        public const string DateTimeFormat9 = "yyyy-MM-ddTHH:mm:ss";
        public const string DateTimeFormat10 = "yyyyMMddHHmmss.fff";
        public const string DateTimeFormat11 = "yyyy-MM-dd HH:mm:ss.fff";
        public const string DateTimeFormat12 = "yyyyMMddHHmmssfff";

        public const string DateFormat = "yyyy_MM_dd";
        public const string DateFormat2 = "ddd dd MMM yyyy";
        public const string DateFormat3 = "dd MM yyyy";
        public const string DateFormat4 = "dddd dd MMMM yyyy";
        public const string DateFormat5 = "dd MMM yyyy";
        public const string DateFormat6 = "yyyy-MM-dd";
        public const string DateFormat7 = "yyyyMMdd";

        public const string TimeFormat = "HH:mm:ss.fff";
        public const string TimeFormat2 = "HH:mm:ss";

        public const string VoltageFormat = "{0:f1}";

        public class Jenkins96
        {
            uint a, b, c;

            public uint ComputeHash( byte[] data )
            {
                int len = data.Length;
                a = b = 0x9e3779b9;
                c = 0;
                int i = 0;
                while ( i + 12 <= len )
                {
                    a += (uint)data[i++] |
                        ( (uint)data[i++] << 8 ) |
                        ( (uint)data[i++] << 16 ) |
                        ( (uint)data[i++] << 24 );
                    b += (uint)data[i++] |
                        ( (uint)data[i++] << 8 ) |
                        ( (uint)data[i++] << 16 ) |
                        ( (uint)data[i++] << 24 );
                    c += (uint)data[i++] |
                        ( (uint)data[i++] << 8 ) |
                        ( (uint)data[i++] << 16 ) |
                        ( (uint)data[i++] << 24 );
                    this.Mix();
                }
                c += (uint)len;
                if ( i < len )
                    a += data[i++];
                if ( i < len )
                    a += (uint)data[i++] << 8;
                if ( i < len )
                    a += (uint)data[i++] << 16;
                if ( i < len )
                    a += (uint)data[i++] << 24;
                if ( i < len )
                    b += (uint)data[i++];
                if ( i < len )
                    b += (uint)data[i++] << 8;
                if ( i < len )
                    b += (uint)data[i++] << 16;
                if ( i < len )
                    b += (uint)data[i++] << 24;
                if ( i < len )
                    c += (uint)data[i++] << 8;
                if ( i < len )
                    c += (uint)data[i++] << 16;
                if ( i < len )
                    c += (uint)data[i++] << 24;
                this.Mix();
                return c;
            }

            private void Mix()
            {
                a -= b; a -= c; a ^= ( c >> 13 );
                b -= c; b -= a; b ^= ( a << 8 );
                c -= a; c -= b; c ^= ( b >> 13 );
                a -= b; a -= c; a ^= ( c >> 12 );
                b -= c; b -= a; b ^= ( a << 16 );
                c -= a; c -= b; c ^= ( b >> 5 );
                a -= b; a -= c; a ^= ( c >> 3 );
                b -= c; b -= a; b ^= ( a << 10 );
                c -= a; c -= b; c ^= ( b >> 15 );
            }
        }

        static DataHelpers()
        {
            OfflineUserName = GetSanitisedUserName();
            OfflineAppLogFolder = $"{GetSanitisedMachineName()}_{NormaliseUniquely( OfflineUserName )}";
        }

        public static string OfflineUserName { get; private set; }

        public static string OfflineAppLogFolder { get; private set; }

        public static string GenerateMD5Hash( byte[] input )
        {
#pragma warning disable SYSLIB0021 // Type or member is obsolete
            var MD5Provider = new System.Security.Cryptography.MD5CryptoServiceProvider();
#pragma warning restore SYSLIB0021 // Type or member is obsolete

            byte[] hash = MD5Provider.ComputeHash( input );

            var outputStringBuilder = new System.Text.StringBuilder();

            foreach ( byte octet in hash )
            {
                outputStringBuilder.Append( octet.ToString( "x2" ).ToLower() );
            }

            return ( outputStringBuilder.ToString() );
        }

        public static byte[] ReDim( byte[] array, int newArrayLength )
        {
            byte[] newArray = new byte[newArrayLength];

            Buffer.BlockCopy( array, 0, newArray, 0, array.Length );

            return newArray;
        }

        public static byte[] PadToFourByteBoundary( byte[] array )
        {
            if ( array.Length % 4 != 0 )
            {
                byte[] newArray = DataHelpers.ReDim( array, ( ( 4 * ( array.Length / 4 ) ) + 4 ) );

                for ( int index = array.Length; index < newArray.Length; index++ )
                {
                    newArray[index] = 0xff;
                }

                return newArray;
            }
            else
            {
                return array;
            }
        }

        public static byte[] GetChunk( byte[] array, UInt16 startIndex, UInt16 endIndex )
        {
            if ( startIndex < endIndex )
            {
                int chunkLength = (endIndex - startIndex);

                byte[] chunk = new byte[chunkLength];

                Buffer.BlockCopy( array, startIndex, chunk, 0, chunkLength );

                return chunk;
            }
            else
            {
                return array;
            }
        }

        public static byte[] Concatenate( byte[] array1, byte[] array2 )
        {
            byte [] concat = new byte [array1.Length + array2.Length];

            Buffer.BlockCopy( array1, 0, concat, 0, array1.Length );
            Buffer.BlockCopy( array2, 0, concat, array1.Length, array2.Length );

            return concat;
        }

        public static DateTime RoundToSeconds( DateTime dateAndTime )
        {
            return DateTime.ParseExact( String.Format( "{0:" + DateTimeFormat2 + "}", dateAndTime ),
                                        DateTimeFormat2, CultureInfo.InvariantCulture );
        }

        public static DateTime RoundToMinutes( DateTime dateAndTime )
        {
            return DateTime.ParseExact( String.Format( "{0:" + DateTimeFormat + "}", dateAndTime ),
                                        DateTimeFormat, CultureInfo.InvariantCulture );
        }

        public static DateTime RoundToDate( DateTime dateAndTime )
        {
            return DateTime.ParseExact( String.Format( "{0:" + DateFormat + "}", dateAndTime ),
                                        DateFormat, CultureInfo.InvariantCulture );
        }

        public static string GetPathLeaf( string fullPath )
        {
            char[] seperators = { Path.DirectorySeparatorChar };

            string[] fullPathItems = fullPath.Split( seperators );

            return fullPathItems[fullPathItems.Length - 1];
        }

        public static UInt64 ConvertDataToUInt64( byte[] data )
        {
            byte[] buffer = new byte[8];

            buffer[0] = data[5];
            buffer[1] = data[4];
            buffer[2] = data[3];
            buffer[3] = data[2];
            buffer[4] = data[1];
            buffer[5] = data[0];
            buffer[6] = 0;
            buffer[7] = 0;

            return BitConverter.ToUInt64( buffer, 0 );
        }

        public static byte[] ConvertUInt64ToData( UInt64 value )
        {
            byte[] data = new byte[6];

            byte[] buffer = BitConverter.GetBytes( value );

            data[0] = buffer[5];
            data[1] = buffer[4];
            data[2] = buffer[3];
            data[3] = buffer[2];
            data[4] = buffer[1];
            data[5] = buffer[0];

            return data;
        }

        public static UInt16 ConvertDataToUInt16( byte[] data )
        {
            byte[] buffer = new byte[2];

            buffer[0] = data[1];
            buffer[1] = data[0];

            return BitConverter.ToUInt16( buffer, 0 );
        }

        public static byte[] ConvertUInt16ToData( UInt16 value )
        {
            byte[] data = new byte[2];

            byte[] buffer = BitConverter.GetBytes( value );

            data[0] = buffer[1];
            data[1] = buffer[0];

            return data;
        }

        public static byte[] ConvertAddressToData( UInt32 address )
        {
            UInt16 addressLow = Convert.ToUInt16( address & 0xFFFF );
            UInt16 addressHigh = Convert.ToUInt16( ( address >> 16 ) & 0xFFFF );

            return DataHelpers.Concatenate( BitConverter.GetBytes( addressLow ),
                                            BitConverter.GetBytes( addressHigh ) );
        }

        public static long ConvertBooleanToLong( bool value )
        {
            return ( value ? 1L : 0L );
        }

        public static long ConvertEnumToLong<T>( T value )
        {
            return (long)Convert.ToInt64( (object)value );
        }

        public static string DataToString( byte[] data )
        {
            string result = String.Empty;

            for ( uint index = 0; index < data.Length; index++ )
            {
                result += String.Format( "[{0:X2}]", data[index] );
            }

            return result;
        }


        /// <summary>
        /// Perform a deep Copy of the object.
        /// </summary>
        /// <typeparam name="T">The type of object being copied.</typeparam>
        /// <param name="source">The object instance to copy.</param>
        /// <returns>The copied object.</returns>
        public static T Clone<T>( T source )
        {
            //if ( !typeof( T ).IsSerializable )
            //{
            //    throw new ArgumentException( "The type must be serializable.", "source" );
            //}

            // Don't serialize a null object, simply return the default for that object
            if ( Object.ReferenceEquals( source, null ) )
            {
                return default( T );
            }

            XmlSerializer serializer = new XmlSerializer( typeof( T ) );
            Stream stream = new MemoryStream();
            using ( stream )
            {
                serializer.Serialize( stream, source );
                stream.Seek( 0, SeekOrigin.Begin );
                return (T)serializer.Deserialize( stream );
            }
        }

        public static string ExtractUserName( string domainUserName )
        {
            string userName = domainUserName;

            char[] seperators = { '\\' };

            string[] domainUserElements = domainUserName.Split( seperators );

            if ( domainUserElements.Length > 0 )
            {
                userName = domainUserElements[domainUserElements.Length - 1];
            }

            return userName;
        }

        public static string GetSanitisedUserName()
        {
            // '_' is a special character used to separate name elements in the repo file format so replace it with '-'
            // We don't want spaces in the file name elements in the repo file format so remove them from the Windows Username

#pragma warning disable CA1416 // Validate platform compatibility
            return DataHelpers.ExtractUserName( WindowsIdentity.GetCurrent().Name ).Replace( '_', '-' )
                                                                                   .Replace( " ", "" )
                                                                                   .ToLowerInvariant();
#pragma warning restore CA1416 // Validate platform compatibility
        }

        public static string GetSanitisedMachineName()
        {
            // From: https://learn.microsoft.com/en-us/windows-hardware/customize/desktop/unattend/microsoft-windows-shell-setup-computername
            // ComputerName cannot use spaces or any of the following characters: { | } ~ [ \ ] ^ ' : ; < = > ? @ ! " # $ % ` ( ) + / . , * &.
            //
            // '_' is a special character used to separate name elements in the repo file format so replace it with '-'

            return Environment.MachineName.Replace( '_', '-' );
        }

        public static string SanitiseEmailAddress( string emailAddress )
        {
            // The local part of an email address is permitted to include any special character as long as it is within a quoted string.
            //
            // '_' is a special character used to separate name elements in the repo file format so replace it with '-'
            // Since we are using the email address as part of the file paths within the repo we will
            // remove all invalid Windows path characters from the email address them to avoid problems.

            return emailAddress.Replace( '_', '-' )
                               .Replace( "<", "" )
                               .Replace( ">", "" )
                               .Replace( ":", "" )
                               .Replace( "\"", "" )
                               .Replace( "/", "" )
                               .Replace( "\\", "" )
                               .Replace( "|", "" )
                               .Replace( "?", "" )
                               .Replace( "*", "" )
                               .ToLowerInvariant();
        }

        public static double Round( double value, double resolution )
        {
            double result = value;

            if ( resolution != 0.0 )
            {
                double rawValue = Math.Round( value / resolution );

                result = ( rawValue * resolution );
            }

            return result;
        }

        public static Int64 ConvertToInt64( UInt32 rawValue, bool isSigned, uint width )
        {
            Int64 value = Convert.ToInt64( rawValue );

            try
            {
                if ( isSigned )
                {
                    if ( width <= 8 )
                    {
                        value = Convert.ToInt64( (SByte)rawValue );
                    }
                    else if ( width <= 16 )
                    {
                        value = Convert.ToInt64( (Int16)rawValue );
                    }
                    else if ( width <= 32 )
                    {
                        value = Convert.ToInt64( (Int32)rawValue );
                    }
                    else
                    {
                        value = Convert.ToInt64( (Int64)rawValue );
                    }
                }
            }
            catch ( InvalidCastException invalidCastException )
            {
                Record.Exception( invalidCastException );
            }
            catch ( OverflowException overflowException )
            {
                Record.Exception( overflowException );
            }

            return value;
        }

        public static string SimplifyWhiteSpace( string text )
        {
            StringBuilder simplifiedText = new StringBuilder();

            char[] seperators = { '\n', '\r', '\t', ' ' };

            string[] textElements = text.Split( seperators, StringSplitOptions.RemoveEmptyEntries );

            return string.Join( " ", textElements );
        }

        public static string FormatRevision( byte code, byte reworkLevel )
        {
            /// Code for a revision that is 'unreleased' (still in development).
            const byte _NoCode = 0;
            /// Character representation of a revision that is 'unreleased'.
            const char _UnreleasedLetter = '0';
            /// Code for a revision with no rework level
            const byte _NoRework = 0;

            string revisionText = String.Empty;

            if ( code == _NoCode )
            {
                revisionText = String.Format( "{0}", _UnreleasedLetter );
            }
            else
            {
                if ( code > 26 )
                {
                    revisionText = String.Format( "{0}{1}", (char)( ( ( code - 1 ) / 26 ) + 'A' - 1 ), (char)( ( ( code - 1 ) % 26 ) + 'A' ) );
                }
                else
                {
                    revisionText = String.Format( "{0}", (char)( ( ( code - 1 ) % 26 ) + 'A' ) );
                }

                if ( reworkLevel != _NoRework )
                {
                    revisionText = String.Format( "{0}{1}", revisionText, reworkLevel );
                }
            }

            return revisionText;
        }

        public static object ConvertToEnum<T>( string text )
        {
            return Enum.Parse( typeof( T ), Enum.GetName( typeof( T ), text ) );
        }

        public static DateTime ConvertToTimezone( string timezoneIdentifier, DateTime utcTimeStamp )
        {
            TimeZoneInfo timezone = TimeZoneInfo.FindSystemTimeZoneById( timezoneIdentifier );

            DateTime timeStamp = utcTimeStamp;

            if ( timezone != null )
            {
                timeStamp = TimeZoneInfo.ConvertTimeFromUtc( utcTimeStamp, timezone );
            }

            return timeStamp;
        }

        public static UInt32 GenerateBindingKey( DateTime dateAndTime, byte[] data )
        {
            // Create the Binding key as a 32 bit hash of the NodeRecord data prepended with the dateAndTime given
            // The reason for the date and time is so that even if the data is the same if it was created at a
            // different time then the binding key should differ. This protects us from the unlikely scenario of a binding key
            // collision, as we can retry with the same data and get a different binding key
            Int64 date = dateAndTime.ToBinary();
            byte[] datekey = new byte[8];
            datekey[0] = (byte)((date >> 0) & 0xFF);
            datekey[1] = (byte)((date >> 8) & 0xFF);
            datekey[2] = (byte)((date >> 16) & 0xFF);
            datekey[3] = (byte)((date >> 24) & 0xFF);
            datekey[4] = (byte)((date >> 32) & 0xFF);
            datekey[5] = (byte)((date >> 40) & 0xFF);
            datekey[6] = (byte)((date >> 48) & 0xFF);
            datekey[7] = (byte)((date >> 56) & 0xFF);

            int keyLength = datekey.Length + data.Length;
            byte[] key = new byte[keyLength];
            Buffer.BlockCopy(datekey, 0, key, 0, datekey.Length);
            Buffer.BlockCopy(data, 0, key, datekey.Length, data.Length);

            Jenkins96 hasher = new Jenkins96();
            return hasher.ComputeHash(key);
        }

        public static void Deserialise( string value, ref bool deserialisedValue )
        {
            deserialisedValue = value.EqualsAny( "True", "T", "1", "Yes", "Y" );
        }

        public static void Deserialise( string value, ref byte deserialisedValue )
        {
            // This takes the leading numeric value, and ignores any training alpha (units, etc.)
            Match match = Regex.Match( value, "[0-9]+" );

            if ( !match.Success || !byte.TryParse( match.Value, out deserialisedValue ))
            {
                deserialisedValue = default;
            }
        }

        public static void Deserialise( string value, ref sbyte deserialisedValue )
        {
            // This takes the leading numeric value (with optional leading negative), and ignores any training alpha (units, etc.)
            Match match = Regex.Match( value, "-?[0-9]+" );

            if ( !match.Success || !sbyte.TryParse( match.Value, out deserialisedValue ) )
            {
                deserialisedValue = default;
            }
        }

        public static void Deserialise( string value, ref ushort deserialisedValue )
        {
            // This takes the leading numeric value, and ignores any training alpha (units, etc.)
            Match match = Regex.Match( value, "[0-9]+" );

            if ( !match.Success || !ushort.TryParse( match.Value, out deserialisedValue ) )
            {
                deserialisedValue = default;
            }
        }

        public static void Deserialise( string value, ref uint deserialisedValue )
        {
            // This takes the leading numeric value, and ignores any training alpha (units, etc.)
            Match match = Regex.Match( value, "[0-9]+" );

            if ( !match.Success || !uint.TryParse( match.Value, out deserialisedValue ) )
            {
                deserialisedValue = default;
            }
        }

        public static void Deserialise( string value, ref ulong deserialisedValue )
        {
            // This takes the leading numeric value, and ignores any training alpha (units, etc.)
            Match match = Regex.Match( value, "[0-9]+" );

            if ( !match.Success || !ulong.TryParse( match.Value, out deserialisedValue ) )
            {
                deserialisedValue = default;
            }
        }

        public static void Deserialise( string value, ref int deserialisedValue )
        {
            // This takes the leading numeric value (with optional leading negative), and ignores any training alpha (units, etc.)
            Match match = Regex.Match( value, "-?[0-9]+" );

            if ( !match.Success || !int.TryParse( match.Value, out deserialisedValue ) )
            {
                deserialisedValue = default;
            }
        }

        public static string UserHash( string input )
        {
            if ( string.IsNullOrEmpty( input ) )
            {
                return string.Empty;
            }

            byte[] inputBytes = Encoding.ASCII.GetBytes( input );

            var hashProvider = new DataHelpers.Jenkins96();
            uint hash = hashProvider.ComputeHash( inputBytes );

            return $"{hash:X4}";
        }

        public static string NormaliseUniquely( string input )
        {
            if ( string.IsNullOrEmpty( input ) )
            {
                return string.Empty;
            }

            input = input.ToLowerInvariant();

            const int normalisedStringLength = 12;

            string normalisedInput = ( input.Length <= normalisedStringLength ) ? input.PadRight( normalisedStringLength, '-' )
                                                                                : input.Substring( 0, normalisedStringLength );

            return $"{normalisedInput}{UserHash( input )}";
        }

        public static byte[] GetDataBlock( object data )
        {
            byte[] dataBlock = new byte[0];

            try
            {
                using ( var buffer = new MemoryStream() )
                {
                    XmlSerializer serializer = new XmlSerializer( data.GetType() );

                    serializer.Serialize( buffer, data );

                    dataBlock = buffer.ToArray();
                }
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
            }

            return dataBlock;
        }

        public static string Checksum( this byte[] sourceBuffer, long bytesCount )
        {
            var count = sourceBuffer.Length > bytesCount ? bytesCount : sourceBuffer.Length;
            var buffer = new byte[count];
            Array.Copy( sourceBuffer, buffer, count );

            // Calculate checksum
            using ( var md5 = MD5.Create() )
            {
                return BitConverter.ToString( md5.ComputeHash( buffer ) ).Replace( "-", "" ).ToLowerInvariant();
            }
        }

        // Return true if all elements of the IEnumerable are equal.
        // An empty collection or single element collection will both return true.
        public static bool AllSame<T>(this IEnumerable<T> collection)
        {
            var e = collection.GetEnumerator();
            if ( e.MoveNext() )
            {
                var first = e.Current;

                for( ; e.MoveNext(); )
                {
                    if ( !first.Equals(e.Current) )
                    {
                        return false;
                    }
                }
            }
            return true;
        }

        public static bool AllSame<T>( params T[] list )
        {
            return ( list as IEnumerable<T> ).AllSame();
        }

        public static IEnumerable<(T item, int index)> WithIndex<T>( this IEnumerable<T> self )
        {
            return self.Select( ( item, index ) => (item, index) );
        }

        // Pad's additional elements onto the end of source so that there's always at least minLength elements
        public static IEnumerable<T> PadRight<T>( this IEnumerable<T> source, int minLength )
        {
            int i = 0;
            foreach ( T item in source )
            {
                yield return item;
                ++i;
            }
            for ( ; i < minLength; ++i )
            {
                yield return default;
            }
        }

        public static string Abbrieviate( string text )
        {
            string abbrieviatedText = text;

            if ( text == "Starboard" )
            {
                abbrieviatedText = "Stbd";
            }
            else if ( text == "Reverse" )
            {
                abbrieviatedText = "Rev";
            }
            else if ( text == "Throttle" )
            {
                abbrieviatedText = "Throt";
            }
            else if ( text == "Combined" )
            {
                abbrieviatedText = "Combd";
            }

            return abbrieviatedText;
        }

        public static bool PackageIsApplicable( decimal targetPackageVersion, XmlElement definition )
        {
            var firstPackage = definition.GetAttribute( "FirstPackage" );
            var lastPackage = definition.GetAttribute( "LastPackage" );
            var excludedPackages = definition.GetAttribute( "ExcludedPackages" );

            return PackageIsApplicable( targetPackageVersion, firstPackage, lastPackage, excludedPackages );
        }

        // NOTE: Setters do not currently support excludedPackages - add support as needed
        public static bool PackageIsApplicable( decimal targetPackageVersion, string firstPackage, string lastPackage, string excludedPackageVersions = null )
        {
            // Extract First Package and Last Package
            if ( !decimal.TryParse( firstPackage, out decimal first ) )
            {
                first = decimal.MinValue;
            }
            if ( decimal.TryParse( lastPackage, out decimal last ) )
            {
                if ( !lastPackage.Contains( '.' ) )
                {
                    // An integer package version has been specified - extend the range to include all patches
                    last += 0.99999m;
                }
            }
            else
            {
                last = decimal.MaxValue;
            }


            // Extract Excluded Packages
            bool exclude = false;

            // Extract all excludedPackages
            if ( !string.IsNullOrEmpty( excludedPackageVersions ) )
            {
                // Expecting a csv list of package numbers
                foreach ( var excludedPackageText in excludedPackageVersions.Split( ',' ) )
                {
                    // Process if it correctly parses to a usable number
                    if ( decimal.TryParse( excludedPackageText, out decimal excludedPackageVersion ) )
                    {
                        if ( excludedPackageText.Contains( '.' ) )
                        {
                            // A specific Package Version - check if it is excluded
                            exclude = ( targetPackageVersion == excludedPackageVersion );
                        }
                        else
                        {
                            // A whole package - eg "18" - if the package is anywhere between 18.0 and 19, exclude it
                            exclude = ( ( targetPackageVersion >= excludedPackageVersion ) &&
                                        ( targetPackageVersion < ( excludedPackageVersion + 1m ) ) );
                        }
                    }

                    if ( exclude )
                    {
                        // This target package has been excluded - no need to continue checking
                        break;
                    }
                }
            }


            return ( !exclude &&
                   ( first <= targetPackageVersion ) &&
                   ( targetPackageVersion <= last ) );
        }

        public static uint JenkinsHashKey( byte[] dataBlock )
        {
            var hasher = new Jenkins96();

            uint hash = hasher.ComputeHash( dataBlock );

            return hash;
        }

        public static string AbbreviateMonth( string month )
        {
            if ( month.Contains( "Jan", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Jan";
            }
            if ( month.Contains( "Feb", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Feb";
            }
            if ( month.Contains( "Mar", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Mar";
            }
            if ( month.Contains( "Apr", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Apr";
            }
            if ( month.Contains( "May", StringComparison.OrdinalIgnoreCase ) )
            {
                return "May";
            }
            if ( month.Contains( "Jun", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Jun";
            }
            if ( month.Contains( "Jul", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Jul";
            }
            if ( month.Contains( "Aug", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Aug";
            }
            if ( month.Contains( "Sep", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Sep";
            }
            if ( month.Contains( "Oct", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Oct";
            }
            if ( month.Contains( "Nov", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Nov";
            }
            if ( month.Contains( "Dec", StringComparison.OrdinalIgnoreCase ) )
            {
                return "Dec";
            }
            return month;
        }

    }
}
