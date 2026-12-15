using System;
using System.Xml.Serialization;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.HJProtocol;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BootloaderVersion : Version
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BootloaderVersion()
            : base()
        {
        }

        public BootloaderVersion(DiscoveredNode parent, uint PGN)
            : base(parent, PGN)
        {
        }

        public BootloaderVersion(byte major, ushort minor, byte patchLevel, uint build, VersionStage stage)
            : base(major, minor, patchLevel, build, stage)
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Called from NetworkOperationService when BootloaderVersion PG arrives
        //
        public override bool AssignFromPG(IParameterGroup parameterGroup)
        {
            var bootloaderVersion = parameterGroup as HamJet.Protocols.HJProtocol.BootloaderVersion;

            if (bootloaderVersion != null)
            {
                base.AssignRetrievedValue( bootloaderVersion.Major,
                                           bootloaderVersion.Minor,
                                           (byte)bootloaderVersion.PatchNumber.Value,
                                           bootloaderVersion.Build,
                                           (VersionStage)bootloaderVersion.Stage );

                return true;
            }
            else
            {
                return false;
            }
        }
    }
}

