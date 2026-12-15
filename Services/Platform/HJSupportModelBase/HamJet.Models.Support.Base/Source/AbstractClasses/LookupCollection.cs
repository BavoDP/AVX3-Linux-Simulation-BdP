using System.Xml.Serialization;
using System.Collections.Concurrent;
using System.Collections.ObjectModel;

namespace HamJet.Models.Support
{
    public abstract class LookupCollection<TKey, TValue>
    {
        private Collection<TValue> _items;
        private Collection<TKey> _keys;
        protected ConcurrentDictionary<TKey, TValue> _lookupItems;

        public LookupCollection()
        {
            _items = new Collection<TValue>();
            _keys = new Collection<TKey>();
            _lookupItems = new ConcurrentDictionary<TKey, TValue>();
        }

        [XmlArray( "Items" )]
        [XmlArrayItem( "Item" )]
        public Collection<TValue> Items
        {
            get { return _items; }
            set { _items = value; }
        }

        [XmlIgnore()]
        public Collection<TKey> Keys
        {
            get { return _keys; }
            set { _keys = value; }
        }

        [XmlIgnore()]
        public int Count
        {
            get
            {
                if ( _lookupItems.Count < _items.Count )
                {
                    this.PopulateLookupItemsAndKeys();
                }

                return _lookupItems.Count;
            }
        }

        public TValue Get( TKey key )
        {
            if ( _lookupItems.Count < _items.Count )
            {
                this.PopulateLookupItemsAndKeys();
            }

            if ( ( key != null ) && 
                 ( _lookupItems.ContainsKey( key ) ) )
            {
                return _lookupItems[key];
            }
            else
            {
                return default( TValue );
            }
        }

        public bool ContainsKey( TKey key )
        {
            if ( _lookupItems.Count < _items.Count )
            {
                this.PopulateLookupItemsAndKeys();
            }

            return _lookupItems.ContainsKey( key );
        }

        public bool TryAdd( TKey key, TValue value )
        {
            if ( _lookupItems.ContainsKey( key ) )
            {
                TValue oldValue = default(TValue);

                if ( !this.TryRemove( key, out oldValue ) )
                {
                    return false;
                }
            }

            if ( _lookupItems.TryAdd( key, value ) )
            {
                _items.Add( value );
                _keys.Add( key );

                return true;
            }
            else
            {
                return false;
            }
        }

        public bool TryGetValue( TKey key, out TValue value )
        {
            if ( _lookupItems.Count < _items.Count )
            {
                this.PopulateLookupItemsAndKeys();
            }

            return _lookupItems.TryGetValue( key, out value );
        }

        public bool TryRemove( TKey key, out TValue value )
        {
            if ( _lookupItems.TryRemove( key, out value ) )
            {
                bool removeOk = true;

                removeOk &= _keys.Remove( key );

                if ( removeOk )
                {
                    removeOk &= _items.Remove( value );
                }

                return removeOk;
            }
            else
            {
                return false;
            }
        }

        protected abstract TKey GetKey( TValue item );

        private void PopulateLookupItemsAndKeys()
        {
            _lookupItems.Clear();
            _keys.Clear();

            foreach ( TValue item in _items )
            {
                TKey key = this.GetKey( item );

                _lookupItems.TryAdd( key, item );
                _keys.Add( key );
            }
        }
    }
}
