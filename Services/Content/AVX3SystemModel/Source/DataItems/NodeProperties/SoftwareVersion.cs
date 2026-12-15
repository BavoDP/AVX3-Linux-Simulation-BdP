using System;
using System.Xml.Serialization;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SoftwareVersion : Version
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public SoftwareVersion()
            : base()
        {
        }

        public SoftwareVersion( DiscoveredNode parent, uint PGN )
            : base( parent, PGN )
        {
        }

        public SoftwareVersion( byte major, byte minor, byte patchLevel, ushort build, VersionStage stage )
            : base( major, minor, patchLevel, build, stage )
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when SoftwareVersion PG arrives
        //
        public override bool AssignFromPG( IParameterGroup parameterGroup )
        {
            var softwareVersion = parameterGroup as HamJet.Protocols.AVX3Protocol.SoftwareVersion;

            if ( softwareVersion != null )
            {
                base.AssignRetrievedValue( softwareVersion.Major, 
                                           softwareVersion.Minor, 
                                           softwareVersion.PatchNumber, 
                                           softwareVersion.Build, 
                                           (VersionStage)softwareVersion.Stage );

                return true;
            }
            else
            {
                return false;
            }
        }
    }
}

