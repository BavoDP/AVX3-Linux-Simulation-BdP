using HamJet.Protocols.BaseProtocol;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class xJUConsoleNode : SingleNetworkNode
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public xJUConsoleNode( NodeDiagnostics nodeDiagnostics )
            : base()
        {

            // Diagnostics
            base.Diagnostics = nodeDiagnostics;
        }

        ///////////////////////////////////////////////////////////////////////
        // ExposedData
        ///////////////////////////////////////////////////////////////////////

        public bool SurgeInputIsInvertedStoredValue => this.InputIsInvertedStoredValue( "surgeinputisinverted" );

        public bool SwayInputIsInvertedStoredValue => this.InputIsInvertedStoredValue( "swayinputisinverted" );

        public bool YawInputIsInvertedStoredValue => this.InputIsInvertedStoredValue( "yawinputisinverted" );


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

        private bool InputIsInvertedStoredValue( string axis )
        {
            bool storedInputInversionValue = false;

            bool found = false;

            if ( this.NodeRecord.NodeRecordItem != null )
            {
                foreach ( var section in this.NodeRecord.NodeRecordItem.Sections )
                {
                    if ( section.Name.ToLowerInvariant() == "configuration" )
                    {
                        foreach ( var data in section.Datas )
                        {
                            if ( data.Name.ToLowerInvariant() == "local" )
                            {
                                foreach ( var field in data.Fields )
                                {
                                    if ( field.Name.ToLowerInvariant().Replace( " ", "" ) == axis )
                                    {
                                        if ( bool.TryParse( field.Value, out bool booleanValue ) )
                                        {
                                            storedInputInversionValue = booleanValue;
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

            return storedInputInversionValue;
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
