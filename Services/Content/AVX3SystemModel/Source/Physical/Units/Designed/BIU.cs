using System;
using System.Xml.Serialization;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    // Backup Input Unit
    //
    public class BIU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BIU()
        {
            this.CANTermination = Discrete.Error;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "CANTermination" )]
        public Discrete CANTermination { get; set; }

        [XmlIgnore()]
        public BackupControlSet BackupControlSet { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is BackupControlSet )
            {
                this.BackupControlSet = systemFunction as BackupControlSet;
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
