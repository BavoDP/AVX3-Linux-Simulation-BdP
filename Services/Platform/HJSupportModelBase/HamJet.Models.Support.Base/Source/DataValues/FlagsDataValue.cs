using System;
using System.Linq;
using System.Threading;
using System.ComponentModel;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;
using System.Collections.Generic;

namespace HamJet.Models.Support
{
    public class ValueChangedEventArgs : EventArgs
    {
        public ValueChangedEventArgs( uint itemCount )
        {
            this.ItemCount = itemCount;
        }

        public uint ItemCount { get; private set; }
    }

    public class DataValueList : BaseDataValue<Collection<string>>
    {
        private readonly object _lock;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DataValueList()
            : base()
        {
            _value = new Collection<string>();
            _lock = new object();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Items" )]
        public IEnumerable<string> Items
        {
            get
            {
                lock( _lock )
                {
                    return _value.ToArray();
                }
            }
        }

        [XmlIgnore()]
        // Overridden so we can ensure locking
        public override Collection<string> Value
        {
            get
            {
                lock( _lock )
                {
                    return new Collection<string>( _value.ToList() );
                }
            }

            set => base.Value = value;
        }

        public uint Count => (uint)_value.Count;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AddItem( string item )
        {
            lock ( _lock )
            {
                _value.Add( item );
            }
        }

        public void ClearItems()
        {
            lock ( _lock )
            {
                _value.Clear();
            }
        }

        public bool Contains( string item )
        {
            lock( _lock )
            {
                return _value.Contains( item );
            }
        }

        public void SignalChange()
        {
            base.SignalPropertyChanged( nameof( this.Items ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool Matches( Collection<string> value1, Collection<string> value2 )
        {
            lock ( _lock )
            {
                return value1.SequenceEqual( value2 );
            }
        }
    }

    public class FlagsDataValue : BaseDataValue<UInt64>
    {
        private readonly string _expectedValue;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<ValueChangedEventArgs> ValueChangedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FlagsDataValue()
            : base()
        {
            this.FlagList = new DataValueList();

            this.FlagList.PropertyChanged += this.OnValuePropertyChanged;
        }

        public FlagsDataValue( string expectedValue )
            : base()
        {
            _expectedValue = expectedValue;

            this.FlagList = new DataValueList();

            this.FlagList.PropertyChanged += this.OnValuePropertyChanged;
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public FlagsDataValue( FlagsDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.AssignDefaultValue( source.Value );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Values" )]
        public DataValueList FlagList { get; set; }

        [XmlIgnore()]
        public bool IsOk
        {
            get
            {
                if ( _expectedValue != null )
                {
                    if ( ( base.IsRetrieved.HasValue ) &&
                         ( base.IsRetrieved == true ) )
                    {
                        return ( this.FlagList.Contains( _expectedValue ) );
                    }
                    else
                    {
                        return true;
                    }
                }
                else
                {
                    if ( ( base.IsRetrieved.HasValue ) &&
                         ( base.IsRetrieved == true ) )
                    {
                        return ( this.Value == 0 );
                    }
                    else
                    {
                        return true;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AssignSerialisedValue( string serialisedValue )
        {
            if ( ulong.TryParse( serialisedValue, out ulong parsedValue ) )
            {
                this.AssignValue( parsedValue );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool Matches( UInt64 value1, UInt64 value2 )
        {
            return ( value1 == value2 );
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnValuePropertyChanged( object sender, PropertyChangedEventArgs propertyChangedArgs )
        {
            if ( propertyChangedArgs.PropertyName == nameof(this.FlagList.Items) )
            {
                this.ValueChangedHandler?.Invoke( this, new ValueChangedEventArgs( this.FlagList.Count ) );
            }
        }
    }

    public class FlagsDataValue<T> : FlagsDataValue
    {
        private const UInt32 _MaximumFaultFlagCount = 64;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FlagsDataValue()
            : base()
        {
        }

        public FlagsDataValue( string expectedValue )
            : base( expectedValue )
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public override UInt64 Value
        {
            get => base.Value;

            set
            {
                bool changed = value != base.Value;

                base.Value = value;

                if ( base.Value != 0 )
                {
                    this.FlagList.ClearItems();

                    for ( int flagNumber = 0; flagNumber < _MaximumFaultFlagCount; flagNumber++ )
                    {
                        if ( ( base.Value & (UInt64) ( 0x1 << flagNumber ) ) != 0 )
                        {
                            string enumValueName = EnumHelpers.GetEnumValueName( typeof( T ), flagNumber );

                            if ( enumValueName != null )
                            {
                                this.FlagList.AddItem( enumValueName );
                            }
                        }
                    }

                }
                else
                {
                    this.FlagList.ClearItems();
                }
                if (changed)
                {
                    this.FlagList.SignalChange();
                    this.SignalPropertyChanged();
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public bool IsSet( T flag )
        {
            return ( this.Value & ( 1UL << Convert.ToInt32( flag ) ) ) != 0;

        }

        public void Set( T flag )
        {
            this.Value |= ( 1UL << Convert.ToInt32( flag ) );

        }

        public void Clear( T flag)
        {
            this.Value &=  ~( 1UL << Convert.ToInt32( flag ) );
        }
        public override void AssignRetrievedValue( UInt64 retrievedValue )
        {
            this.Value = retrievedValue;
            base.IsRetrieved = true;
        }
    }
}