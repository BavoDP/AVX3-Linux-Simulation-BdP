using System;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Data.Utilities
{
    public static class IListHelpers
    {
        /// <summary>
        /// Linearly interpolate values in a structure implementing IList,
        /// assuming that the list entries are monotonic in the independent (x)
        /// variable
        /// </summary>
        /// <param name="xGetter">Function to get the independent (x) value from T</param>
        /// <param name="yGetter">Function to get the dependent (y) value from T</param>
        /// <param name="x">Desired value for the independent (x) variable</param>
        /// <param name="clamp">For out-of-range x-values, true will clamp to the first/last y and,
        ///                                                false will return NaN</param>
        /// <returns>
        ///    Dependent (y) value correspondig to the independent (x) variable.
        ///    If the IList is empty or x is NaN returns NaN.
        ///    If x is outside the range of x-values in the IList will:
        ///     - 'clamp' to the first/last y when clamp is true, or
        ///     - return NaN when clamp is false
        /// </returns>
        public static double Interpolate<T>( this IList<T> items, Func<T, double> xGetter, Func<T, double> yGetter, double x, bool clamp = true )
        {
            if ( items.Count() == 0 || double.IsNaN( x ) )
            {
                return double.NaN;
            }
            var first = items.First();
            if ( x <= xGetter( first ) )
            {
                return clamp ? yGetter( first ) : double.NaN;
            }
            var last = items.Last();
            if ( x >= xGetter( last ) )
            {
                return clamp ? yGetter( last ) : double.NaN;
            }

            int upperIndex = 0;
            foreach ( var item in items )
            {
                if ( xGetter( item ) > x )
                {
                    break;
                }
                upperIndex++;
            }
            double interpolatedValue = double.NaN;
            if ( upperIndex < items.Count )
            {
                double lowerX = xGetter( items[upperIndex - 1] );
                double upperX = xGetter( items[upperIndex] );
                double lowerY = yGetter( items[upperIndex - 1] );
                double upperY = yGetter( items[upperIndex] );
                double position = ( x - lowerX ) / ( upperX - lowerX );
                interpolatedValue = lowerY + position * ( upperY - lowerY );
            }
            return interpolatedValue;
        }

        /// <summary>
        /// Adds item to Collection only if doAdd evaluates true
        /// </summary>
        /// <typeparam name="T">Type of Collection</typeparam>
        /// <param name="collection">The Collection to which the Item will be Added</param>
        /// <param name="doAdd">If evaluated to true, Item will be Added to the Collection</param>
        /// <param name="item">The Item to be Added</param>
        /// <returns>True if Item was Added to the Collection, false if Item was not Added to the Collection</returns>
        public static bool AddIf<T>( this ICollection<T> collection, bool doAdd, T item )
        {
            if ( doAdd )
            {
                try
                {
                    collection.Add( item );
                    return true;
                }
                catch ( Exception )
                {
                    return false;
                }
            }

            return false;
        }

        public static void ForEach<T>( this IEnumerable<T> enumerable, Action<T> action )
        {
            foreach ( T item in enumerable )
            {
                action( item );
            }
        }
    }
}
