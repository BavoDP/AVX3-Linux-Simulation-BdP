using System;
using System.Xml.Serialization;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.HJProtocol;

using HamJet.Models.Support;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PackageVersion : PGNBasedDataItem
    {
        public const string UnknownText = "Unknown";
        public const string UnavailableText = "Unavailable";

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PackageVersion()
            : base()
        {
        }

        public PackageVersion( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
        }

        public PackageVersion( ushort set, uint build, VersionStage stage )
            : this()
        {
            this.Text.Value = FormatVersion( set, build, stage );
        }

        public PackageVersion( ushort set, byte patchLevel, uint build, VersionStage stage )
            : this()
        {
            this.Text.Value = FormatVersion( set, patchLevel, build, stage );
        }

        public PackageVersion( ushort set, byte patchLevel )
            : this()
        {
            this.Text.Value = FormatVersion( set, patchLevel, 0 );
        }

        public PackageVersion( string versionText, bool isDisplayFormat )
            : base()
        {
            if ( isDisplayFormat )
            {
                var versionTextElements = versionText.Split( '.' );
                if ( versionTextElements.Length == 1 )
                {
                    versionText = $"{versionTextElements[0]}.0.0";
                }
                else if ( versionTextElements.Length == 2 )
                {
                    versionText = $"{versionTextElements[0]}.0.{versionTextElements[1]}";
                }
            }

            if ( TryParseVersion( versionText, out ushort set, out byte _, out uint _, out VersionStage _ ) )
            {
                this.Text.Value = versionText;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "IsRetrieved" )]
        public bool IsRetrieved
        {
            get => ( this.Text.IsRetrieved == true );

            set
            {
                this.Text.IsRetrieved = value;
            }
        }

        [XmlElement( "Text" )]
        public TextDataValue Text { get; set; } = new TextDataValue( PackageVersion.UnknownText );

        [XmlIgnore()]
        public ushort Set
        {
            get
            {
                if ( TryParseVersion( this.Text.Value, out ushort set, out byte _, out uint _, out VersionStage _ ) )
                {
                    return set;
                }
                else
                {
                    return default;
                }
            }
        }

        [XmlIgnore()]
        public byte PatchLevel
        {
            get
            {
                if ( TryParseVersion( this.Text.Value, out ushort _, out byte patchLevel, out uint _, out VersionStage _ ) )
                {
                    return patchLevel;
                }
                else
                {
                    return (byte)PatchNumber.Values.NotFitted;
                }
            }
        }

        [XmlIgnore()]
        public uint Build
        {
            get
            {
                if ( TryParseVersion( this.Text.Value, out ushort _, out byte _, out uint build, out VersionStage _ ) )
                {
                    return build;
                }
                else
                {
                    return default;
                }
            }
        }

        [XmlIgnore()]
        public VersionStage Stage
        {
            get
            {
                if ( TryParseVersion( this.Text.Value, out ushort _, out byte _, out uint _, out VersionStage stage ) )
                {
                    return stage;
                }
                else
                {
                    return default;
                }
            }
        }

        // Convert this PackageVersion class into the compatible decimal version
        public decimal AsDecimal()
        {
            return decimal.Parse( $"{this.Set}.{this.PatchLevel}" );
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void ClearRetrievalFlag()
        {
            this.IsRetrieved = false;
        }

        public override string ToString()
        {
            return this.Text.Value;
        }

        public override bool Equals( object obj )
        {
            switch (obj)
            {
                case PackageVersion package:
                    return this.Text.Value == package.Text.Value;

                case decimal package:
                    if ( this.Set == (ulong)package )
                    {
                        var parts = package.ToString().Split( '.' );
                        if ( parts.Length == 1 )
                        {   // We've already tested the 'set', and 'package' doesn't have a patch
                            // level ... so check 'this' doesn't have a patch level either
                            return ( this.PatchLevel > PatchNumberShort.MaximumValue ) || ( this.PatchLevel == 0 );
                        }
                        else
                        {   // Test the patch level - if this.PatchLevel is valid, it must match the fractional part of package,
                            //                                                     otherwise the fractional part of package must be 0
                            return ( this.PatchLevel <= PatchNumberShort.MaximumValue ) ? this.PatchLevel == ulong.Parse( parts[1] )
                                                                                        : 0 == ulong.Parse( parts[1] );
                        }
                    }
                    else
                    {
                        return false;
                    }

                default:
                    return false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when SoftwareVersion PG arrives
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            if ( parameterGroup is HamJet.Protocols.HJProtocol.PackageVersion packageVersion )
            {
                this.Text.AssignRetrievedValue ( FormatVersion( packageVersion.Set,
                                                                (byte)packageVersion.PatchNumber.BaseValue,
                                                                packageVersion.Build,
                                                                (VersionStage )packageVersion.Stage ) );
                return true;
            }
            else if ( parameterGroup is HamJet.Protocols.HJProtocol.PackageVersionExtended packageVersionExtended  )
            {
                this.Text.AssignRetrievedValue( FormatVersion( packageVersionExtended.Set,
                                                                (byte) packageVersionExtended.Patch.BaseValue,
                                                                packageVersionExtended.Build,
                                                                (VersionStage) packageVersionExtended.Stage ) );
                return true;
            }
            else
            {
                return false;
            }
        }

        private static string StageAbbreviation(VersionStage stage)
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

        private static bool TryParseStageAbbreviation( string text, out VersionStage stage )
        {
            // Don't require a leading '-'
            text = text.TrimStart( '-' );
            if ( text.Equals( "" ) )
            {
                stage = VersionStage.Release;
            }
            else if ( text.Equals( "RC" ) )
            {
                stage = VersionStage.ReleaseCandidate;
            }
            else if ( text.Equals( "BETA" ) )
            {
                stage = VersionStage.Beta;
            }
            else if ( text.Equals( "DEV" ) )
            {
                stage = VersionStage.InDevelopment;
            }
            else
            {
                stage = VersionStage.InDevelopment;
                return false;
            }
            return true;
        }

        private static string FormatVersion( ushort set, uint build, VersionStage stage = VersionStage.Release )
        {
            var stageAbbreviation = StageAbbreviation( stage );

            var version = $"{set}.{build}{stageAbbreviation}";
            return version;
        }

        private static string FormatVersion( ushort set, byte patchLevel, uint build, VersionStage stage = VersionStage.Release )
        {
            if ( patchLevel == (byte)PatchNumber.Values.NotFitted )
            {
                return FormatVersion( set, build, stage );
            }

            var stageAbbreviation = StageAbbreviation( stage );

            var version = $"{set}.{build}.{patchLevel}{stageAbbreviation}";
            return version;
        }

        private static bool TryParseVersion( string text, out ushort set, out byte patchLevel, out uint build, out VersionStage stage )
        {
            // PENDING: This is crying out for unit tests but there's no UnitTest project yet...
            // Establish defaults in case it fails:
            set = 0;
            patchLevel = 0;
            build = 0;
            stage = VersionStage.InDevelopment;

            // Short circuit on expected unknowns:
            if ( text.Equals( UnknownText ) ||
                 text.Equals( UnavailableText ) )
            {
                return false;
            }

            var tokens = text.Split( '.' );

            // Assume whole package text - ie "26" -> Make it a 26.0 for parsing
            // Further errors will be caught below
            if ( tokens.Length == 1 )
            {
                tokens = [tokens[0], "0"];
            }

            if ( tokens.Length < 2 ||
                 tokens.Length > 3 )
            {
                return false;
            }
            if ( !ushort.TryParse( tokens[0], out set ) )
            {
                return false;
            }
            if ( !uint.TryParse( tokens[1], out build ) )
            {
                return false;
            }

            // The patchAndStage is very flexible:
            if ( tokens.Length < 3 )
            {
                // "" (for un-patched released Packages)
                patchLevel = (byte)PatchNumber.Values.NotFitted;
                stage = VersionStage.Release;
            }
            else if ( tokens[2].StartsWith( "-" ) )
            {
                // -STAGE (for un-patched, unreleased Packages)
                patchLevel = (byte)PatchNumber.Values.NotFitted;
                if ( !TryParseStageAbbreviation( tokens[2], out stage ) )
                {
                    return false;
                }
            }
            else
            {
                // PATCH (for patched released Packages)
                // PATCH-STAGE (for patched unreleased Packages)
                var patchAndStage = tokens[2].Split( '-' );
                if ( patchAndStage.Length < 1 ||
                     patchAndStage.Length > 2 )
                {
                    return false;
                }

                if ( !byte.TryParse( patchAndStage[0], out patchLevel ) )
                {
                    return false;
                }

                if ( patchAndStage.Length == 1 )
                {
                    stage = VersionStage.Release;
                }
                else if ( patchAndStage.Length == 2 )
                {
                    if ( !TryParseStageAbbreviation( patchAndStage[1], out stage ) )
                    {
                        return false;
                    }
                }
                else
                {
                    // Invalid length, can never get here.
                }
            }

            // If we got here it all worked OK!
            return true;
        }

        public override int GetHashCode()
        {
            return base.GetHashCode();
        }
    }
}

