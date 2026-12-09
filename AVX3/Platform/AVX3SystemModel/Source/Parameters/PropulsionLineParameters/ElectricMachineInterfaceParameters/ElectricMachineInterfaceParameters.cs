using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ElectricMachineInterfaceParameters
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ElectricMachineInterfaceParameters()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {

        }

        public List<SystemParameterPair> PairWith( ElectricMachineInterfaceParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();


            return parameterPairs;
        }
    }
}
