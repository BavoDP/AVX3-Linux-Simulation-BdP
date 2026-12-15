using System;
using System.Collections;
using System.Linq;
using System.Reflection;

namespace HamJet.Models.SystemModels.AVX3.Debugging
{
    // Shared value formatting used by the Parameter state reporters
    public static class ParameterStateFormatter
    {
        private const int _DefaultMaxEnumeratedItems = 32;

        // The maximum number of items rendered when a value is a collection
        public static int MaxEnumeratedItems { get; set; } = _DefaultMaxEnumeratedItems;

        /// <summary>
        /// Invokes the given getter and formats its result for display
        /// </summary>
        /// <param name="getter"></param>
        /// <returns>
        /// The formatted value as produced by <see cref="GetFormattedPropertyValue"/>, or
        /// "&lt;error: ExceptionType: message&gt;" if the getter threw.
        /// </returns>
        public static string SafelyFetchPropertyValue( Func<object> getter )
        {
            try
            {
                return GetFormattedPropertyValue( getter() );
            }
            catch ( Exception ex )
            {
                return $"<error: {ex.GetType().Name}: {ex.Message}>";
            }
        }

        /// <summary>
        /// Renders a value as a single line of readable text for a state dump
        /// <param name="value"></param>
        /// <returns>
        /// "&lt;null&gt;" for null, "&lt;empty&gt;" for an empty collection, a quoted string for
        /// string values, a bracketed list for collections, otherwise the value's ToString().
        /// </returns>
        public static string GetFormattedPropertyValue( object value )
        {
            switch ( value )
            {
                case null:
                    return "<null>";

                case string text:
                    return $"'{text}'";

                case IEnumerable enumerable:
                    var maxItems = MaxEnumeratedItems;
                    var items = enumerable.Cast<object>().Take( maxItems + 1 ).ToList();
                    if ( items.Count == 0 )
                    {
                        return "<empty>";
                    }

                    var truncated = ( items.Count > maxItems );
                    var rendered = string.Join( ", ", items.Take( maxItems ).Select( DescribeItem ) );
                    return truncated ? $"[{rendered}, ...]" : $"[{rendered}]";

                default:
                    return DescribeItem( value );
            }
        }

        // Renders a single item, falling back to its public properties when the type does not
        // provide its own ToString()
        private static string DescribeItem( object item )
        {
            if ( item == null )
            {
                return "<null>";
            }

            var type = item.GetType();
            if ( HasCustomToString( type ) )
            {
                return item.ToString();
            }

            var properties = type.GetProperties( BindingFlags.Public | BindingFlags.Instance )
                                 .Where( property => property.CanRead && ( property.GetIndexParameters().Length == 0 ) )
                                 .ToList();
            if ( properties.Count == 0 )
            {
                return type.Name;
            }

            var members = properties.Select( property =>
            {
                string text;
                try
                {
                    var propertyValue = property.GetValue( item );
                    text = ( propertyValue is string stringValue ) ? $"'{stringValue}'" : ( propertyValue?.ToString() ?? "<null>" );
                }
                catch ( Exception ex )
                {
                    text = $"<error: {ex.GetType().Name}>";
                }

                return $"{property.Name}={text}";
            } );

            return $"{type.Name}{{{string.Join( ", ", members )}}}";
        }

        private static bool HasCustomToString( Type type )
        {
            var method = type.GetMethod( nameof( ToString ), Type.EmptyTypes );
            return ( method != null ) && ( method.DeclaringType != typeof( object ) );
        }
    }
}
