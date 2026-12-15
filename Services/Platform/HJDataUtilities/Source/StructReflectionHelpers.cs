using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;

namespace HamJet.Data.Utilities
{
    /// <summary>
    /// Reflection helpers for generated struct types that don't depend on any specific generated types library.
    /// Derive from this to add handling for library specific types
    /// </summary>
    public class StructReflectionHelpers
    {
        /// <summary>
        /// Gets the public fields of a generated struct type
        /// </summary>
        /// <returns>Enumerable of (Name, Type) tuples, or null if not a struct</returns>
        public static IEnumerable<(string Name, Type Type)> GetStructFields( Type type )
        {
            if ( ( type == null ) || !TypeReflectionHelpers.IsGeneratedStruct( type ) )
            {
                return null;
            }

            return type.GetFields( BindingFlags.Public | BindingFlags.Instance )
                       .Select( f => (f.Name, f.FieldType) );
        }

        /// <summary>
        /// Gets the type of a specific field within a struct
        /// </summary>
        /// <returns>Null if not found</returns>
        public static Type GetFieldType( Type structType, string fieldName )
        {
            if ( ( structType == null ) || string.IsNullOrEmpty( fieldName ) )
            {
                return null;
            }

            var field = structType.GetField( fieldName, BindingFlags.Public | BindingFlags.Instance );
            return field?.FieldType;
        }

        /// <summary>
        /// Gets the default value string for a type
        /// For use when creating default repository settings
        /// </summary>
        public static string GetDefaultValueString( Type type )
        {
            if ( type == null )
            {
                return string.Empty;
            }

            try
            {
                // Easy bool default
                if ( type == typeof( bool ) )
                {
                    return "False";
                }

                if ( type.IsEnum )
                {
                    var values = Enum.GetValues( type );
                    return ( values.Length > 0 ) ? values.GetValue( 0 )?.ToString() ?? string.Empty : string.Empty;
                }

                // For BaseNumericType, create instance and get default serialised value
                if ( typeof( BaseNumericType ).IsAssignableFrom( type ) )
                {
                    var instance = Activator.CreateInstance( type ) as BaseNumericType;
                    return instance?.SerialisedValue ?? string.Empty;
                }

                // For primitives, return string representation of default value
                if ( type.IsPrimitive )
                {
                    var defaultValue = Activator.CreateInstance( type );
                    return defaultValue?.ToString() ?? string.Empty;
                }

                // For other value types (structs), create a default instance
                if ( type.IsValueType )
                {
                    return Activator.CreateInstance( type )?.ToString() ?? string.Empty;
                }

                // For reference types with a parameterless constructor, create an instance
                if ( type.GetConstructor( Type.EmptyTypes ) != null )
                {
                    return Activator.CreateInstance( type )?.ToString() ?? string.Empty;
                }

                return string.Empty;
            }
            catch
            {
                return string.Empty;
            }
        }

        /// <summary>
        /// Gets the element type for an array field
        /// </summary>
        /// <returns>The element type, if the type is an array, otherwise returns the type itself</returns>
        public static Type GetElementType( Type type )
        {
            return type.IsArray ? ( type.GetElementType() ?? type ) : type;
        }
    }
}
