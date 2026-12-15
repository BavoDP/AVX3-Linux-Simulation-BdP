using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.AVX3
{
    public class PowerCurve : Collection<PowerCurvePoint>
    {
        public const int MaximumPowerCurveSize = 15;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public PowerCurve()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedValues()
        {
        }
    }
}
