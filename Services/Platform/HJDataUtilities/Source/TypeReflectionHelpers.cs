using System;
using System.Collections.Generic;
using System.Linq;

using HamJet.Data.Utilities;

namespace HamJet.Data.Utilities
{
    // Helper methods for detecting generated type characteristics
    public static class TypeReflectionHelpers
    {
        /// <summary>
        /// Returns true if the type is a generated struct (has PackInto/UnpackFrom methods)
        /// Generated structs are used for composite protocol fields
        /// </summary>
        public static bool IsGeneratedStruct( Type type )
        {
            return type.IsClass &&
                   !type.IsPrimitive &&
                   !type.IsEnum &&
                   !typeof( BaseNumericType ).IsAssignableFrom( type ) &&
                   ( type.GetMethod( "PackInto" ) != null ) &&
                   ( type.GetMethod( "UnpackFrom" ) != null );
        }

        /// <summary>
        /// Gets the minimum value of a BaseNumericType via reflection
        /// </summary>
        public static double GetNumericMinimum( Type numericType )
        {
            if ( !typeof( BaseNumericType ).IsAssignableFrom( numericType ) )
            {
                return 0;
            }

            var instance = Activator.CreateInstance( numericType ) as BaseNumericType;
            return instance?.Minimum ?? 0;
        }

        /// <summary>
        /// Gets the maximum value of a BaseNumericType via reflection
        /// </summary>
        public static double GetNumericMaximum( Type numericType )
        {
            if ( !typeof( BaseNumericType ).IsAssignableFrom( numericType ) )
            {
                return 0;
            }

            var instance = Activator.CreateInstance( numericType ) as BaseNumericType;
            return instance?.Maximum ?? 0;
        }

        /// <summary>
        /// Get an enumerable collection of text representation of the enum type's values, True/False for bool, and otherwise filtered for Invalid/Error
        /// </summary>
        /// <param name="optionType">The type of the enum (or boolean) that defines the possible selectable options</param>
        /// <returns>An enumerable collection of text representation of the enum type's values</returns>
        public static IEnumerable<string> SelectableOptions( Type optionType )
        {
            // Bool type - return "True" and "False"
            if ( optionType == typeof( bool ) )
            {
                return ["True", "False"];
            }

            // Filter out "Invalid" and "Error"
            return ( optionType != null ) ? Enum.GetNames( optionType )
                                              .Where( name => !name.Equals( "Invalid", StringComparison.OrdinalIgnoreCase ) &&
                                                              !name.Equals( "Error", StringComparison.OrdinalIgnoreCase ) )
                                        : [];
        }
    }
}
