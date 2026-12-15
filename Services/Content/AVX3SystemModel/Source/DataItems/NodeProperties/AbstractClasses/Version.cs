using System;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class Version : PGNBasedDataItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Version()
            : base()
        {
            this.InitialiseProperties();
        }

        public Version( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
            this.InitialiseProperties();
        }

        public Version( byte major, ushort minor, byte patchLevel, uint build, VersionStage stage )
        {
            this.Text.Value = FormatVersion( major, minor, patchLevel, build, stage );
            this.Major.Value = major;
            this.Minor.Value = minor;
            this.PatchLevel.Value = patchLevel;
            this.Build.Value = build;
            this.Stage.Value = stage;
        }

        private void InitialiseProperties()
        {
            this.Text = new TextDataValue( "Unknown" );
            this.Major = new UnsignedIntegerDataValue();
            this.Minor = new UnsignedIntegerDataValue();
            this.PatchLevel = new UnsignedIntegerDataValue();
            this.Build = new UnsignedIntegerDataValue();
            this.Stage = new EnumDataValue<VersionStage>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "IsRetrieved" )]
        public bool IsRetrieved
        {
            get
            {
                return ( ( this.Major.IsRetrieved.HasValue && ( this.Major.IsRetrieved == true ) ) &&
                         ( this.Minor.IsRetrieved.HasValue && ( this.Minor.IsRetrieved == true ) ) &&
                         ( this.PatchLevel.IsRetrieved.HasValue && ( this.PatchLevel.IsRetrieved == true ) ) &&
                         ( this.Build.IsRetrieved.HasValue && ( this.Build.IsRetrieved == true ) ) &&
                         ( this.Stage.IsRetrieved.HasValue && ( this.Stage.IsRetrieved == true ) ) &&
                         ( this.Text.IsRetrieved.HasValue && ( this.Text.IsRetrieved == true ) ) );
            }

            set
            {
                this.Major.IsRetrieved = value;
                this.Minor.IsRetrieved = value;
                this.PatchLevel.IsRetrieved = value;
                this.Build.IsRetrieved = value;
                this.Stage.IsRetrieved = value;
                this.Text.IsRetrieved = value;
            }
        }

        // WARNING: Assigning to Text.Value does not update Major/Minor/PatchLevel/Build/Stage
        // PENDING: Re-factor this similar to PackageVersion
        [XmlElement( "Text" )]
        public TextDataValue Text { get; set; }

        [XmlIgnore()]
        public UnsignedIntegerDataValue Major { get; set; }

        [XmlIgnore()]
        public UnsignedIntegerDataValue Minor { get; set; }

        [XmlIgnore()]
        public UnsignedIntegerDataValue PatchLevel { get; set; }

        [XmlIgnore()]
        public UnsignedIntegerDataValue Build { get; set; }

        [XmlIgnore()]
        public EnumDataValue<VersionStage> Stage { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void ClearRetrievalFlag()
        {
            this.IsRetrieved = false;
        }

        public override string ToString()
        {
            return Text.Value;
        }

        public override bool Equals(object obj)
        {
            if (obj == null || !(obj is Version))
            {
                return false;
            }
            return this.Text.Value == ((Version)obj).Text.Value;
        }

        public override int GetHashCode()
        {
            return base.GetHashCode();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private/Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected void AssignRetrievedValue(byte major, ushort minor, byte patchNumber, uint build, VersionStage stage)
        {
            this.Major.AssignRetrievedValue( major );
            this.Minor.AssignRetrievedValue( minor );
            this.PatchLevel.AssignRetrievedValue( patchNumber );
            this.Build.AssignRetrievedValue( build );
            this.Stage.AssignRetrievedValue( stage );
            this.Text.AssignRetrievedValue( FormatVersion(major, minor, patchNumber, build, stage) );

            this.IsRetrieved = true;
        }

        protected static string StageAbbreviation(VersionStage stage)
        {
            var stageAbbreviation = "";
            switch (stage)
            {
                case VersionStage.Release:
                    stageAbbreviation = "";
                    break;
                case VersionStage.ReleaseCandidate:
                    stageAbbreviation = "-RC";
                    break;
                case VersionStage.Beta:
                    stageAbbreviation = "-BETA";
                    break;
                case VersionStage.InDevelopment:
                    stageAbbreviation = "-DEV";
                    break;
            }
            return stageAbbreviation;
        }

        protected static string FormatVersion(UInt16 major, UInt16 minor, UInt16 patchLevel, UInt32 build, VersionStage stage = VersionStage.Release)
        {
            var stageAbbreviation = StageAbbreviation(stage);

            var version = String.Format("{0}.{1}.{2}.{3}{4}", major, minor, build, patchLevel, stageAbbreviation);
            return version;
        }
    }
}

