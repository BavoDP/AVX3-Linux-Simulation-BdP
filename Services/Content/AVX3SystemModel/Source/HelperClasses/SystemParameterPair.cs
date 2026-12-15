using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SystemParameterPair
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SystemParameterPair( string name, BaseDataValue dataValueA, BaseDataValue dataValueB, string heading = null )
        {
            this.Name = name;
            this.DataValueA = dataValueA;
            this.DataValueB = dataValueB;
            this.Heading = heading;
            this.IsNumeric = ( dataValueA is NumericDataValue ) ||
                             ( dataValueA is IntegerDataValue ) ||
                             ( dataValueA is UnsignedIntegerDataValue );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Heading { get; private set; }

        public string Name { get; private set; }

        public BaseDataValue DataValueA { get; private set; }

        public BaseDataValue DataValueB { get; private set; }

        public bool IsNumeric { get; private set; }
    }
}
