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
    public abstract class CIUConsoleNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CIUConsoleNode()
            : base()
        {
            this.IsMountedInverted = false;

            // Diagnostics
            this.Diagnostics = new CIUConsoleDiagnostics();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        // True if the unit is mounted the opposite way around to the way
        // a unit normally would be mounted at that Operating Position. This is
        // usually used to invert the position input from helms and wheels, for
        // example when mounted on the end of a chair arm. NOTE this inversion is in addition
        // to any inversion that would be applied due to the station being aft facing
        [XmlElement("IsMountedInverted")]
        public bool IsMountedInverted { get; set; }

        // PENDING - This name is pretty weak. The property indicates whether
        // the node's actual node record has "PositionInputsAreInverted" true or false.
        public bool PositionInputsAreInvertedStoredValue
        {
            get
            {
                bool positionInputsAreInvertedStoredValue = false;

                bool found = false;

                if ( this.NodeRecord.NodeRecordItem != null )
                {
                    foreach ( var section in this.NodeRecord.NodeRecordItem.Sections )
                    {
                        if ( section.Name.ToLowerInvariant() == "configuration" )
                        {
                            foreach ( var data in section.Datas )
                            {
                                if ( data.Name.ToLowerInvariant() == "orientation" )
                                {
                                    foreach ( var @field in data.Fields )
                                    {
                                        if ( @field.Name.ToLowerInvariant().Replace( " ", "" ) == "isinverted" )
                                        {
                                            if ( bool.TryParse( @field.Value, out bool booleanValue ) )
                                            {
                                                positionInputsAreInvertedStoredValue = booleanValue;
                                            }

                                            found = true;
                                        }
                                    }
                                }
                                // The name of the parameter changed in Node Records 9
                                else if ( data.Name.ToLowerInvariant() == "local" )
                                {
                                    foreach ( var @field in data.Fields )
                                    {
                                        if ( @field.Name.ToLowerInvariant().Replace( " ", "" ) == "positioninputsareinverted" )
                                        {
                                            if ( bool.TryParse( @field.Value, out bool booleanValue ) )
                                            {
                                                positionInputsAreInvertedStoredValue = booleanValue;
                                            }

                                            found = true;
                                        }
                                    }
                                }

                                if ( found )
                                {
                                    break;
                                }
                            }
                        }
                    }
                }

                return positionInputsAreInvertedStoredValue;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
