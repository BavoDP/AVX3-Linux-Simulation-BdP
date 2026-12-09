using System;
using System.Collections.Generic;

namespace HamJet.Data.Utilities
{
    /// A 1:1 Dictionary of Types to objects of the same Type.
    /// No constraint is placed on the types of objects that it may contain.
    ///
    public class ObjectDictionary
    {
        private Dictionary<Type, object> _data = new Dictionary<Type, object>();

        /// Modify an entry.
        /// If the value is null, the type will be removed from the underlying Dictionary.
        /// If the value is non-null and the type is not already present, it will be added.
        /// If the value is non-null and the type is already present, the new value will replace the old one.
        ///
        public void Set<T>( T value )
        {
            if ( value == null )
            {
                _data.Remove( typeof( T ) );
            }
            else
            {
                _data[typeof( T )] = value;
            }
        }

        /// Get an object of type T.
        /// If the type is present in the dictionary, the object corresponding to that type will be returned.
        /// If the type is not present in the dictionary, the default instance will be returned.
        /// This will be a default value for value types, but will be null for reference types.
        ///
        public T GetOrDefault<T>()
        {
            if ( _data.TryGetValue( typeof( T ), out var result ) )
            {
                return (T)result;
            }
            return default;
        }

        /// Get an object of type T.
        /// If the type is present in the dictionary, the object corresponding to that type will be returned.
        /// If the type is not present in the dictionary, a new (default constructed) instance will be returned.
        /// This will therefore never be null, even for reference types.
        ///
        public T GetOrNew<T>() where T : new()
        {
            if ( _data.TryGetValue( typeof( T ), out var result ) )
            {
                return (T)result;
            }
            return new T();
        }
    }
}
