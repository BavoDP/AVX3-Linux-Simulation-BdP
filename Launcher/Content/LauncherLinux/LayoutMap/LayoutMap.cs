using System;
using System.IO;
using System.Linq;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{

    /// <summary>
    /// A LayoutMap maps the system layout to the designed physical system.
    /// The designed physical system is later bound to the discovered
    /// physical system. This allows the discovered physical units to know
    /// what their role in the system is and what the things they need to
    /// interact with are.
    /// </summary>
    [XmlType( "LayoutMap" )]
    public class LayoutMap 
    {
        private bool _backupGearboxInputsAreShared;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
 
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LayoutMap()
        {
            this.VesselProjectIdentifier = Guid.Empty;
            this.Instance = 1;
            this.VesselIdentifier = Guid.Empty;

            this.SystemLayout = new SystemLayout();

            this.DesignedSystem = new DesignedSystem();

            _backupGearboxInputsAreShared = false;

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "VesselProjectIdentifier" )]
        public Guid VesselProjectIdentifier { get; set; }

        [XmlElement( "Instance" )]
        public int Instance { get; set; }

        [XmlElement( "VesselIdentifier" )]
        public Guid VesselIdentifier { get; set; }

        // System Layout
        [XmlElement( "SystemLayout" )]
        public SystemLayout SystemLayout { get; set; }

        // Designed System Installation
        [XmlElement( "DesignedSystem" )]
        public DesignedSystem DesignedSystem { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

   }
}