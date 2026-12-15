using System;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class BlobDataValue : BaseDataValue<byte[]>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BlobDataValue()
            : base()
        {
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public BlobDataValue( BlobDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.AssignDefaultValue( source.Value );
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool Matches( byte[] value1, byte[] value2 )
        {
            return ( value1.SequenceEqual( value2 ) );
        }
    }
}
