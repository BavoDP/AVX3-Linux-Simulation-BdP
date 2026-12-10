using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class IntegerDataValue : BaseDataValue<Int64>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public IntegerDataValue()
            : base()
        {
        }

        public IntegerDataValue( Int64 initialValue )
            : base( initialValue )
        {
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public IntegerDataValue( IntegerDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.AssignDefaultValue( source.Value );
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AssignSerialisedValue( string serialisedValue )
        {
            if ( long.TryParse( serialisedValue, out long parsedValue ) )
            {
                this.AssignValue( parsedValue );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool Matches( Int64 value1, Int64 value2 )
        {
            return ( value1 == value2 );
        }
    }
}
