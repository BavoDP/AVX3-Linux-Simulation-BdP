using System;
using System.Collections.Generic;
using System.Reflection;
using System.Text;
using System.Linq;

using HamJet.Data.Utilities;
using HamJet.Protocols.BaseProtocol;
using System.Runtime.CompilerServices;

namespace HamJet.SystemAccess.AVX3
{

    public static class PGHelpers
    {
        ////////////////////////////////////////////////////////////////////////
        // Public Methods
        ////////////////////////////////////////////////////////////////////////
        public static string FieldString( this IParameterGroup pg, FieldMetadata field )
        {
            object fieldValue = pg.FieldValue( field.Name );
            if ( fieldValue == null )
            {
                throw new ArgumentException( $"Field {field.Name} not found or is null on PG {pg.PGN()}( {pg.GetType().Name} )" );
            }
            // Currently ALL Arrays of unsigned bytes with 8-bit width are interpreted as Strings.
            if ( ( fieldValue is byte[] byteArrayValue ) && ( field.Width == 8 ) )
            {
                // The data from AVX contains random data beyond the null terminator, so we can't just .TrimEnd()
                int firstTerminatorIndex = Array.FindIndex( byteArrayValue, 0, ch => ( ch == 0 ) );
                if ( firstTerminatorIndex == 0 )
                {
                    return string.Empty;
                }
                else if ( firstTerminatorIndex > 0 )
                {
                    return Encoding.ASCII.GetString( byteArrayValue, 0, firstTerminatorIndex );
                }
                else
                {
                    return Encoding.ASCII.GetString( byteArrayValue );
                }
            }
            else if ( fieldValue is System.Array arrayValue )
            {
                // This will include byte[] where the field Width is != 8...
                const int _StringBuilderInitialCapacity = 256;
                StringBuilder csvBuilder = new StringBuilder( _StringBuilderInitialCapacity );
                bool first = true;
                foreach ( var element in arrayValue )
                {
                    if ( !first )
                    {
                        csvBuilder.Append( ',' );
                    }
                    csvBuilder.Append( FieldString( element ) );
                    first = false;
                }
                return csvBuilder.ToString();
            }
            else
            {
                return FieldString( fieldValue );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Methods
        ////////////////////////////////////////////////////////////////////////
        private static string FieldString( object fieldValue )
        {
            var fieldString = "";
            if ( fieldValue is BaseNumericType numericElement )
            {
                fieldString = numericElement.ToString( false );
            }
            else
            {
                Assembly assembly = fieldValue.GetType().Assembly;
                // If the element has a "SerialisedValue" extension method, use that
                // This supports code-gen structs where the ToString method is not suitable for serialisation
                var serialisedValueMethod = FindExtensionMethod( assembly, fieldValue.GetType(), "SerialisedValue" );
                if ( serialisedValueMethod != null )
                {
                    fieldString = (string)serialisedValueMethod.Invoke( fieldValue, new object[] { fieldValue } );
                }
                else
                {
                    fieldString = fieldValue.ToString();
                }
            }
            return fieldString;
        }

        private static MethodInfo FindExtensionMethod( Assembly assembly, Type extendedType, string name )
        {
            var query = from type in assembly.GetTypes()
                where type.IsSealed && !type.IsGenericType && !type.IsNested
                from method in type.GetMethods(BindingFlags.Static | BindingFlags.Public | BindingFlags.NonPublic)
                where method.IsDefined(typeof(ExtensionAttribute), false)
                where method.GetParameters()[0].ParameterType == extendedType
                where method.Name == name
                select method;
            return query.FirstOrDefault();
        }
    }
}
