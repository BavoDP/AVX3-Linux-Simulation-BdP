using System;
using System.Text;

using HamJet.Protocols.BaseProtocol;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class PGTextField : PGField
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PGTextField( FieldMetadata fieldData, string text )
            : base( fieldData )
        {
            if ( text.Length > 256 )
            {
                //PENDING: throw exception
            }
            this.EncodedText = Encoding.UTF8.GetBytes( text );
            this.TextLength = (byte)text.Length;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public byte[] EncodedText { get; set; }

        public byte TextLength { get; set; }
    }

    public class PGBlobField : PGField
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PGBlobField( FieldMetadata fieldData, byte[] blob )
            : base( fieldData )
        {
            if ( blob.Length > 256 )
            {
                //PENDING: throw exception
            }
            this.Blob = blob;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public byte[] Blob { get; set; }
    }

    public class PGByteArrayField : PGField
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PGByteArrayField( FieldMetadata fieldData, byte[] byteArray )
            : base( fieldData )
        {
            this.ByteArray = byteArray;
        }

        public byte[] ByteArray { get; set; }
    }

    public class PGFixedLengthBlobField : PGField
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PGFixedLengthBlobField( FieldMetadata fieldData, byte[] dataBuffer, byte bufferLength )
            : base( fieldData )
        {
        }
    }

    public class PGNMEA2000BlobField : PGField
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PGNMEA2000BlobField( FieldMetadata fieldData, byte[] blob, byte blobLength )
            : base( fieldData )
        {

        }
    }
}
