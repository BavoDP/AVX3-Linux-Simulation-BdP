using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public abstract class HALChannel : HALItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public HALChannel()
        {
            this.Identifier = default( UInt32 );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "id" )]
        public string Id
        {
            get
            {
                return this.Identifier.ToString( "X" );
            }
            set
            {
                try
                {
                    this.Identifier = UInt32.Parse( value, System.Globalization.NumberStyles.None );
                }
                catch
                {
                    // Try doing as Hex - Use Convert.ToUInt32() instead of UInt32.Parse( value, System.Globalization.NumberStyles.HexNumber )
                    // 'cos it allows a leading "0x"
                    this.Identifier = Convert.ToUInt32( value, 16 );
                }
            }
        }

        [XmlIgnore]
        public UInt32 Identifier
        {
            get; private set;
        }
    }
}
