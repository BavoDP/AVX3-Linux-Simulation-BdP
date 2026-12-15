using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class UnsignedIntegerDataValue : BaseDataValue<UInt64>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public UnsignedIntegerDataValue()
            : base()
        {
        }

        public UnsignedIntegerDataValue( UInt64 initialValue )
            : base( initialValue )
        {
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public UnsignedIntegerDataValue( UnsignedIntegerDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.AssignDefaultValue( source.Value );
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
    }
}
