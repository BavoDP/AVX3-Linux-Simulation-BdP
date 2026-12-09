using System;

using HamJet.Diagnostics.App;
using HamJet.Protocols.BaseProtocol;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class PGValueField : PGField
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PGValueField( FieldMetadata fieldData, long fieldValue, string valueText = "" )
            : base( fieldData )
        {
            this.Value = fieldValue;
            this.ValueText = ( valueText != "" ) ? valueText : this.Value.ToString();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public long Value { get; private set; }

        public string ValueText { get; private set; }

        public byte Width => this.FieldData.Width;
    }
}

