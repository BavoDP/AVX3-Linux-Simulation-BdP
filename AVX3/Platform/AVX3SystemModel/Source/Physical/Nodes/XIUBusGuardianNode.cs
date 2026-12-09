using System;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;

using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3.Diagnostics;

namespace HamJet.Models.SystemModels.AVX3
{
    public class XIUBusGuardianNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public XIUBusGuardianNode()
            : base()
        {
            // Diagnostics
            this.Diagnostics = new XIUBusGuardianDiagnostics();

            // Faults
            base.Faults = new XIUBusGuardianFaults( this );

            // Active Parameters
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Sources

        // Readings
        //[XmlElement( "SupplyVoltageLevel" )]
        //public LevelNodeReading<bA2.Protocol.HJ.Voltage> SupplyVoltageLevel { get; set; }

        //[XmlElement( "FileSystemUsage" )]
        //public FileSystemUsage FileSystemUsage { get; set; }

        //[XmlElement( "Faults" )]
        //public XIUBusGuardianNodeFaults Faults { get; set; }

        // Active Parameters

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            // Readings
            //this.SupplyVoltageLevel.Parent = this;
            //this.FileSystemUsage.ParentNode = this;
            //this.Faults.ParentNode = this;

            // Active Parameters
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}

