using System;
using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class TargetedInput : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public TargetedInput()
        {
            this.ProviderInstance = UInt32.MaxValue;
            this.Target = new EnumDataValue<InputTarget>( InputTarget.None );
            this.Surface = new EnumDataValue<ControlSurface>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "ProviderInstance" )]
        public UInt32 ProviderInstance { get; set; }

        [XmlElement( "Target" )]
        public EnumDataValue<InputTarget> Target { get; set; }

        [XmlIgnore()]
        public EnumDataValue<ControlSurface> Surface { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public StandardControlSet ParentControlSet { get; set; }
    }

    public class TargetedInputsReferencesEqual : EqualityComparer<TargetedInput>
    {
        public override bool Equals ( TargetedInput x, TargetedInput y )
        {
            return x.ProviderReference.Key == y.ProviderReference.Key;
        }

        public override int GetHashCode ( TargetedInput obj )
        {
            return obj.ProviderReference.Key.GetHashCode();
        }
    }
}

