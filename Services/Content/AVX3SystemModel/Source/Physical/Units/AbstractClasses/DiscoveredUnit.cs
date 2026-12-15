using System;
using System.Linq;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Models.Support;
using HamJet.Diagnostics.App;
using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface ICentreableThreeAxisUnit
    {
        public bool IsCentred( double threeAxisDeadbandPercent );
    }

    [XmlInclude( typeof( DiscoveredACU ) )]
    [XmlInclude( typeof( DiscoveredBIU ) )]
    [XmlInclude( typeof( DiscoveredBTCU ) )]
    [XmlInclude( typeof( DiscoveredCCU ) )]
    [XmlInclude( typeof( DiscoveredCIU<HJUConsoleNode> ) )]
    [XmlInclude( typeof( DiscoveredCIU<HTUConsoleNode> ) )]
    [XmlInclude( typeof( DiscoveredCIU<HWUConsoleNode> ) )]
    [XmlInclude( typeof( DiscoveredCIU<DLUConsoleNode> ) )]
    [XmlInclude( typeof( DiscoveredDPIU ) )]
    [XmlInclude( typeof( DiscoveredESIU ) )]
    [XmlInclude( typeof( DiscoveredFFCU ) )]
    [XmlInclude( typeof( DiscoveredHRIU ) )]
    [XmlInclude( typeof( DiscoveredHRJU ) )]
    [XmlInclude( typeof( DiscoveredJCU ) )]
    [XmlInclude( typeof( DiscoveredLCU ) )]
    [XmlInclude( typeof( DiscoveredMBU ) )]
    [XmlInclude( typeof( DiscoveredMJU ) )]
    [XmlInclude( typeof( DiscoveredNTU ) )]
    [XmlInclude( typeof( DiscoveredPCU ) )]
    [XmlInclude( typeof( DiscoveredPCXU ) )]
    [XmlInclude( typeof( DiscoveredSDU ) )]
    [XmlInclude( typeof( DiscoveredSJU ) )]
    [XmlInclude( typeof( DiscoveredSMJU ) )]
    [XmlInclude( typeof( DiscoveredVCU ) )]
    [XmlInclude( typeof( DiscoveredVDRIU ) )]
    [XmlInclude( typeof( DiscoveredXCIU ) )]
    [XmlInclude( typeof( DiscoveredXIU ) )]
    public abstract class DiscoveredUnit : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredUnit()
        {
            this.UnitType = AVX3Types.UnitType.Invalid;
            this.UnitGUID = 0;
            this.DiscoveredNodes = new Collection<DiscoveredNode>();
        }

        public DiscoveredUnit( AVX3Types.UnitType unitType, HJTypes.GUID28 unitGUID )
        {
            this.UnitType = unitType;
            this.UnitGUID = (uint) unitGUID.BaseValue;
            this.DiscoveredNodes = new Collection<DiscoveredNode>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "UnitType" )]
        public AVX3Types.UnitType UnitType { get; set; }

        [XmlElement( "UnitGUID" )]
        // This has to be of type UInt32 for serialisation
        public UInt32 UnitGUID { get; set; }

        [XmlElement( "Location" )]
        public byte Location { get; set; }

        [XmlElement( "BoundLocation" )]
        public byte BoundLocation { get; set; }

        [XmlElement()]
        public string DesignReference { get; set; }

        [XmlIgnore()]
        public bool HasDesignReference => !string.IsNullOrEmpty( this.DesignReference );

        [XmlIgnore()]
        public Collection<DiscoveredNode> DiscoveredNodes { get; set; }

        [XmlIgnore()]
        public DiscoveredBus Bus { get; set; }

        [XmlIgnore()]
        public DiscoveredBus BoundBus { get; set; }

        [XmlIgnore()]
        public PackageVersionStatus PackageVersionStatus => this.DeterminePackageVersionStatus();

        [XmlIgnore()]
        public Collection<PackageVersion> PackageVersions
        {
            get
            {
                var versions = new Collection<PackageVersion>();

                foreach( var node in this.DiscoveredNodes )
                {
                    if ( (!node.IsVisible) && (!node.PackageVersion.IsRetrieved) )
                    {
                        // The node isn't visible, and we didn't already retrieve a value
                        // Set PackageVersion to Unavailable
                        var version = new PackageVersion();
                        version.Text.Value = PackageVersion.UnavailableText;
                        if ( ! versions.Contains(version) )
                        {
                            versions.Add(version);
                        }
                    }
                    else
                    {
                        if ( ! versions.Contains(node.PackageVersion) )
                        {
                            versions.Add( node.PackageVersion );
                        }
                    }

                }

                return versions;
            }
        }

        [XmlIgnore()]
        public abstract int FaultCount { get; }

        [XmlIgnore()]
        public bool IsVisibleOnNetwork => this.DiscoveredNodes.Any( node => node.IsVisible );


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void UpdateBus( DiscoveredBus newBus )
        {
            if ( newBus.Identifier != this.Bus.Identifier )
            {
                this.Bus = newBus;
            }

            this.DiscoveredNodes = new Collection<DiscoveredNode>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected T CreateSingleNetworkNode<T>( AVX3Types.AppType appType,
                                                HJTypes.NodeNumber nodeNumber )
            where T : SingleNetworkNode, new()
        {
            Record.Detail( "Creating single network node", "ModelConstruction" );

            var node = new T
            {
                Unit = this,
                NodeNumber = nodeNumber
            };

            node.LinkToDataItems();

            this.DiscoveredNodes.Add( node );

            return node;
        }

        protected virtual T CreateDualNetworkNode<T>( AVX3Types.AppType appType,
                                                      HJTypes.NodeNumber nodeNumber )
            where T : DualNetworkNode, new()
        {
            Record.Detail( "Creating dual network node", "ModelConstruction" );

            var node = new T
            {
                Unit = this,
                NodeNumber = nodeNumber
            };

            node.LinkToDataItems();

            this.DiscoveredNodes.Add( node );

            return node;
        }

        /// Helper Function to determine the overall Package Version Status of
        /// a Unit depending on the Text of the Package Versions of the
        /// individual Nodes.
        ///
        private PackageVersionStatus DeterminePackageVersionStatus()
        {
            // We only want to report Unavailable if ALL nodes have unavailable package version
            PackageVersionStatus result;

            string version0 = this.DiscoveredNodes[0].PackageVersion.ToString();

            if (this.PackageVersions.Any(v => ( (v.Stage == HJTypes.VersionStage.Beta) ||
                (v.Stage == HJTypes.VersionStage.ReleaseCandidate) ) ) )
            {
                // At least one node has experimental version
                result = PackageVersionStatus.Experimental;
            }
            else if ( this.PackageVersions.Any(v => ( v.Stage == HJTypes.VersionStage.InDevelopment )) )
            {
                // At least one node has developmental version
                result = PackageVersionStatus.Developmental;
            }
            else if ( this.PackageVersions.Count( v => ((v.Text.Value != PackageVersion.UnknownText) && (v.Text.Value != PackageVersion.UnavailableText) ) ) > 1)
            {
                // Mismatched versions (excluding "Unknown" and "Unavailable")
                result = PackageVersionStatus.Mismatched;
            }
            else if ( this.PackageVersions.Any(v => ( v.Text.Value == PackageVersion.UnknownText )) )
            {
                // Some nodes have unknown software version - must be updating still
                result = PackageVersionStatus.Updating;
            }
            else if ( this.PackageVersions.Any(v => ( v.Text.Value == PackageVersion.UnavailableText )) )
            {
                // Some unavailable versions
                result = PackageVersionStatus.Unavailable;
            }
            else
            {
                // Must all be Release
                result = PackageVersionStatus.Release;
            }

            return result;
        }
    }
}
