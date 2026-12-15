using System;
using System.Xml.Serialization;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.RTE.Utilities;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class Label : PGNBasedDataItem
    {
        // Maximum label length constant.
        // This is also defined as a macro in HJIdentity/IdentityTypes.h as LABEL_LENGTH
        public const uint LabelLength = 26;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Label()
            : base()
        {
            this.InitialiseProperties();
        }

        public Label(DiscoveredNode parent, uint PGN, HamJet.Types.HJTypes.LabelType type)
            : base(parent, PGN)
        {
            this.InitialiseProperties();
            this.Type = type;
        }

        public Label(string text)
        {
            this.Text.Value = text;
        }

        private void InitialiseProperties()
        {
            this.Type = HamJet.Types.HJTypes.LabelType.Invalid;
            this.Text = new TextDataValue("Unknown");
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("IsRetrieved")]
        public bool IsRetrieved
        {
            get
            {
                return ( this.Text.IsRetrieved.HasValue && 
                         this.Text.IsRetrieved == true );
            }
        }

        [XmlIgnore()]
        public HamJet.Types.HJTypes.LabelType Type { get; set; }

        [XmlElement("Text")]
        public TextDataValue Text { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when Label PG arrives
        //
        public override bool AssignFromPG(IParameterGroup parameterGroup)
        {
            var label = parameterGroup as HamJet.Protocols.HJProtocol.Label;

            if (label != null)
            {
                uint count = label.Text.Count();
                System.Diagnostics.Trace.Assert(count >= 0);

                // Convert byte array to a string and strip the trailing null characters if any
                string text = System.Text.Encoding.Default.GetString( label.Text.Data() );
                text = text.TrimEnd('\0');

                this.Text.AssignRetrievedValue(text);

                return true;
            }
            else
            {
                return false;
            }
        }
        public void ClearRetrievalFlag()
        {
            this.Text.IsRetrieved = false;
        }

        public override string ToString()
        {
            return Text.Value;
        }

        public override int GetHashCode()
        {
            return base.GetHashCode();
        }
    }
}
