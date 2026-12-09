using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BackupControlParameters
    {
        private const Boolean _DefaultForceOpenLoop = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BackupControlParameters()
        {
            this.ForceOpenLoop = new BooleanDataValue( _DefaultForceOpenLoop );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ForceOpenLoop" )]
        public BooleanDataValue ForceOpenLoop { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
        }

        public List<SystemParameterPair> PairWith( BackupControlParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            return parameterPairs;
        }
    }
}