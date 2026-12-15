using System;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Data.Utilities
{
    public class ReflectionHelpers
    {
        static public  bool IsEnumerableOf( Type type, Type ofType )
        {
            bool isEnumerable = type.GetInterfaces().Any( i =>
                                       i.IsGenericType &&
                                       i.GetGenericTypeDefinition() == typeof( IEnumerable<> ) );
            var arguments = type.GetGenericArguments();
            return isEnumerable && arguments.Length == 1 && ofType.IsAssignableFrom( arguments.First() );
        }
    }
}
