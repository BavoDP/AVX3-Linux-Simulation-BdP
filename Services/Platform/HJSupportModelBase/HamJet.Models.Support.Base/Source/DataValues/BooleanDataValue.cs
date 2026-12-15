using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class BooleanDataValue : BaseDataValue<bool>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BooleanDataValue()
            : base()
        {
        }

        public BooleanDataValue( bool initialValue )
            : base( initialValue )
        {
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public BooleanDataValue( BooleanDataValue source, bool? isOwnedByPLSRepo = null, bool ? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.AssignDefaultValue( source.Value );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public bool IsTrue => this.Value;

        [XmlIgnore()]
        public bool IsBooleanDefault => ( ( this.IsDefault ) &&
                                          ( this.Value == default( bool ) ) );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AssignSerialisedValue( string serialisedValue )
        {
            if ( bool.TryParse( serialisedValue, out bool parsedValue ) )
            {
                this.AssignValue( parsedValue );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool Matches( bool value1, bool value2 )
        {
            return ( value1 == value2 );
        }
    }
}
