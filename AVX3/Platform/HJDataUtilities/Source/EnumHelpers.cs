using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Reflection;

namespace HamJet.Data.Utilities
{
    public static class EnumHelpers
    {
        private static readonly Dictionary<Type, Dictionary<string, long>> _enumTypesDictionary = new Dictionary<Type, Dictionary<string, long>>();

        public static Dictionary<string, long> GetEnumDictionary( Type enumType )
        {
            lock ( _enumTypesDictionary )
            {
                // Check the cache
                if ( _enumTypesDictionary.TryGetValue( enumType, out Dictionary<string, long> enumDictionary ) )
                {
                    return enumDictionary;
                }

                // Not in our cache, generate it
                enumDictionary = Enum.GetNames( enumType ).ToDictionary( x => x, x => Convert.ToInt64( Enum.Parse( enumType, x ) ), StringComparer.OrdinalIgnoreCase );

                // and cache it
                _enumTypesDictionary.Add( enumType, enumDictionary );
                return enumDictionary;
            }
        }

        public static string GetEnumValueName( Type enumType, long value )
        {
            return Enum.GetName( enumType, value );
        }

        public static bool IsEnumValueName( string valueName, Type enumType )
        {
            bool isEnumValueName = false;

            try
            {
                isEnumValueName = GetEnumDictionary( enumType ).ContainsKey( valueName );
            }
            catch ( Exception )
            {
                isEnumValueName = false;
            }

            return isEnumValueName;
        }

        public static long EnumLong( string valueName, Type enumType )
        {
            if ( GetEnumDictionary( enumType ).TryGetValue( valueName, out long value ) )
            {
                return value;
            }
            // You should call IsEnumValueName() to check valueName exists, if you don't what to hit this exception ...
            throw new InvalidEnumArgumentException( $"{valueName} does not exist in enum {enumType.Name}" );
        }

        public static Enum EnumValue( string valueName, Type enumType )
        {
            return Enum.ToObject(enumType, EnumLong( valueName, enumType )) as Enum;
        }

        public static TEnum DeserialiseValueName<TEnum>( string valueName )
            where TEnum : struct
        {
            DeserialiseValueName( valueName, out TEnum result );
            return result;
        }

        public static bool DeserialiseValueName<TEnum>( string valueName, out TEnum result )
            where TEnum : struct
        {
            bool isOk = false;
            result = default;

            bool isEnum = EnumHelpers.IsEnumValueName( valueName, typeof( TEnum ) );

            if ( isEnum )
            {
                isOk = Enum.TryParse( valueName, true, out result );
            }

            return isOk;
        }

        public static IEnumerable<TEnum> DeserialiseValueNames<TEnum>( string commaSeperatedValueNames )
            where TEnum : struct
        {
            string[] names = commaSeperatedValueNames.Split( ',' );
            return names.Select( n => ( valid: DeserialiseValueName( n, out TEnum result ), result ) )
                        .Where( i => i.valid )
                        .Select( i => i.result );
        }

        // For a given value of enumType, returns the [Description()] attribute text, or the ToString() if no description exists
        public static string GetEnumDescriptionText( Type enumType, Enum value )
        {
            FieldInfo info = enumType.GetField( value.ToString() );
            var attributes = (DescriptionAttribute[]) info.GetCustomAttributes( typeof( DescriptionAttribute ), false );
            var descriptionAttribute = attributes.FirstOrDefault()?.Description;
            return descriptionAttribute ?? value.ToString();
        }

        public static string GetEnumDescriptionText<TEnum>( TEnum value ) where TEnum : struct
        {
            return GetEnumDescriptionText( typeof( TEnum ), (Enum)(object)( (TEnum)value ) );
        }
    }
}
