using System;
using System.Text;
using System.Xml.Serialization;

using HamJet.Models.Support;

using HamJet.Protocols.BaseProtocol;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VesselIdentity : PGNBasedDataItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VesselIdentity()
            : base()
        {
            this.InitialiseProperties();
        }

        public VesselIdentity( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.PGN = (UInt32)HamJet.Protocols.AVX3Protocol.PGNumber.PGNVesselIdentity;
            this.VesselGUID = String.Empty;
            this.VesselName = String.Empty;

            this.VesselGUIDData = new BlobDataValue();
            this.VesselNameData = new BlobDataValue();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "VesselGUID" )]
        public string VesselGUID
        {
            get
            {
                if ( this.VesselGUIDData.IsDefault )
                {
                    return null;
                }
                else
                {
                    var vesselGUIDBuilder = new StringBuilder();

                    for ( UInt32 index = 0; index < this.VesselGUIDData.Value.Length; index++ )
                    {
                        vesselGUIDBuilder.Append( Convert.ToChar( this.VesselGUIDData.Value[index] ) );
                    }

                    return vesselGUIDBuilder.ToString();
                }
            }

            set
            {
                if ( ( this.VesselGUIDData != null ) &&
                     ( value != null ) )
                {
                    this.VesselGUIDData.Value = Encoding.UTF8.GetBytes( value );
                }
            }
        }

        [XmlElement( "VesselName" )]
        public string VesselName
        {
            get
            {
                //if ( this.VesselNameData.IsRetrieved )
                //{
                //    var vesselNameBuilder = new StringBuilder();

                //    for ( UInt32 index = 0; index < this.VesselNameData.Value.Length; index++ )
                //    {
                //        vesselNameBuilder.Append( Convert.ToChar( this.VesselNameData.Value[index] ) );
                //    }

                //    return vesselNameBuilder.ToString();
                //}
                //else
                //{
                //    return null;
                //}
                return "";
            }

            set
            {
                if ( ( this.VesselNameData != null ) &&
                     ( value != null ) )
                {
                    this.VesselNameData.Value = Encoding.UTF8.GetBytes( value );
                }
            }
        }

        [XmlIgnore()]
        public BlobDataValue VesselGUIDData { get; set; }

        [XmlIgnore()]
        public BlobDataValue VesselNameData { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when VesselIdentity PDU arrives
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var vesselIdentity = parameterGroup as HamJet.Protocols.AVX3Protocol.VesselIdentity;

            if ( vesselIdentity != null )
            {
                this.VesselGUIDData.AssignRetrievedValue( vesselIdentity.VesselGUID );

                //this.VesselNameData.AssignPGValue( this.ExtractDataFromBlob( vesselIdentity.Name ) );

                return true;
            }
            else
            {
                return false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private byte[] ExtractDataFromBlob( Blob blob )
        {
            byte[] blobBytes = new byte[blob.Count()];

            for ( UInt32 index = 0; index < blob.Count(); index++ )
            {
                blobBytes[index] = blob.Byte( index );
            }

            return blobBytes;
        }
    }
}


